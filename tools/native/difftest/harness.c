// Differential test of the hand-written functions: the original MIPS bytes in
// an interpreter against the C body compiled for the native build.
//
//   difftest [-b build/us] [-n trials] [-s seed] [-t trial] [-v] [name ...]
//   difftest -T        the interpreter's own checks (selftest.c)
//   difftest -M        the mutants: each must FAIL
//
// A 32-bit x86 program. PS1 RAM and the scratchpad are mapped at their PS1
// addresses, as src/pc/main.c does, so a PS1 address is a host pointer both
// for the interpreter and for the native body.
//
// One trial: restore the loaded image, fill the inputs from the trial's seed,
// save them, run the original until it returns to a sentinel, save the
// result, restore the inputs, call the C body, and compare the return value,
// RAM (2 MB, without the interpreter's stack), the scratchpad, and the 64 GTE
// registers.
#define _GNU_SOURCE
#include "difftest.h"
#include <errno.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

// ---- random numbers (splitmix64) ----

uint32_t rng_u32(Rng* r) {
    uint64_t z = (r->s += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return (uint32_t)((z ^ (z >> 31)) >> 32);
}

uint32_t rng_below(Rng* r, uint32_t n) { return n ? (uint32_t)(((uint64_t)rng_u32(r) * n) >> 32) : 0; }

int32_t rng_range(Rng* r, int32_t lo, int32_t hi) { return lo + (int32_t)rng_below(r, (uint32_t)(hi - lo) + 1U); }

void rng_fill(Rng* r, uint32_t addr, uint32_t size) {
    uint8_t* p = ps1_ptr(addr, size);
    uint32_t i;
    if (!p) {
        fprintf(stderr, "rng_fill: %08X+%X is outside RAM\n", addr, size);
        exit(2);
    }
    for (i = 0; i + 4 <= size; i += 4) {
        uint32_t v = rng_u32(r);
        memcpy(p + i, &v, 4);
    }
    for (; i < size; i++) {
        p[i] = (uint8_t)rng_u32(r);
    }
}

static uint64_t hash_str(const char* s) {
    uint64_t h = 1469598103934665603ULL;
    while (*s) {
        h = (h ^ (uint8_t)*s++) * 1099511628211ULL;
    }
    return h;
}

// ---- memory ----

static uint8_t* const g_ram = (uint8_t*)(uintptr_t)RAM_BASE;
static uint8_t* const g_spad = (uint8_t*)(uintptr_t)SPAD_BASE;

uint8_t* g_ram_base(void) { return g_ram; }

static void map_fixed(uint32_t addr, uint32_t size) {
    void* p = mmap(
        (void*)(uintptr_t)addr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p == MAP_FAILED || p != (void*)(uintptr_t)addr) {
        fprintf(stderr, "difftest: cannot map %08X+%X: %s (a 32-bit build is needed)\n", addr, size, strerror(errno));
        exit(2);
    }
}

typedef struct {
    uint8_t ram[RAM_SIZE];
    uint8_t spad[SPAD_SIZE];
    uint32_t gte[64];
} State;

static void state_save(State* s) {
    memcpy(s->ram, g_ram, RAM_SIZE);
    memcpy(s->spad, g_spad, SPAD_SIZE);
    gte_save(s->gte);
}

static void state_load(const State* s) {
    memcpy(g_ram, s->ram, RAM_SIZE);
    memcpy(g_spad, s->spad, SPAD_SIZE);
    gte_load(s->gte);
}

static State g_base, g_input, g_orig;
static CallState g_calls_orig, g_calls_native;

static const char* g_build = "build/us";

static int load_overlay(const char* name) {
    int i;
    for (i = 0; i < g_noverlays; i++) {
        const Overlay* o = &g_overlays[i];
        char path[512];
        FILE* f;
        long len;
        if (strcmp(o->name, name)) {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", g_build, o->file);
        f = fopen(path, "rb");
        if (!f) {
            fprintf(stderr, "difftest: cannot open %s\n", path);
            return -1;
        }
        fseek(f, 0, SEEK_END);
        len = ftell(f) - (long)o->offset;
        fseek(f, (long)o->offset, SEEK_SET);
        if (len <= 0 || (uint32_t)len > RAM_BASE + RAM_SIZE - o->vram ||
            fread(g_ram + (o->vram - RAM_BASE), 1, (size_t)len, f) != (size_t)len) {
            fprintf(stderr, "difftest: cannot load %s\n", path);
            fclose(f);
            return -1;
        }
        fclose(f);
        return 0;
    }
    fprintf(stderr, "difftest: no overlay named %s\n", name);
    return -1;
}

// ---- native calls, guarded ----

static sigjmp_buf g_jmp;
static volatile sig_atomic_t g_sig;

static void on_signal(int sig) {
    g_sig = sig;
    siglongjmp(g_jmp, 1);
}

static int call_native(const Case* c, const Trial* t, uint32_t* ret) {
    g_sig = 0;
    if (sigsetjmp(g_jmp, 1)) {
        return g_sig;
    }
    gte_native_mode(1);
    *ret = c->native(t);
    return 0;
}

// ---- one case ----

static int g_verbose;

static const char* gte_name(int i) {
    static const char* names[64] = {
        "VXY0",   "VZ0",    "VXY1",   "VZ1",  "VXY2",   "VZ2",    "RGBC",   "OTZ",    "IR0",    "IR1",    "IR2",
        "IR3",    "SXY0",   "SXY1",   "SXY2", "SXYP",   "SZ0",    "SZ1",    "SZ2",    "SZ3",    "RGB0",   "RGB1",
        "RGB2",   "RES1",   "MAC0",   "MAC1", "MAC2",   "MAC3",   "IRGB",   "ORGB",   "LZCS",   "LZCR",   "R11R12",
        "R13R21", "R22R23", "R31R32", "R33",  "TRX",    "TRY",    "TRZ",    "L11L12", "L13L21", "L22L23", "L31L32",
        "L33",    "RBK",    "GBK",    "BBK",  "LR1LR2", "LR3LG1", "LG2LG3", "LB1LB2", "LB3",    "RFC",    "GFC",
        "BFC",    "OFX",    "OFY",    "H",    "DQA",    "DQB",    "ZSF3",   "ZSF4",   "FLAG"};
    return names[i];
}

// Compares the native result with the saved original. Writes the first
// difference to `out` and returns 1, or returns 0.
static int compare(const Case* c, const Trial* t, uint32_t ret_orig, uint32_t ret_nat, char* out, size_t outlen) {
    uint32_t gte[64];
    uint32_t i;
    if (calls_compare(&g_calls_orig, &g_calls_native, out, outlen)) {
        return 1;
    }
    if (c->check && c->check(t, ret_orig, ret_nat, g_orig.ram, out, outlen)) {
        return 1;
    }
    if ((c->flags & CMP_RET) && ret_orig != ret_nat) {
        snprintf(out, outlen, "return value: original %08X, C %08X", ret_orig, ret_nat);
        return 1;
    }
    for (i = memcmp(g_ram, g_orig.ram, GUEST_STACK_LO - RAM_BASE) ? 0 : GUEST_STACK_LO - RAM_BASE;
         i < GUEST_STACK_LO - RAM_BASE; i++) {
        if (g_ram[i] != g_orig.ram[i]) {
            uint32_t a = (RAM_BASE + i) & ~3U;
            uint32_t wo, wn;
            memcpy(&wo, g_orig.ram + (a - RAM_BASE), 4);
            memcpy(&wn, g_ram + (a - RAM_BASE), 4);
            snprintf(out, outlen, "RAM %08X: original %08X, C %08X (input %08X)", a, wo, wn,
                     *(uint32_t*)(g_input.ram + (a - RAM_BASE)));
            return 1;
        }
    }
    for (i = 0; i < SPAD_SIZE; i++) {
        if (g_spad[i] != g_orig.spad[i]) {
            snprintf(out, outlen, "scratchpad %08X: original %02X, C %02X", SPAD_BASE + i, g_orig.spad[i], g_spad[i]);
            return 1;
        }
    }
    if (c->flags & (CMP_GTE | CMP_GTE_CTRL)) {
        gte_save(gte);
        // CMP_GTE_CTRL: control registers 0-30, without FLAG (a status register every command rewrites)
        for (i = (c->flags & CMP_GTE) ? 0 : 32; i < ((c->flags & CMP_GTE) ? 64U : 63U); i++) {
            if (gte[i] != g_orig.gte[i]) {
                snprintf(out, outlen, "GTE %s %d %s: original %08X, C %08X (input %08X)", i < 32 ? "data" : "control",
                         i & 31, gte_name(i), g_orig.gte[i], gte[i], g_input.gte[i]);
                return 1;
            }
        }
    }
    return 0;
}

static int run_case(const Case* c, int ntrials, uint64_t seed, int only_trial) {
    uint32_t* code;
    int i, first, last;
    int ndiff = 0, ntrap = 0, nerr = 0, ncmp = 0;
    char first_diff[1024] = "", first_trap[512] = "", first_err[640] = "";
    static const uint32_t stops[2] = {SENTINEL_RA, SENTINEL_AT};
    static uint8_t cover[4096];
    uint32_t ncover = 0, n;
    uint64_t stub_calls = 0;

    memset(g_ram, 0, RAM_SIZE);
    memset(g_spad, 0, SPAD_SIZE);
    if (load_overlay("main") || (strcmp(c->overlay, "main") && load_overlay(c->overlay))) {
        printf("FAIL %-26s cannot load the overlay\n", c->name);
        return 1;
    }
    code = ps1_ptr(c->addr, 4);
    if (!code || *code != c->first_word) {
        printf("FAIL %-26s the word at %08X is %08X, the asm has %08X\n", c->name, c->addr, code ? *code : 0,
               c->first_word);
        return 1;
    }
    state_save(&g_base);
    if (c->ninsn > sizeof(cover)) {
        printf("FAIL %-26s more than %u instructions\n", c->name, (unsigned)sizeof(cover));
        return 1;
    }
    memset(cover, 0, sizeof(cover));

    first = only_trial >= 0 ? only_trial : 0;
    last = only_trial >= 0 ? only_trial + 1 : ntrials;
    for (i = first; i < last; i++) {
        Rng rng = {seed * 0x9E3779B97F4A7C15ULL ^ hash_str(c->name) ^ ((uint64_t)i << 32 | (uint32_t)i)};
        Trial t;
        Cpu cpu;
        int stop, sig, k;
        uint32_t ret_orig, ret_nat = 0;
        char diff[600];

        memset(&t, 0, sizeof(t));
        t.index = i;
        state_load(&g_base);
        c->gen(&rng, &t, c);
        state_save(&g_input);

        cpu_reset(&cpu);
        for (k = 1; k < 32; k++) {
            cpu.r[k] = rng_u32(&rng); // registers the function must not read
        }
        cpu.r[29] = GUEST_SP;
        cpu.r[31] = SENTINEL_RA;
        cpu.r[1] = SENTINEL_AT;
        if (c->setup) {
            c->setup(&cpu, &t);
        } else {
            for (k = 0; k < 4; k++) {
                cpu.r[4 + k] = t.args[k];
            }
        }
        cpu.pc = c->addr;
        cpu.npc = c->addr + 4;
        cpu.fn_start = c->addr;
        cpu.fn_end = c->addr + 4 * c->ninsn;
        cpu.cover = cover;
        cpu.call_lo = c->call_lo;
        cpu.call_hi = c->call_hi;
        {
            uint64_t call_seed = rng.s ^ 0x43414C4C53545542ULL;
            calls_reset(&g_calls_orig, c, call_seed, 0);
            calls_reset(&g_calls_native, c, call_seed, 1);
        }
        cpu.stub_call = calls_interpret;
        cpu.stub_context = &g_calls_orig;
        stop = cpu_run(&cpu, stops, 2, 50000000ULL);
        if (stop == STOP_OVERFLOW || stop == STOP_ADDRESS) {
            // The original raises an exception here; the C body cannot.
            if (!ntrap++) {
                snprintf(first_trap, sizeof(first_trap), "trial %d: %s at %08X; %s", i, cpu_stop_name(stop),
                         cpu.stop_pc, t.desc);
            }
            continue;
        }
        if (stop != STOP_RETURN) {
            if (!nerr++) {
                snprintf(first_err, sizeof(first_err),
                         "trial %d: interpreter stopped: %s at %08X (insn %08X, %08X); %s", i, cpu_stop_name(stop),
                         cpu.stop_pc, cpu.stop_insn, cpu.stop_arg, t.desc);
            }
            continue;
        }
        stub_calls += g_calls_orig.count;
        ret_orig = c->result ? c->result(&cpu) : cpu.r[2];
        state_save(&g_orig);

        state_load(&g_input);
        sig = call_native(c, &t, &ret_nat);
        ncmp++;
        if (sig) {
            snprintf(diff, sizeof(diff), "the C body raised signal %d (%s); the original returned %08X", sig,
                     strsignal(sig), ret_orig);
        } else if (!compare(c, &t, ret_orig, ret_nat, diff, sizeof(diff))) {
            if (g_verbose) {
                printf("  trial %d ok: %s -> %08X\n", i, t.desc, ret_orig);
            }
            continue;
        }
        if (g_verbose) {
            printf("  trial %d DIFF: %s; %s\n", i, diff, t.desc);
        }
        if (!ndiff++) {
            snprintf(first_diff, sizeof(first_diff), "trial %d: %s; inputs: %s", i, diff, t.desc);
        }
    }

    for (n = 0; n < c->ninsn; n++) {
        ncover += cover[n];
    }
    // A case with nothing compared proves nothing: it fails too.
    printf("%s %-26s trials=%d compared=%d covered=%u/%u", (ndiff || nerr || !ncmp) ? "FAIL" : "PASS", c->name,
           last - first, ncmp, ncover, c->ninsn);
    if (ndiff) {
        printf(" differ=%d", ndiff);
    }
    if (ntrap) {
        printf(" original-traps=%d", ntrap);
    }
    if (nerr || c->nstubs) {
        printf(" not-run=%d", nerr);
    }
    if (c->nstubs) {
        printf(" stub-calls=%llu", (unsigned long long)stub_calls);
    }
    printf("\n");
    if (ndiff) {
        printf("     first difference, %s\n", first_diff);
    }
    if (ntrap) {
        printf("     first trap, %s\n", first_trap);
    }
    if (nerr) {
        printf("     first not run, %s\n", first_err);
    }
    if (g_verbose && c->note) {
        printf("     note: %s\n", c->note);
    }
    if (g_verbose && ncover < c->ninsn) {
        printf("     never ran:");
        for (n = 0; n < c->ninsn; n++) {
            if (!cover[n]) {
                printf(" %08X", c->addr + 4 * n);
            }
        }
        printf("\n");
    }
    return ndiff || nerr || !ncmp;
}

static void usage(void) {
    int i;
    fprintf(stderr, "usage: difftest [-b build/us] [-n trials] [-s seed] [-t trial] [-v] [-l] [name ...]\n");
    fprintf(stderr, "       difftest -T    the interpreter's own checks\n");
    fprintf(stderr, "       difftest -M    the mutants: wrong bodies that every comparison must catch\n");
    fprintf(stderr, "cases:\n");
    for (i = 0; i < g_ncases; i++) {
        fprintf(stderr, "  %-26s %s\n", g_cases[i].name, g_cases[i].note ? g_cases[i].note : "");
    }
}

int main(int argc, char** argv) {
    int ntrials = 2000, only_trial = -1, i, j, nsel = 0, fails = 0, ran = 0, mutants = 0, self = 0;
    uint64_t seed = 1;
    const char* sel[64];
    struct sigaction sa;

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-b") && i + 1 < argc) {
            g_build = argv[++i];
        } else if (!strcmp(argv[i], "-n") && i + 1 < argc) {
            ntrials = atoi(argv[++i]);
        } else if (!strcmp(argv[i], "-s") && i + 1 < argc) {
            seed = strtoull(argv[++i], NULL, 0);
        } else if (!strcmp(argv[i], "-t") && i + 1 < argc) {
            only_trial = atoi(argv[++i]);
        } else if (!strcmp(argv[i], "-M")) {
            mutants = 1;
        } else if (!strcmp(argv[i], "-T")) {
            self = 1;
        } else if (!strcmp(argv[i], "-v")) {
            g_verbose = 1;
        } else if (!strcmp(argv[i], "-l") || !strcmp(argv[i], "-h")) {
            usage();
            return 0;
        } else if (argv[i][0] == '-') {
            usage();
            return 2;
        } else if (nsel < 64) {
            sel[nsel++] = argv[i];
        }
    }

    map_fixed(RAM_BASE, RAM_SIZE);
    map_fixed(SPAD_BASE, 0x1000); // a page; the scratchpad is the first 1 KB

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
    sigaction(SIGFPE, &sa, NULL);
    sigaction(SIGILL, &sa, NULL);

    if (self) {
        return selftest();
    }
    if (mutants) {
        // Every mutant must FAIL. Its FAIL line is the proof; a PASS is a hole.
        int caught = 0, n = 0;
        for (i = 0; i < g_ncases; i++) {
            if (g_cases[i].flags & MUTANT) {
                n++;
                caught += run_case(&g_cases[i], ntrials, seed, only_trial);
            }
        }
        printf("%s mutants: %d of %d caught\n", caught == n ? "PASS" : "FAIL", caught, n);
        return caught != n;
    }

    for (i = 0; i < g_ncases; i++) {
        const Case* c = &g_cases[i];
        int want = nsel == 0;
        if (c->flags & MUTANT) {
            continue;
        }
        for (j = 0; j < nsel && !want; j++) {
            want = !strcmp(sel[j], c->name) || !strcmp(sel[j], c->func);
        }
        if (!want) {
            continue;
        }
        fflush(stdout);
        fails += run_case(c, ntrials, seed, only_trial);
        ran++;
    }
    if (!ran) {
        fprintf(stderr, "difftest: no case matches\n");
        usage();
        return 2;
    }
    printf("%d of %d cases PASS (seed %llu)\n", ran - fails, ran, (unsigned long long)seed);
    return fails ? 1 : 0;
}
