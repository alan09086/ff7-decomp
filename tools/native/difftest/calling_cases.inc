// Cases for source bodies with recorded calls. Included by cases.c
// so they can use the packet helpers without exposing them to the harness.
extern const unsigned g_condor_layout[];
extern const unsigned g_hmoon_ot_offset;
int32_t func_800A46E4(uint32_t* ot);
void func_801B05E8(void* work);

#define CONDOR_DRAW_PTR 0x80129F34U
#define CONDOR_SCROLL_X 0x8012C440U
#define CONDOR_SCROLL_Y 0x8012C444U
#define CONDOR_PS1_DRAW TEST_AREA
#define CONDOR_NAT_DRAW (TEST_AREA + 0x10000)
#define CONDOR_PS1_OT (TEST_AREA + 0x30000)
#define CONDOR_NAT_OT (TEST_AREA + 0x34000)
#define CONDOR_SPRITES 294U
#define ADD_PRIM 0x80046794U

static void effect_add_prim(const uint32_t* args, uint32_t seed) {
    uint32_t* ot = (uint32_t*)(uintptr_t)args[0];
    uint32_t* prim = (uint32_t*)(uintptr_t)args[1];
    (void)seed;
    if (args[0] == CONDOR_NAT_OT + 4 * 4095) {
        *prim = *ot;
        *ot = args[1];
    } else {
        *prim = (*prim & 0xFF000000) | (*ot & 0xFFFFFF);
        *ot = (*ot & 0xFF000000) | (args[1] & 0xFFFFFF);
    }
}

static const CallStub condor_stubs[] = {{"AddPrim", ADD_PRIM, 2, 0, 0, effect_add_prim}};

static uint32_t condor_link(uint32_t link) {
    uint32_t addr = RAM_BASE | (link & 0xFFFFFF);
    if (addr >= CONDOR_PS1_DRAW + 0x5330 && addr < CONDOR_PS1_DRAW + 0x6590 &&
        (addr - CONDOR_PS1_DRAW - 0x5330) % 16 == 0) {
        return CONDOR_NAT_DRAW + g_condor_layout[1] + (addr - CONDOR_PS1_DRAW - 0x5330) / 16 * g_condor_layout[3];
    }
    if (addr >= CONDOR_PS1_DRAW + 0x6590 && addr < CONDOR_PS1_DRAW + 0x65F0 &&
        (addr - CONDOR_PS1_DRAW - 0x6590) % 12 == 0) {
        return CONDOR_NAT_DRAW + g_condor_layout[2] + (addr - CONDOR_PS1_DRAW - 0x6590) / 12 * g_condor_layout[4];
    }
    return addr;
}

static void gen_condor(Rng* r, Trial* t, const Case* c) {
    unsigned i;
    uint16_t x = rng_below(r, 256), y = rng_below(r, 512);
    (void)c;
    gen_gte_random(r);
    // Enumerate each scroll boundary before the random trials.
    if (t->index < 512) {
        y = t->index;
        x = (t->index * 17) & 255;
    }
    rng_fill(r, CONDOR_PS1_DRAW, 0x69BC);
    rng_fill(r, CONDOR_NAT_DRAW, g_condor_layout[0]);
    for (i = 0; i < CONDOR_SPRITES; i++) {
        uint32_t p = CONDOR_PS1_DRAW + 0x5330 + 16 * i;
        uint32_t n = CONDOR_NAT_DRAW + g_condor_layout[1] + g_condor_layout[3] * i;
        uint32_t tag = *(uint32_t*)(uintptr_t)p;
        // Initial links are outside either packet buffer; lengths stay random.
        tag = (tag & 0xFF000000) | (rng_u32(r) & 0xFFFFC);
        *(uint32_t*)(uintptr_t)p = tag;
        *(uint32_t*)(uintptr_t)n = condor_link(tag);
        *(uint32_t*)(uintptr_t)(n + 4) = tag >> 24;
        memcpy((void*)(uintptr_t)(n + 8), (void*)(uintptr_t)(p + 4), 12);
    }
    for (i = 0; i < 8; i++) {
        uint32_t p = CONDOR_PS1_DRAW + 0x6590 + 12 * i;
        uint32_t n = CONDOR_NAT_DRAW + g_condor_layout[2] + g_condor_layout[4] * i;
        uint32_t tag = (*(uint32_t*)(uintptr_t)p & 0xFF000000) | (rng_u32(r) & 0xFFFFC);
        *(uint32_t*)(uintptr_t)p = tag;
        *(uint32_t*)(uintptr_t)n = condor_link(tag);
        *(uint32_t*)(uintptr_t)(n + 4) = tag >> 24;
        memcpy((void*)(uintptr_t)(n + 8), (void*)(uintptr_t)(p + 4), 8);
    }
    for (i = 0; i < 4096; i++) {
        uint32_t link = rng_u32(r) & 0xFFFFC;
        *(uint32_t*)(uintptr_t)(CONDOR_PS1_OT + 4 * i) = link;
        *(uint32_t*)(uintptr_t)(CONDOR_NAT_OT + 4 * i) = RAM_BASE | link;
    }
    *(uint32_t*)(uintptr_t)CONDOR_DRAW_PTR = CONDOR_PS1_DRAW;
    *(uint16_t*)(uintptr_t)CONDOR_SCROLL_X = x;
    *(uint16_t*)(uintptr_t)CONDOR_SCROLL_Y = y;
    t->args[0] = CONDOR_PS1_OT;
    snprintf(t->desc, sizeof(t->desc), "scroll x=%u y=%u", x, y);
}

static void normalize_condor_call(uint32_t callee, uint32_t* args, int native) {
    if (native && callee == ADD_PRIM) {
        if (args[0] == CONDOR_NAT_OT + 4 * 4095) {
            args[0] = CONDOR_PS1_OT + 4 * 4095;
        }
        if (args[1] >= CONDOR_NAT_DRAW + g_condor_layout[2] &&
            args[1] < CONDOR_NAT_DRAW + g_condor_layout[2] + 8 * g_condor_layout[4] &&
            (args[1] - CONDOR_NAT_DRAW - g_condor_layout[2]) % g_condor_layout[4] == 0) {
            args[1] = CONDOR_PS1_DRAW + 0x6590 +
                      (args[1] - CONDOR_NAT_DRAW - g_condor_layout[2]) / g_condor_layout[4] * 12;
        }
    }
}

static uint32_t nat_condor(const Trial* t) {
    (void)t;
    *(uint32_t*)(uintptr_t)CONDOR_DRAW_PTR = CONDOR_NAT_DRAW;
    return func_800A46E4((uint32_t*)(uintptr_t)CONDOR_NAT_OT);
}

static int check_condor(const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t len) {
    uint8_t* ram = g_ram_base();
    unsigned i, j;
    (void)t;
    (void)ret_orig;
    (void)ret_nat;
    if (rd32(orig, CONDOR_DRAW_PTR) != CONDOR_PS1_DRAW || rd32(ram, CONDOR_DRAW_PTR) != CONDOR_NAT_DRAW) {
        snprintf(out, len, "condor draw pointer changed");
        return 1;
    }
    for (i = 0; i < CONDOR_SPRITES; i++) {
        uint32_t p = CONDOR_PS1_DRAW + 0x5330 + 16 * i;
        uint32_t n = CONDOR_NAT_DRAW + g_condor_layout[1] + g_condor_layout[3] * i;
        uint32_t tag = rd32(orig, p);
        if (rd32(ram, n) != condor_link(tag) || rd32(ram, n + 4) != tag >> 24) {
            snprintf(out, len, "condor sprite %u tag differs", i);
            return 1;
        }
        for (j = 4; j < 16; j++) {
            if (orig[p + j - RAM_BASE] != ram[n + 4 + j - RAM_BASE]) {
                snprintf(out, len, "condor sprite %u byte %u: original %02X, C %02X", i, j,
                         orig[p + j - RAM_BASE], ram[n + 4 + j - RAM_BASE]);
                return 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        uint32_t p = CONDOR_PS1_DRAW + 0x6590 + 12 * i;
        uint32_t n = CONDOR_NAT_DRAW + g_condor_layout[2] + g_condor_layout[4] * i;
        uint32_t tag = rd32(orig, p);
        if (rd32(ram, n) != condor_link(tag) || rd32(ram, n + 4) != tag >> 24 ||
            memcmp(orig + p + 4 - RAM_BASE, ram + n + 8 - RAM_BASE, 8)) {
            snprintf(out, len, "condor draw mode %u differs", i);
            return 1;
        }
    }
    for (i = 0; i < 4096; i++) {
        if (rd32(ram, CONDOR_NAT_OT + 4 * i) != condor_link(rd32(orig, CONDOR_PS1_OT + 4 * i))) {
            snprintf(out, len, "condor ordering table entry %u differs", i);
            return 1;
        }
    }
    // Hide only the validated translated fields; all other RAM is compared.
    memcpy(ram + CONDOR_DRAW_PTR - RAM_BASE, orig + CONDOR_DRAW_PTR - RAM_BASE, 4);
    memcpy(ram + CONDOR_PS1_DRAW + 0x5330 - RAM_BASE, orig + CONDOR_PS1_DRAW + 0x5330 - RAM_BASE, 16 * CONDOR_SPRITES);
    memcpy(orig + CONDOR_NAT_DRAW + g_condor_layout[1] - RAM_BASE,
           ram + CONDOR_NAT_DRAW + g_condor_layout[1] - RAM_BASE, g_condor_layout[3] * CONDOR_SPRITES);
    memcpy(ram + CONDOR_PS1_DRAW + 0x6590 - RAM_BASE, orig + CONDOR_PS1_DRAW + 0x6590 - RAM_BASE, 8 * 12);
    memcpy(orig + CONDOR_NAT_DRAW + g_condor_layout[2] - RAM_BASE,
           ram + CONDOR_NAT_DRAW + g_condor_layout[2] - RAM_BASE, 8 * g_condor_layout[4]);
    memcpy(ram + CONDOR_PS1_OT - RAM_BASE, orig + CONDOR_PS1_OT - RAM_BASE, 4096 * 4);
    memcpy(orig + CONDOR_NAT_OT - RAM_BASE, ram + CONDOR_NAT_OT - RAM_BASE, 4096 * 4);
    return 0;
}

#define HMOON_WORK TEST_AREA
#define HMOON_PS1_PRIM (TEST_AREA + 0x1000)
#define HMOON_NAT_PRIM (TEST_AREA + 0x5000)
#define HMOON_PS1_DB (TEST_AREA + 0x10000)
#define HMOON_NAT_DB (TEST_AREA + 0x18000)
#define HMOON_PRIM_PTR 0x801E373CU
#define BATTLE_DB_PTR 0x801517C0U
#define ROT_AVERAGE4 0x8003BD7CU
#define RSIN 0x80039A74U
#define HMOON_PACKETS 255U

static void effect_rot_average4(const uint32_t* args, uint32_t seed) {
    Rng r = {seed};
    unsigned i;
    for (i = 4; i < 10; i++) {
        *(uint32_t*)(uintptr_t)args[i] = rng_u32(&r);
    }
}

static const CallStub hmoon_stubs[] = {
    {"rsin", RSIN, 1, 0, 0x1FFF, NULL, -4096},
    {"RotAverage4", ROT_AVERAGE4, 10, 0, 0x3FC, effect_rot_average4},
};

static uint32_t hmoon_link(uint32_t link) {
    uint32_t addr = RAM_BASE | (link & 0xFFFFFF);
    if (addr >= HMOON_PS1_PRIM && addr < HMOON_PS1_PRIM + HMOON_PACKETS * 40 && (addr - HMOON_PS1_PRIM) % 40 == 0) {
        return HMOON_NAT_PRIM + (addr - HMOON_PS1_PRIM) / 40 * g_native_poly_ft4_size;
    }
    return addr;
}

static void gen_hmoon(Rng* r, Trial* t, const Case* c) {
    uint32_t i;
    int32_t* w = (int32_t*)(uintptr_t)HMOON_WORK;
    (void)c;
    gen_gte_random(r);
    rng_fill(r, HMOON_WORK, 0x44);
    w[0x30 / 4] = t->index % 4 == 0 ? 0 : rng_range(r, -4096, 4096);
    w[0x34 / 4] = rng_range(r, -1024, 1024);
    w[0x38 / 4] = rng_range(r, -4096, 4096);
    w[0x3C / 4] = rng_below(r, 256);
    w[0x40 / 4] = rng_below(r, 2);
    rng_fill(r, HMOON_PS1_PRIM, HMOON_PACKETS * 40);
    for (i = 0; i < HMOON_PACKETS; i++) {
        uint32_t p = HMOON_PS1_PRIM + i * 40, n = HMOON_NAT_PRIM + i * g_native_poly_ft4_size;
        uint32_t tag = (*(uint32_t*)(uintptr_t)p & 0xFF000000) | (rng_u32(r) & 0xFFFFC);
        *(uint32_t*)(uintptr_t)p = tag;
        *(uint32_t*)(uintptr_t)n = hmoon_link(tag);
        *(uint32_t*)(uintptr_t)(n + 4) = tag >> 24;
        memcpy((void*)(uintptr_t)(n + 8), (void*)(uintptr_t)(p + 4), 36);
    }
    for (i = 0; i < 4096; i++) {
        uint32_t link = rng_u32(r) & 0xFFFFC;
        *(uint32_t*)(uintptr_t)(HMOON_PS1_DB + 0x70 + 4 * i) = link;
        *(uint32_t*)(uintptr_t)(HMOON_NAT_DB + g_hmoon_ot_offset + 8 * i) = RAM_BASE | link;
        *(uint32_t*)(uintptr_t)(HMOON_NAT_DB + g_hmoon_ot_offset + 8 * i + 4) = rng_u32(r);
    }
    *(uint32_t*)(uintptr_t)HMOON_PRIM_PTR = HMOON_PS1_PRIM;
    *(uint32_t*)(uintptr_t)BATTLE_DB_PTR = HMOON_PS1_DB;
    t->args[0] = HMOON_WORK;
    snprintf(t->desc, sizeof(t->desc), "offset=%d segments=%d angle=%d shade=%d mode=%d", w[12], w[13], w[14], w[15], w[16]);
}

static void normalize_hmoon_call(uint32_t callee, uint32_t* args, int native) {
    unsigned i;
    if (native && callee == ROT_AVERAGE4) {
        for (i = 4; i < 8; i++) {
            uint32_t off = args[i] - HMOON_NAT_PRIM;
            // Only known x/y output fields translate; wrong offsets stay wrong.
            uint32_t field = off % g_native_poly_ft4_size;
            if (off < HMOON_PACKETS * g_native_poly_ft4_size && (field == 12 || field == 20 || field == 28 || field == 36)) {
                args[i] = HMOON_PS1_PRIM + off / g_native_poly_ft4_size * 40 + field - 4;
            }
        }
    }
}

static uint32_t nat_hmoon(const Trial* t) {
    *(uint32_t*)(uintptr_t)HMOON_PRIM_PTR = HMOON_NAT_PRIM;
    *(uint32_t*)(uintptr_t)BATTLE_DB_PTR = HMOON_NAT_DB;
    func_801B05E8((void*)(uintptr_t)t->args[0]);
    return 0;
}

static int check_hmoon(const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t len) {
    uint8_t* ram = g_ram_base();
    unsigned i, j;
    (void)t;
    (void)ret_orig;
    (void)ret_nat;
    if (rd32(orig, HMOON_PRIM_PTR) != HMOON_PS1_PRIM + HMOON_PACKETS * 40 ||
        rd32(ram, HMOON_PRIM_PTR) != HMOON_NAT_PRIM + HMOON_PACKETS * g_native_poly_ft4_size ||
        rd32(orig, BATTLE_DB_PTR) != HMOON_PS1_DB || rd32(ram, BATTLE_DB_PTR) != HMOON_NAT_DB) {
        snprintf(out, len, "hmoon packet or draw pointer differs");
        return 1;
    }
    for (i = 0; i < HMOON_PACKETS; i++) {
        uint32_t p = HMOON_PS1_PRIM + i * 40, n = HMOON_NAT_PRIM + i * g_native_poly_ft4_size;
        uint32_t tag = rd32(orig, p);
        if (rd32(ram, n) != hmoon_link(tag) || rd32(ram, n + 4) != tag >> 24) {
            snprintf(out, len, "hmoon packet %u tag differs", i);
            return 1;
        }
        for (j = 4; j < 40; j++) {
            if (orig[p + j - RAM_BASE] != ram[n + 4 + j - RAM_BASE]) {
                snprintf(out, len, "hmoon packet %u byte %u: original %02X, C %02X", i, j,
                         orig[p + j - RAM_BASE], ram[n + 4 + j - RAM_BASE]);
                return 1;
            }
        }
    }
    for (i = 0; i < 4096; i++) {
        uint32_t p = HMOON_PS1_DB + 0x70 + 4 * i, n = HMOON_NAT_DB + g_hmoon_ot_offset + 8 * i;
        if (rd32(ram, n) != hmoon_link(rd32(orig, p)) || rd32(ram, n + 4) != rd32(orig, n + 4)) {
            snprintf(out, len, "hmoon ordering table entry %u differs", i);
            return 1;
        }
    }
    memcpy(ram + HMOON_PRIM_PTR - RAM_BASE, orig + HMOON_PRIM_PTR - RAM_BASE, 4);
    memcpy(ram + BATTLE_DB_PTR - RAM_BASE, orig + BATTLE_DB_PTR - RAM_BASE, 4);
    memcpy(ram + HMOON_PS1_PRIM - RAM_BASE, orig + HMOON_PS1_PRIM - RAM_BASE, HMOON_PACKETS * 40);
    memcpy(orig + HMOON_NAT_PRIM - RAM_BASE, ram + HMOON_NAT_PRIM - RAM_BASE, HMOON_PACKETS * g_native_poly_ft4_size);
    memcpy(ram + HMOON_PS1_DB + 0x70 - RAM_BASE, orig + HMOON_PS1_DB + 0x70 - RAM_BASE, 4096 * 4);
    memcpy(orig + HMOON_NAT_DB + g_hmoon_ot_offset - RAM_BASE, ram + HMOON_NAT_DB + g_hmoon_ot_offset - RAM_BASE, 4096 * 8);
    return 0;
}
