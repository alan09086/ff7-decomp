// Condor frame rendering: translated sprite runs, buffers and recorded calls.
void func_800B9668(void);
extern const unsigned g_condor_frame_layout[];
#define CF_PS1_DRAW 0x8011CBBCU
#define CF_NAT_DRAW 0x80190000U
#define CF_PS1_RUN 0x8010BB94U
#define CF_NAT_RUN 0x801C0000U
#define CF_RUNS 64U
static uint8_t cf_initial_draw[0x20000], cf_initial_run[4096];
static unsigned cf_active;

typedef struct {
    unsigned p, n, count, ps, ns, packet;
} CondorSpan;
static CondorSpan cf_spans[5];

static void cf_layout(void) {
    const unsigned* l = g_condor_frame_layout;
    cf_spans[0] = (CondorSpan){0x70, l[1], 4096, 4, 4, 2};
    cf_spans[1] = (CondorSpan){0x4070, l[2], 300, 16, g_condor_layout[3], 1};
    cf_spans[2] = (CondorSpan){0x6608, l[3], 6, 16, l[4], 1};
    cf_spans[3] = (CondorSpan){0x6834, l[6], 8, 40, l[7], 1};
    cf_spans[4] = (CondorSpan){0x5330, g_condor_layout[1], 294, 16, g_condor_layout[3], 1};
}

// Translate only complete table words, packet starts and offset position fields.
static uint32_t cf_native_pointer(uint32_t p) {
    unsigned b, j;
    for (b = 0; b < 2; b++) {
        uint32_t base = CF_PS1_DRAW + b * 0x69BC;
        for (j = 0; j < 5; j++) {
            CondorSpan s = cf_spans[j];
            uint32_t off = p - base - s.p;
            if (off < s.count * s.ps && (off % s.ps == 0 || (j == 2 && off % s.ps == 12))) {
                return CF_NAT_DRAW + b * g_condor_frame_layout[0] + s.n + off / s.ps * s.ns +
                       (off % s.ps ? g_condor_frame_layout[5] : 0);
            }
        }
    }
    if (p >= CF_PS1_RUN && p < CF_PS1_RUN + CF_RUNS * 28 && (p - CF_PS1_RUN) % 28 == 16) {
        return CF_NAT_RUN + (p - CF_PS1_RUN) / 28 * g_condor_frame_layout[8] + g_condor_frame_layout[9];
    }
    return p;
}
static uint32_t cf_original_pointer(uint32_t n) {
    unsigned b, j;
    for (b = 0; b < 2; b++) {
        uint32_t base = CF_NAT_DRAW + b * g_condor_frame_layout[0];
        for (j = 0; j < 5; j++) {
            CondorSpan s = cf_spans[j];
            uint32_t off = n - base - s.n;
            if (off < s.count * s.ns && (off % s.ns == 0 || (j == 2 && off % s.ns == g_condor_frame_layout[5]))) {
                return CF_PS1_DRAW + b * 0x69BC + s.p + off / s.ns * s.ps + (off % s.ns ? 12 : 0);
            }
        }
    }
    if (n >= CF_NAT_RUN && n < CF_NAT_RUN + CF_RUNS * g_condor_frame_layout[8] &&
        (n - CF_NAT_RUN) % g_condor_frame_layout[8] == g_condor_frame_layout[9]) {
        return CF_PS1_RUN + (n - CF_NAT_RUN) / g_condor_frame_layout[8] * 28 + 16;
    }
    return n;
}
static uint32_t cf_link(uint32_t tag) { return cf_native_pointer(RAM_BASE | (tag & 0xFFFFFF)); }

static void cf_copy_span(uint8_t* dst, const uint8_t* src, CondorSpan s) {
    unsigned i;
    for (i = 0; i < s.count; i++) {
        const uint8_t* p = src + s.p + i * s.ps;
        uint8_t* n = dst + s.n + i * s.ns;
        uint32_t tag;
        memcpy(&tag, p, 4);
        tag = cf_link(tag);
        memcpy(n, &tag, 4);
        if (s.packet == 1) {
            uint32_t length = p[3];
            memcpy(n + 4, &length, 4);
            memcpy(n + 8, p + 4, s.ps - 4);
        }
    }
}
static void cf_add_prim(const uint32_t* a, uint32_t seed) {
    uint32_t* ot = (void*)(uintptr_t)a[0];
    uint32_t* prim = (void*)(uintptr_t)a[1];
    (void)seed;
    if (cf_original_pointer(a[0]) != a[0]) {
        *prim = *ot;
        *ot = a[1];
    } else {
        *prim = (*prim & 0xFF000000) | (*ot & 0xFFFFFF);
        *ot = (*ot & 0xFF000000) | (a[1] & 0xFFFFFF);
    }
}
static void cf_draw_offset(const uint32_t* a, uint32_t seed) {
    uint32_t* packet = (void*)(uintptr_t)a[0];
    int native = cf_original_pointer(a[0]) != a[0];
    // A seeded command payload makes the subsequent AddPrim consume a written packet.
    if (native) {
        packet[1] = 1;
        packet[2] = seed;
    } else {
        packet[0] = (packet[0] & 0xFFFFFF) | 0x01000000;
        packet[1] = seed;
    }
}
static void cf_model_depth(const uint32_t* a, uint32_t seed) { *(uint32_t*)(uintptr_t)0x8012C540 = seed & 1023; }
static const CallStub cf_stubs[] = {
    {"AddPrim", ADD_PRIM, 2, 0, 0, cf_add_prim},
    {"SetDrawOffset", 0x800449FC, 2, 0, 0, cf_draw_offset},
    {"func_800BAF80", 0x800BAF80, 1},
    {"func_800BA804", 0x800BA804, 1},
    {"func_800B0D50", 0x800B0D50, 0},
    {"func_800B8954", 0x800B8954, 0},
    {"func_800B7EC0", 0x800B7EC0, 2},
    {"func_800BB4EC", 0x800BB4EC, 0},
    {"func_800A2640", 0x800A2640, 0},
    {"func_800A1A80", 0x800A1A80, 0},
    {"func_800A46E4", 0x800A46E4, 1},
    {"func_800A1B94", 0x800A1B94, 2},
    {"func_800A0548", 0x800A0548, 2},
    {"func_800A115C", 0x800A115C, 2, 0, 0, cf_model_depth},
    {"func_800AF98C", 0x800AF98C, 2},
    {"func_800AF5A8", 0x800AF5A8, 2},
};
static void normalize_cf(uint32_t callee, uint32_t* a, int native) {
    unsigned count =
        callee == ADD_PRIM || callee == 0x800449FC ? 2
        : callee == 0x800A46E4 || callee == 0x800A1B94 || callee == 0x800A0548 || callee == 0x800A115C ||
                callee == 0x800AF98C || callee == 0x800AF5A8
            ? 1
            : 0;
    unsigned i;
    if (native) {
        for (i = 0; i < count; i++) {
            a[i] = cf_original_pointer(a[i]);
        }
    }
}
static void gen_cf(Rng* r, Trial* t, const Case* c) {
    unsigned b, j, i;
    uint8_t* ram = g_ram_base();
    (void)c;
    cf_layout();
    gen_gte_random(r);
    rng_fill(r, CF_PS1_DRAW, 2 * 0x69BC);
    rng_fill(r, CF_NAT_DRAW, 2 * g_condor_frame_layout[0]);
    rng_fill(r, CF_PS1_RUN, CF_RUNS * 28);
    rng_fill(r, CF_NAT_RUN, CF_RUNS * g_condor_frame_layout[8]);
    rng_fill(r, 0x800BE8C0, 70 * 0x78);
    rng_fill(r, 0x8012C380, 0x260);
    rng_fill(r, 0x8011CB3C, 8 * 16);
    cf_active = rng_below(r, 2);
    *(uint32_t*)(uintptr_t)CONDOR_DRAW_PTR = CF_PS1_DRAW + cf_active * 0x69BC;
    *(uint32_t*)(uintptr_t)0x8012C3F0 = cf_active;
    *(uint32_t*)(uintptr_t)0x8012C3E8 = t->index % 5;
    *(uint32_t*)(uintptr_t)0x8012C3EC = (t->index / 5) % 17;
    *(uint32_t*)(uintptr_t)0x8012C400 = (t->index / 85) % 5;
    *(uint32_t*)(uintptr_t)0x8012C404 = rng_below(r, 3);
    *(uint32_t*)(uintptr_t)0x8012C514 = rng_range(r, -1, 17);
    *(uint16_t*)(uintptr_t)0x8012C414 = rng_below(r, 2);
    *(uint16_t*)(uintptr_t)0x8012C41C = rng_below(r, 3) ? rng_below(r, 40) : 0xFFFF;
    *(uint16_t*)(uintptr_t)0x8012C5C0 = rng_below(r, 2);
    *(uint16_t*)(uintptr_t)0x8012C5C4 = rng_below(r, 3);
    *(uint16_t*)(uintptr_t)0x8012C5CC = rng_below(r, 2);
    *(uint16_t*)(uintptr_t)0x8012C4B8 = t->index % 3 ? rng_below(r, 100) : 64;
    for (i = 0; i < 70; i++) {
        uint8_t* u = (void*)(uintptr_t)(0x800BE8C0 + i * 0x78);
        *(uint16_t*)u = rng_below(r, 2);
        u[5] = rng_below(r, 2);
    }
    for (i = 0; i < CF_RUNS; i++) {
        uint8_t* p = (void*)(uintptr_t)(CF_PS1_RUN + 28 * i);
        uint8_t* n = (void*)(uintptr_t)(CF_NAT_RUN + g_condor_frame_layout[8] * i);
        *(uint16_t*)p = i * 4;
        *(uint16_t*)(p + 2) = rng_below(r, 3);
        *(uint16_t*)(p + 4) = rng_below(r, 3);
        *(uint32_t*)(p + 12) = rng_below(r, 2) ? 0 : 0x8012C3A4 + rng_below(r, 2) * 8;
        memcpy(n, p, 16);
        cf_copy_span(n, p, (CondorSpan){16, g_condor_frame_layout[9], 1, 12, g_condor_layout[4], 1});
    }
    for (i = 0; i < 8; i++) {
        *(uint8_t*)(uintptr_t)(0x8011CB3C + i * 16 + 8) = rng_below(r, 3) ? rng_below(r, 8) : 255;
        *(uint8_t*)(uintptr_t)(0x8011CB3C + i * 16 + 12) = rng_below(r, 2) ? 7 : 0;
    }
    for (b = 0; b < 2; b++) {
        for (j = 0; j < 5; j++) {
            cf_copy_span(ram + CF_NAT_DRAW - RAM_BASE + b * g_condor_frame_layout[0],
                         ram + CF_PS1_DRAW - RAM_BASE + b * 0x69BC, cf_spans[j]);
        }
    }
    memcpy(cf_initial_draw, ram + CF_NAT_DRAW - RAM_BASE, 2 * g_condor_frame_layout[0]);
    memcpy(cf_initial_run, ram + CF_NAT_RUN - RAM_BASE, CF_RUNS * g_condor_frame_layout[8]);
    snprintf(t->desc, sizeof(t->desc), "buffer=%u mode=%u state=%u map=%u", cf_active,
             *(uint32_t*)(uintptr_t)0x8012C3E8, *(uint32_t*)(uintptr_t)0x8012C3EC, *(uint32_t*)(uintptr_t)0x8012C400);
}
static uint32_t nat_cf(const Trial* t) {
    (void)t;
    *(uint32_t*)(uintptr_t)CONDOR_DRAW_PTR = CF_NAT_DRAW + cf_active * g_condor_frame_layout[0];
    func_800B9668();
    return 0;
}
static int check_cf(const Trial* t, uint32_t a, uint32_t b, uint8_t* orig, char* out, size_t len) {
    uint8_t* ram = g_ram_base();
    unsigned i, j;
    if (rd32(orig, CONDOR_DRAW_PTR) != CF_PS1_DRAW + cf_active * 0x69BC ||
        rd32(ram, CONDOR_DRAW_PTR) != CF_NAT_DRAW + cf_active * g_condor_frame_layout[0]) {
        snprintf(out, len, "frame draw pointer differs");
        return 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            cf_copy_span(cf_initial_draw + i * g_condor_frame_layout[0], orig + CF_PS1_DRAW - RAM_BASE + i * 0x69BC,
                         cf_spans[j]);
        }
    }
    for (i = 0; i < CF_RUNS; i++) {
        uint8_t* n = cf_initial_run + i * g_condor_frame_layout[8];
        uint8_t* p = orig + CF_PS1_RUN - RAM_BASE + i * 28;
        memcpy(n, p, 16);
        cf_copy_span(n, p, (CondorSpan){16, g_condor_frame_layout[9], 1, 12, g_condor_layout[4], 1});
    }
    for (i = 0; i < 2 * g_condor_frame_layout[0]; i++) {
        if (cf_initial_draw[i] != ram[CF_NAT_DRAW - RAM_BASE + i]) {
            snprintf(out, len, "frame draw byte +%X: original %02X C %02X", i, cf_initial_draw[i],
                     ram[CF_NAT_DRAW - RAM_BASE + i]);
            return 1;
        }
    }
    for (i = 0; i < CF_RUNS * g_condor_frame_layout[8]; i++) {
        if (cf_initial_run[i] != ram[CF_NAT_RUN - RAM_BASE + i]) {
            snprintf(out, len, "frame run byte +%X differs", i);
            return 1;
        }
    }
    // Remove only the translated, validated ranges from the raw RAM comparison.
    memcpy(ram + CONDOR_DRAW_PTR - RAM_BASE, orig + CONDOR_DRAW_PTR - RAM_BASE, 4);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            CondorSpan s = cf_spans[j];
            unsigned off = CF_PS1_DRAW - RAM_BASE + i * 0x69BC + s.p;
            memcpy(ram + off, orig + off, s.count * s.ps);
        }
    }
    memcpy(ram + CF_PS1_RUN - RAM_BASE, orig + CF_PS1_RUN - RAM_BASE, CF_RUNS * 28);
    memcpy(orig + CF_NAT_DRAW - RAM_BASE, ram + CF_NAT_DRAW - RAM_BASE, 2 * g_condor_frame_layout[0]);
    memcpy(orig + CF_NAT_RUN - RAM_BASE, ram + CF_NAT_RUN - RAM_BASE, CF_RUNS * g_condor_frame_layout[8]);
    return 0;
}

static uint32_t mutant_cf_payload(const Trial* t) {
    nat_cf(t);
    *(uint8_t*)(uintptr_t)(CF_NAT_DRAW + cf_active * g_condor_frame_layout[0] + g_condor_frame_layout[2] + 8) ^= 1;
    return 0;
}
static uint32_t mutant_cf_link(const Trial* t) {
    nat_cf(t);
    *(uint32_t*)(uintptr_t)(CF_NAT_DRAW + cf_active * g_condor_frame_layout[0] + g_condor_frame_layout[1]) ^= 1;
    return 0;
}
