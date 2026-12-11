// Question-29 MAGIC callers. Stubs model outputs; their callees are not tested.
#define EFFECT_SLOTS 0x80162978U
#define EFFECT_CURSOR 0x8015169CU
#define PAUSE_FLAG 0x80062D98U
#define APPLY_SV 0x8003B2CCU
#define APPLY_LV 0x8003AB84U
#define VECTOR_NORMAL 0x8003A08CU
#define EFFECT_REGISTER 0x800BBEACU
#define SATAN_QUEUE 0x801B43B0U
#define SATAN_POSITION (GUEST_SP - 0x70 + 0x10)
#define SATAN_DIRECTION (GUEST_SP - 0x70 + 0x18)
static uint32_t satan_native_position, satan_native_direction;
void func_801B4B98(void);

// Hash initialized input components, excluding SVECTOR/VECTOR padding.
static uint32_t magic_hash(uint32_t addr, unsigned bytes) {
    const uint8_t* p = (const uint8_t*)(uintptr_t)addr;
    uint32_t h = 2166136261U;
    unsigned i;
    for (i = 0; i < bytes; i++) {
        h = (h ^ p[i]) * 16777619U;
    }
    return h;
}

static void effect_magic_sv(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ magic_hash(args[0], 18) ^ magic_hash(args[1], 6)};
    int16_t* out = (int16_t*)(uintptr_t)args[2];
    unsigned i;
    for (i = 0; i < 3; i++) {
        out[i] = edge16(&r);
    }
}

static void effect_magic_lv(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ magic_hash(args[0], 18) ^ magic_hash(args[1], 12)};
    int32_t* out = (int32_t*)(uintptr_t)args[2];
    unsigned i;
    for (i = 0; i < 3; i++) {
        out[i] = rng_range(&r, -4096, 4096);
    }
}

static void effect_magic_normal(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ magic_hash(args[0], 12)};
    int32_t* out = (int32_t*)(uintptr_t)args[1];
    unsigned i;
    for (i = 0; i < 3; i++) {
        out[i] = rng_range(&r, -4096, 4096);
    }
}

static const CallStub satan_stubs[] = {
    {"ApplyMatrixSV", APPLY_SV, 3, 0, 0, effect_magic_sv},
    {"ApplyMatrixLV", APPLY_LV, 3, 0, 0, effect_magic_lv},
    {"VectorNormal", VECTOR_NORMAL, 2, 0, 0, effect_magic_normal},
    {"BattleEffectRegister", EFFECT_REGISTER, 1, 0, 31, NULL, 32},
    {"func_801B43B0", SATAN_QUEUE, 2, 0, 0, NULL},
};

static void normalize_satan_call(uint32_t callee, uint32_t* args, int native) {
    if (callee == APPLY_SV) {
        if (native && args[2] >= 0x80200000U && !satan_native_position) {
            satan_native_position = args[2];
        }
        if (args[2] == (native ? satan_native_position : SATAN_POSITION)) {
            args[2] = SATAN_POSITION;
        }
    } else if (callee == VECTOR_NORMAL) {
        if (native && args[1] >= 0x80200000U && !satan_native_direction) {
            satan_native_direction = args[1];
        }
        if (args[1] == (native ? satan_native_direction : SATAN_DIRECTION)) {
            args[1] = SATAN_DIRECTION;
        }
    } else if (callee == APPLY_LV && args[1] == (native ? satan_native_direction : SATAN_DIRECTION)) {
        // Log the local vector's value as well as its logical identity.
        args[1] = SATAN_DIRECTION ^ magic_hash(args[1], 12);
    }
}

static void gen_satan(Rng* r, Trial* t, const Case* c) {
    static const int16_t edges[] = {-32768, -1, 0, 1, 8, 9, 10, 11, 12, 13, 32767};
    uint32_t cursor = rng_below(r, 32), i, initial = rng_below(r, 8), available = 8 - initial;
    int16_t frame = t->index < 22 ? edges[t->index / 2] : edge16(r);
    (void)c;
    gen_gte_random(r);
    satan_native_position = satan_native_direction = 0;
    rng_fill(r, EFFECT_SLOTS, 64 * 32);
    rng_fill(r, 0x801C8454, 8 * 0x38 + 4);
    rng_fill(r, 0x801E0824, 32);
    rng_fill(r, 0x801E11F0, 8 * 0x98);
    rng_fill(r, 0x801E16B0, 8 * 0x2C);
    rng_fill(r, 0x801E1810, 8 * 64);
    rng_fill(r, 0x801C8614, 16);
    *(int16_t*)(uintptr_t)EFFECT_CURSOR = cursor;
    *(int16_t*)(uintptr_t)(EFFECT_SLOTS + cursor * 32 + 2) = frame;
    *(uint8_t*)(uintptr_t)PAUSE_FLAG = t->index < 22 ? t->index % 2 : rng_below(r, 4) == 0;
    *(int32_t*)(uintptr_t)0x801E11EC = initial;
    for (i = 0; i < 3; i++) {
        *(int32_t*)(uintptr_t)(0x801E0838 + i * 4) = rng_range(r, -4096, 4096);
    }
    for (i = 0; i < 8; i++) {
        int32_t trigger = rng_below(r, 2) ? frame : rng_range(r, -1, 10);
        if (trigger == frame) {
            if (available) {
                available--;
            } else {
                trigger = 0x10000; // Keep the eight motion slots in bounds.
            }
        }
        *(int32_t*)(uintptr_t)(0x801C8454 + i * 0x38) = trigger;
    }
    snprintf(t->desc, sizeof(t->desc), "frame=%d pause=%u cursor=%u initial=%u", frame, *(uint8_t*)(uintptr_t)PAUSE_FLAG, cursor, initial);
}

static uint32_t nat_satan(const Trial* t) {
    (void)t;
    func_801B4B98();
    return 0;
}

#define GEOM_OFFSET 0x8003B64CU
#define GEOM_SCREEN 0x8003B66CU
#define GET_TPAGE 0x8004656CU
#define PS1_RAND 0x80042DA8U
void func_801B0240(void);

static void effect_geom_offset(const uint32_t* args, uint32_t seed) {
    Rng r = {seed};
    *(int32_t*)(uintptr_t)args[0] = edge16(&r);
    *(int32_t*)(uintptr_t)args[1] = edge16(&r);
}

static const CallStub nanntoka_stubs[] = {
    {"rand", PS1_RAND, 0, 0, 0x7FFF, NULL},
    {"GetTPage", GET_TPAGE, 4, 0, 0xFFFF, NULL},
    {"ReadGeomOffset", GEOM_OFFSET, 2, 0, 0, effect_geom_offset},
    {"ReadGeomScreen", GEOM_SCREEN, 0, 0, 0xFFFF, NULL, -32768},
};

static void normalize_nanntoka_call(uint32_t callee, uint32_t* args, int native) {
    if (callee == GEOM_OFFSET && args[0] != args[1]) {
        if (!native) {
            if (args[0] == GUEST_SP - 0x48 + 0x10) {
                args[0] = 0x100;
            }
            if (args[1] == GUEST_SP - 0x48 + 0x14) {
                args[1] = 0x104;
            }
        } else {
            // Host stack locals have no PS1 address. Fixed RAM pointers stay literal.
            if (args[0] >= 0x80200000U) {
                args[0] = 0x100;
            }
            if (args[1] >= 0x80200000U) {
                args[1] = 0x104;
            }
        }
    }
}

static void gen_nanntoka(Rng* r, Trial* t, const Case* c) {
    (void)c;
    gen_gte_random(r);
    rng_fill(r, 0x801DBEF8, 21 * 40 * 24);
    rng_fill(r, 0x801E0DB8, 15 * 8);
    rng_fill(r, 0x801E0E30, 15 * 8);
    snprintf(t->desc, sizeof(t->desc), "840 particles; seeded geometry, UV page and rand outputs");
}

static uint32_t nat_nanntoka(const Trial* t) {
    (void)t;
    func_801B0240();
    return 0;
}

#define ROT_MATRIX 0x8003BF8CU
#define SCALE_MATRIX 0x8003B35CU
#define COMP_MATRIX 0x8003A63CU
#define SET_ROT_MATRIX 0x8003B48CU
#define SET_TRANS_MATRIX 0x8003B51CU
#define BATTLE_MATRIX_POSITION 0x800D4284U
#define RENDER_SPRITE 0x800D4D90U
#define LGIRL_QUEUE_CALL 0x801B0078U
#define LGIRL_BASE (GUEST_SP - 0xA8 + 0x18)
#define LGIRL_MATRIX (GUEST_SP - 0xA8 + 0x38)
#define LGIRL_SCALE (GUEST_SP - 0xA8 + 0x58)
#define LGIRL_ROTATION (GUEST_SP - 0xA8 + 0x10)
#define LGIRL_DB (TEST_AREA + 0x10000)
extern const unsigned g_lgirl_ot_offset;
static uint32_t lgirl_native_base, lgirl_native_matrix, lgirl_native_scale;
void func_801B0270(void);

static void magic_fill_matrix(uint32_t addr, uint32_t seed) {
    Rng r = {seed};
    int16_t* m = (int16_t*)(uintptr_t)addr;
    int32_t* trans = (int32_t*)(uintptr_t)(addr + 20);
    unsigned i;
    for (i = 0; i < 10; i++) {
        m[i] = edge16(&r);
    }
    for (i = 0; i < 3; i++) {
        trans[i] = rng_range(&r, -4096, 4096);
    }
}

static void effect_magic_rot(const uint32_t* args, uint32_t seed) {
    magic_fill_matrix(args[1], seed ^ magic_hash(args[0], 6));
}

static void effect_magic_scale(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ magic_hash(args[0], 32) ^ magic_hash(args[1], 12)};
    int16_t* m = (int16_t*)(uintptr_t)args[0];
    unsigned i;
    for (i = 0; i < 9; i++) {
        m[i] = edge16(&r);
    }
}

static void effect_magic_comp(const uint32_t* args, uint32_t seed) {
    magic_fill_matrix(args[2], seed ^ magic_hash(args[0], 32) ^ magic_hash(args[1], 32));
}

static void effect_magic_position(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ magic_hash(args[0], 6) ^ magic_hash(args[2], 32)};
    int32_t* trans = (int32_t*)(uintptr_t)(args[2] + 20);
    unsigned i;
    for (i = 0; i < 3; i++) {
        trans[i] = rng_range(&r, -4096, 4096);
    }
}

static void effect_magic_set_rot(const uint32_t* args, uint32_t seed) {
    const uint16_t* m = (const uint16_t*)(uintptr_t)args[0];
    unsigned i;
    (void)seed;
    for (i = 0; i < 4; i++) {
        gte_ctrl_write(i, m[i * 2] | (uint32_t)m[i * 2 + 1] << 16);
    }
    gte_ctrl_write(4, m[8]);
}

static void effect_magic_set_trans(const uint32_t* args, uint32_t seed) {
    const uint32_t* trans = (const uint32_t*)(uintptr_t)(args[0] + 20);
    unsigned i;
    (void)seed;
    for (i = 0; i < 3; i++) {
        gte_ctrl_write(5 + i, trans[i]);
    }
}

static void effect_lgirl_queue(const uint32_t* args, uint32_t seed) {
    Rng r = {seed};
    int32_t* q = (int32_t*)(uintptr_t)args[0];
    int32_t capacity = rng_range(&r, 1, 8);
    q[0] = rng_below(&r, capacity);
    q[1] = rng_below(&r, capacity);
    q[2] = rng_range(&r, 0, capacity);
    q[3] = capacity;
    q[4] = rng_range(&r, -1, capacity - 1);
    q[5] = rng_range(&r, -1, capacity - 1);
}

static const CallStub lgirl_stubs[] = {
    {"rsin", RSIN, 1, 0, 0x1FFF, NULL, -4096},
    {"rcos", 0x80039B40U, 1, 0, 0x1FFF, NULL, -4096},
    {"RotMatrix", ROT_MATRIX, 2, 0, 0, effect_magic_rot},
    {"ScaleMatrix", SCALE_MATRIX, 2, 0, 0, effect_magic_scale},
    {"CompMatrix", COMP_MATRIX, 3, 0, 0, effect_magic_comp},
    {"SetRotMatrix", SET_ROT_MATRIX, 1, 0, 0, effect_magic_set_rot},
    {"SetTransMatrix", SET_TRANS_MATRIX, 1, 0, 0, effect_magic_set_trans},
    {"BattleSetMatrixPosition", BATTLE_MATRIX_POSITION, 3, 0, 0, effect_magic_position},
    {"func_800D4D90", RENDER_SPRITE, 4, 0, 0x3FC, NULL, TEST_AREA + 0x30000},
    {"func_801B0078", LGIRL_QUEUE_CALL, 2, 0, 0, effect_lgirl_queue},
};

static uint32_t lgirl_local(uint32_t addr, uint32_t guest, uint32_t host, int native, unsigned bytes) {
    if (addr == (native ? host : guest)) {
        return guest ^ (bytes ? magic_hash(addr, bytes) : 0);
    }
    return addr;
}

static void normalize_lgirl_call(uint32_t callee, uint32_t* args, int native) {
    if (callee == ROT_MATRIX) {
        if (native && args[1] >= 0x80200000U && !lgirl_native_base) {
            lgirl_native_base = args[1];
        }
        // Only the initialized x/y/z components of the local rotation are inputs.
        if ((!native && args[0] == LGIRL_ROTATION) || (native && args[0] >= 0x80200000U)) {
            args[0] = LGIRL_ROTATION ^ magic_hash(args[0], 6);
        }
        args[1] = lgirl_local(args[1], LGIRL_BASE, lgirl_native_base, native, 0);
    } else if (callee == BATTLE_MATRIX_POSITION) {
        args[2] = lgirl_local(args[2], LGIRL_BASE, lgirl_native_base, native, 32);
    } else if (callee == SCALE_MATRIX) {
        if (native && !lgirl_native_matrix && args[0] >= 0x80200000U && args[1] >= 0x80200000U) {
            lgirl_native_matrix = args[0];
            lgirl_native_scale = args[1];
        }
        args[0] = lgirl_local(args[0], LGIRL_MATRIX, lgirl_native_matrix, native, 32);
        args[1] = lgirl_local(args[1], LGIRL_SCALE, lgirl_native_scale, native, 12);
    } else if (callee == COMP_MATRIX) {
        args[0] = lgirl_local(args[0], LGIRL_BASE, lgirl_native_base, native, 32);
        args[1] = lgirl_local(args[1], LGIRL_MATRIX, lgirl_native_matrix, native, 32);
        args[2] = lgirl_local(args[2], LGIRL_MATRIX, lgirl_native_matrix, native, 0);
    } else if (callee == SET_ROT_MATRIX || callee == SET_TRANS_MATRIX) {
        args[0] = lgirl_local(args[0], LGIRL_MATRIX, lgirl_native_matrix, native, 32);
    } else if (callee == RENDER_SPRITE) {
        if (args[0] == 0x801D0EA4U) {
            // Compare every intermediate color, not just the final descriptor in RAM.
            args[0] ^= magic_hash(args[0], 12);
        }
        if (native && args[1] == LGIRL_DB + g_lgirl_ot_offset) {
            args[1] = LGIRL_DB + 0x70;
        }
    }
}

static void gen_lgirl(Rng* r, Trial* t, const Case* c) {
    static const int16_t frames[] = {-32768, -1, 0, 5, 6, 13, 14, 19, 20, 21, 32767};
    uint32_t cursor = rng_below(r, 32), effect = EFFECT_SLOTS + cursor * 32;
    uint32_t queue = rng_below(r, 2), i, j;
    (void)c;
    gen_gte_random(r);
    lgirl_native_base = lgirl_native_matrix = lgirl_native_scale = 0;
    rng_fill(r, EFFECT_SLOTS, 32 * 32);
    // Full u8 sprite count, including flags beyond the usual model's count.
    rng_fill(r, 0x801D0D72, 0x1400);
    rng_fill(r, 0x801E8ECC, 8);
    rng_fill(r, 0x801E8ED4, 2 * 0x38);
    rng_fill(r, 0x801E8F44, 2 * 8 * 8);
    rng_fill(r, LGIRL_DB, g_lgirl_ot_offset + 64);
    *(uint32_t*)(uintptr_t)BATTLE_DB_PTR = LGIRL_DB;
    *(int16_t*)(uintptr_t)EFFECT_CURSOR = cursor;
    *(int16_t*)(uintptr_t)(effect + 0x1C) = queue;
    *(int16_t*)(uintptr_t)(effect + 2) = t->index < 22 ? frames[t->index / 2] : edge16(r);
    *(uint8_t*)(uintptr_t)PAUSE_FLAG = t->index < 22 ? (uint32_t)t->index % 2 : rng_below(r, 2);
    *(uint8_t*)(uintptr_t)0x801D0D72 = t->index & 255;
    *(uint32_t*)(uintptr_t)0x801E8EBC = TEST_AREA + 0x30000;
    for (i = 0; i < 2; i++) {
        int32_t* q = (int32_t*)(uintptr_t)(0x801E8ED4 + i * 0x38);
        int32_t cap = rng_range(r, 1, 8);
        q[0] = rng_below(r, cap);
        q[1] = rng_below(r, cap);
        q[2] = rng_range(r, 0, cap);
        q[3] = cap;
        q[4] = rng_range(r, -1, cap - 1);
        q[5] = rng_range(r, -1, cap - 1);
        for (j = 0; j < 8; j++) {
            q[6 + j] = 0x801E8F44 + 64 * i + 8 * j;
        }
    }
    snprintf(t->desc, sizeof(t->desc), "frame=%d pause=%u queue=%u cursor=%u sprites=%u",
             *(int16_t*)(uintptr_t)(effect + 2), *(uint8_t*)(uintptr_t)PAUSE_FLAG, queue, cursor, t->index & 255);
}

static uint32_t nat_lgirl(const Trial* t) {
    (void)t;
    func_801B0270();
    return 0;
}
