// Submar equivalent bodies. Inputs use the PS1 data layouts.
void func_800A8124(void* angle, void* out);

static void gen_8124(Rng* r, Trial* t, const Case* c) {
    int16_t* angle = (int16_t*)(uintptr_t)TEST_AREA;
    int i;
    gen_gte_random(r);
    rng_fill(r, TEST_AREA, 0x100);
    for (i = 0; i < 3; i++) {
        angle[i] = edge16(r);
    }
    t->args[0] = TEST_AREA;
    t->args[1] = TEST_AREA + 0x40;
    snprintf(t->desc, sizeof(t->desc), "angles={%d,%d,%d}", angle[0], angle[1], angle[2]);
}

static uint32_t nat_8124(const Trial* t) {
    func_800A8124((void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1]);
    return 0;
}

void func_800A832C(void);
static const CallStub submar_832c_stubs[] = {{"AkaoExec", 0x8002DA7CU, 0, 0, 0, NULL}};

static void gen_832c(Rng* r, Trial* t, const Case* c) {
    uint8_t* state = (uint8_t*)(uintptr_t)SUBMAR_STATE;
    int i, column, row;
    int32_t x, y, z;
    static const int16_t pitch_edges[] = {-4097, -4096, -1024, -1023, -16, -15, -1, 0, 1, 15, 16, 1023, 1024, 4095};
    gen_gte_random(r);
    rng_fill(r, SUBMAR_STATE, 0xC4);
    rng_fill(r, 0x800AD470U, 16);
    rng_fill(r, 0x800AD95CU, 0x20);
    rng_fill(r, 0x800B5F4CU - 0x2000, 0x14000);
    x = rng_range(r, -0x900000, 0x900000);
    z = rng_range(r, -0x900000, 0x900000);
    y = rng_range(r, -0x10000, 0x420000);
    *(int32_t*)(state + 0) = x;
    *(int32_t*)(state + 4) = y;
    *(int32_t*)(state + 8) = z;
    *(int32_t*)(state + 0xAC) = rng_range(r, 0, 0x4000);
    *(int16_t*)(state + 0x14) = pitch_edges[rng_below(r, 14)];
    *(int16_t*)(state + 0x5C) = pitch_edges[rng_below(r, 14)];
    *(int32_t*)(uintptr_t)0x800B1E64U = rng_range(r, 0, 0x100000);
    *(int32_t*)(uintptr_t)0x800AD934U = rng_range(r, 0, 120);
    for (i = 0; i < 4; i++) {
        static const uint32_t timers[] = {0, 1, 0x10000, 0x10001, 0x10002, 0x1FFFF, 0x20000, 0xFFFFFFFF};
        *(uint32_t*)(state + 0xB4 + i * 4) = timers[rng_below(r, 8)];
    }
    // Small movement keeps all speculative grid reads inside mapped, initialized RAM.
    for (i = 0; i < 3; i++) {
        *(int16_t*)(state + 0x2C + i * 2) = rng_range(r, -0x1000, 0x1000);
    }
    column = ((x >> 12) + 0x800) / 64;
    row = (0x800 - (z >> 12)) / 64;
    if (column < 0) {
        column = 0;
    }
    if (column > 63) {
        column = 63;
    }
    if (row < 0) {
        row = 0;
    }
    if (row > 63) {
        row = 63;
    }
    // Alternate pickup flags and depths around the current position.
    *(uint16_t*)(uintptr_t)(0x800B5F4CU + (row * 64 + column) * 16 + 10) =
        (t->index % 3 == 0) ? 0x2000 : (t->index % 3 == 1) ? 0xA000 : 0;
    *(uint16_t*)(uintptr_t)(0x800B5F4CU + (row * 64 + column) * 16 + 12) = (y >> 12) + rng_range(r, -1, 64);
    snprintf(t->desc, sizeof(t->desc), "pos={%d,%d,%d} pitch=%d", x, y, z, *(int16_t*)(state + 0x14));
}
static uint32_t nat_832c(const Trial* t) {
    func_800A832C();
    return 0;
}

void func_800A36F4(void);
#define SUBMAR_ENEMIES 0x800B08ECU
#define SUBMAR_SHOTS 0x800F5F6CU
static void gen_36f4(Rng* r, Trial* t, const Case* c) {
    unsigned i, j;
    int mode = t->index % 12;
    static const int16_t angles[] = {-4096, -2049, -2048, -2047, -769, -768, -767, -8, -4, -1, 0, 1, 4, 8, 2047, 2048, 2049, 4095};
    static const int32_t states[] = {0, 0x100, 0x200, 0x400, 0x800, 0x1234};
    static const uint32_t timers[] = {0, 0x10000, 0x10001, 0x10002, 0x1FFFF, 0x20000, 0x30000, 0xFFFFFFFF};
    gen_gte_random(r);
    rng_fill(r, SUBMAR_STATE, 0xC4);
    rng_fill(r, 0x800AD8D4U, 0x20);
    rng_fill(r, 0x800AEA08U, 0x18);
    *(int32_t*)(uintptr_t)SUBMAR_STATE = rng_range(r, -100, 100) * 4096;
    *(int32_t*)(uintptr_t)(SUBMAR_STATE + 4) = rng_range(r, 0, 100) * 4096;
    *(int32_t*)(uintptr_t)(SUBMAR_STATE + 8) = rng_range(r, -100, 100) * 4096;
    *(int32_t*)(uintptr_t)0x800AD8D4U = rng_range(r, -8192, 8192);
    *(int32_t*)(uintptr_t)0x800AD8D8U = mode < 4 ? -0x1000000 : rng_range(r, -8192, 8192);
    *(int32_t*)(uintptr_t)0x800AD8F0U = rng_below(r, 2);
    *(int32_t*)(uintptr_t)0x800AEA0CU = rng_below(r, 2);
    *(int32_t*)(uintptr_t)0x800AEA10U = rng_range(r, 0, 8192);
    *(int32_t*)(uintptr_t)0x800AEA14U = rng_range(r, 0, 8192);
    *(int32_t*)(uintptr_t)0x800AEA1CU = rng_range(r, 0, 8192);
    rng_fill(r, 0x800B5F4CU, 0x10000);
    for (i = 0; i < 4096; i++) *(uint16_t*)(uintptr_t)(0x800B5F4CU + i * 16 + 14) = rng_below(r, 1024);
    rng_fill(r, SUBMAR_SHOTS, 32 * 0xC8);
    for (i = 0; i < 32; i++) *(int32_t*)(uintptr_t)(SUBMAR_SHOTS + i * 0xC8 + 0x7C) = rng_below(r, 3);
    rng_fill(r, SUBMAR_ENEMIES, 12 * 0x74);
    rng_fill(r, TEST_AREA, 24 * 0x20);
    for (i = 0; i < 12; i++) {
        uint8_t* obj = (uint8_t*)(uintptr_t)(SUBMAR_ENEMIES + i * 0x74);
        int32_t* waypoint = (int32_t*)(uintptr_t)(TEST_AREA + i * 0x40);
        int32_t* next = waypoint + 8;
        int32_t flags[] = {0, 1, 2, 3, 0x20, 0x22, 0x24};
        *(int32_t*)(obj + 0x34) = flags[rng_below(r, 7)];
        *(int32_t*)(obj + 0x38) = states[rng_below(r, 6)];
        *(int32_t*)(obj + 0x3C) = rng_range(r, -2, 2);
        *(int32_t*)(obj + 0x10) = rng_range(r, -1, 8);
        *(int32_t*)(obj + 0x2C) = rng_range(r, 0, 0x10000);
        *(int32_t*)(obj + 0x30) = *(int32_t*)(obj + 0x2C) + rng_range(r, -16, 16);
        *(int32_t*)(obj + 0x58) = TEST_AREA + i * 0x40;
        *(int32_t*)(obj + 0x5C) = rng_range(r, 0, 4096);
        for (j = 0; j < 3; j++) {
            int32_t player = *(int32_t*)(uintptr_t)(SUBMAR_STATE + j * 4);
            int32_t distance = mode < 4 ? rng_range(r, -200, 200) : rng_range(r, -1800, 1800);
            if (mode == 10) distance = rng_range(r, -2, 2);
            *(int32_t*)(obj + j * 4) = player + distance * 4096;
            *(int16_t*)(obj + 0x1C + j * 2) = angles[rng_below(r, 18)];
            *(int16_t*)(obj + 0x24 + j * 2) = angles[rng_below(r, 18)];
            *(int16_t*)(obj + 0x14 + j * 2) = edge16(r);
            waypoint[j] = *(int32_t*)(obj + j * 4) + rng_range(r, -512, 512) * 4096;
            if (mode == 11) waypoint[j] = *(int32_t*)(obj + j * 4);
            next[j] = waypoint[j];
        }
        waypoint[4] = rng_range(r, -1, 4096);
        waypoint[5] = rng_range(r, 0, 0x10000);
        waypoint[6] = TEST_AREA + i * 0x40 + 0x20;
        next[4] = waypoint[4];
        next[5] = waypoint[5];
        next[6] = TEST_AREA + i * 0x40;
        for (j = 0; j < 4; j++) *(uint32_t*)(obj + 0x60 + j * 4) = timers[rng_below(r, 8)];
    }
    snprintf(t->desc, sizeof(t->desc), "mode=%d first flags=%X pitch=%d yaw=%d target={%d,%d} speed=%d", mode,
        *(uint32_t*)(uintptr_t)(SUBMAR_ENEMIES+0x34), *(int16_t*)(uintptr_t)(SUBMAR_ENEMIES+0x1C),
        *(int16_t*)(uintptr_t)(SUBMAR_ENEMIES+0x1E), *(int16_t*)(uintptr_t)(SUBMAR_ENEMIES+0x24),
        *(int16_t*)(uintptr_t)(SUBMAR_ENEMIES+0x26), *(int32_t*)(uintptr_t)(SUBMAR_ENEMIES+0x2C));
}
static uint32_t nat_36f4(const Trial* t) {
    func_800A36F4();
    return 0;
}

// Orientation callers share scratchpad vectors and a three-axis fallback.
void func_800A32C8(void);
void func_800A96C8(void);

static void effect_submar_normal(const uint32_t* args, uint32_t seed) {
    Rng r = {seed};
    int32_t* v = (int32_t*)(uintptr_t)args[0];
    unsigned i;
    for (i = 0; i < 3; i++) {
        v[i] = edge16(&r);
    }
    // The real normalizer overwrites data registers but preserves the matrix.
    for (i = 8; i < 32; i++) {
        gte_data_write(i, rng_u32(&r));
    }
}

static const CallStub submar_32c8_stubs[] = {
    {"func_800A35F4", 0x800A35F4U, 1, 0, 3, effect_submar_normal},
    {"func_800A3534", 0x800A3534U, 2, 0, 0x1FFF, NULL, -4096},
};
static const CallStub submar_96c8_stubs[] = {
    {"func_800A99D4", 0x800A99D4U, 1, 0, 3, effect_submar_normal},
    {"func_800A9914", 0x800A9914U, 2, 0, 0x1FFF, NULL, -4096},
};

static void gen_submar_orientation(Rng* r, Trial* t, const Case* c) {
    unsigned i;
    int small = c->variant == 0;
    uint32_t base = small ? 0x800B08ECU : 0x800F5F6CU;
    unsigned stride = small ? 0x74 : 0xC8;
    unsigned count = small ? 12 : 32;
    gen_gte_random(r);
    rng_fill(r, SPAD_BASE, SPAD_SIZE);
    rng_fill(r, base, count * stride);
    rng_fill(r, TEST_AREA, 32 * 32);
    // The fallback constants overlap the square-root table; use the loaded bytes.
    rng_fill(r, 0x800B5F3CU, 16);
    for (i = 0; i < count; i++) {
        int32_t* obj = (int32_t*)(uintptr_t)(base + stride * i);
        if (small) {
            obj[0x34 / 4] = (rng_u32(r) & ~3U) | ((t->index + i) % 4);
            obj[0x58 / 4] = TEST_AREA + i * 32;
        }
        if (t->index % 8 == 0) {
            // Equal and nearly equal targets exercise zero displacements.
            uint32_t target = small ? TEST_AREA + i * 32 : base + stride * i + 0x10;
            memcpy((void*)(uintptr_t)target, obj, 12);
        }
    }
    snprintf(t->desc, sizeof(t->desc), "orientation count=%u small=%d", count, small);
}

static uint32_t nat_32c8(const Trial* t) {
    func_800A32C8();
    return 0;
}
static uint32_t nat_96c8(const Trial* t) {
    func_800A96C8();
    return 0;
}
