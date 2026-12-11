// Condor's input frame: record calls, intermediate sounds and the local spawn point.
int16_t func_800A9B20(uint8_t* first, uint8_t* second);
#define CI_CAPTURE 0x801D0000U
#define CI_SPAWN (GUEST_SP - 0x50 + 0x10)
static unsigned ci_side, ci_sounds[2];
static uint32_t ci_native_spawn;
static void ci_sound(const uint32_t* a, uint32_t seed) {
    memcpy((void*)(uintptr_t)(CI_CAPTURE + 12 * ci_sounds[ci_side]++), (void*)(uintptr_t)0x8009A000U, 12);
}
static void ci_hit(const uint32_t* a, uint32_t seed) { *(uint16_t*)(uintptr_t)0x8012B85C = seed % 4; }
static void ci_action(const uint32_t* a, uint32_t seed) { *(uint16_t*)(uintptr_t)0x8012C010 = seed % 3; }
static void ci_move(const uint32_t* a, uint32_t seed) {
    Rng r = {seed};
    uint32_t pos = *(uint16_t*)(uintptr_t)0x8012C5CC ? 0x8012C3A4 : 0x8012C3AC;
    if (*(uint32_t*)(uintptr_t)0x8012C3E8 != 3 && !*(uint32_t*)(uintptr_t)0x8012C3EC) {
        pos = 0x8012C3A4;
    }
    *(int16_t*)(uintptr_t)pos = rng_range(&r, -1024, 2048);
    *(int16_t*)(uintptr_t)(pos + 2) = rng_range(&r, -1024, 2048);
    *(uint16_t*)(uintptr_t)0x8012C434 = rng_below(&r, 256);
    *(uint16_t*)(uintptr_t)0x8012C438 = rng_below(&r, 512);
}
static void ci_menu(const uint32_t* a, uint32_t seed) {
    Rng r = {seed};
    *(uint8_t*)(uintptr_t)0x8012C56C = rng_below(&r, 4);
    *(uint8_t*)(uintptr_t)0x8012C570 = rng_below(&r, 8);
    *(uint8_t*)(uintptr_t)0x8012C574 = rng_below(&r, 8);
    *(uint8_t*)(uintptr_t)0x8012C578 = rng_below(&r, 8);
}
static void ci_transition(const uint32_t* a, uint32_t seed) {
    Rng r = {seed};
    *(uint32_t*)(uintptr_t)0x8012C3E8 = rng_below(&r, 4);
    *(uint32_t*)(uintptr_t)0x8012C3EC = rng_below(&r, 2) ? 0 : 16;
    *(uint16_t*)(uintptr_t)0x8012C41C = rng_below(&r, 3) ? rng_below(&r, 40) : 0xFFFF;
}
static CallStub ci_stubs[] = {
    {"InputReadPadsRaw", 0x8001C808, 0, 0, 0xFFFF},
    {"AkaoExec", 0x8002DA7C, 0, 0, 0, ci_sound},
    {"CondorTrySpawn", 0x800A94B0, 0},
    {"LoadImage", 0x80044000, 2},
    {"SetRotMatrix", 0x8003B48C, 1, 0, 0, effect_magic_set_rot},
    {"SetTransMatrix", 0x8003B51C, 1, 0, 0, effect_magic_set_trans},
    {"func_800A1EEC", 0x800A1EEC, 1, 0, 31, ci_hit, -1},
    {"func_800A2D68", 0x800A2D68, 0},
    {"func_800A2FD4", 0x800A2FD4, 2},
    {"func_800A427C", 0x800A427C, 0},
    {"func_800A77EC", 0x800A77EC, 0},
    {"func_800A8D08", 0x800A8D08, 0, 0, 0, ci_transition},
    {"func_800A95E8", 0x800A95E8, 0},
    {"func_800AB5BC", 0x800AB5BC, 0, 0, 0, ci_menu},
    {"func_800AB6B0", 0x800AB6B0, 1, 0, 0, ci_move},
    {"func_800AC68C", 0x800AC68C, 2, 0, 3},
    {"func_800AD02C", 0x800AD02C, 0, 0, 0, ci_transition},
    {"func_800AD288", 0x800AD288, 0, 0, 0, ci_action},
};
static void normalize_ci(uint32_t callee, uint32_t* a, int native) {
    ci_side = native;
    if (callee == 0x800AC68C) {
        if (native && !ci_native_spawn && a[1] >= 0x80200000U) {
            ci_native_spawn = a[1];
        }
        if (a[1] == (native ? ci_native_spawn : CI_SPAWN)) {
            memcpy((void*)(uintptr_t)(CI_CAPTURE + 0x1000), (void*)(uintptr_t)a[1], 6);
            a[1] = CI_SPAWN;
        }
    }
}
static void gen_ci(Rng* r, Trial* t, const Case* c) {
    static const uint16_t masks[] = {0xFFFF, 0xF00F, 0xF0, 0xF, 0x30, 0xC0, 0x800, 0x100, 1};
    static const uint16_t acceleration[] = {0, 1, 2, 3, 15, 16, 65535};
    unsigned i, b, j;
    uint8_t* ram = g_ram_base();
    gen_cf(r, t, c);
    memset(ci_sounds, 0, sizeof(ci_sounds));
    ci_native_spawn = 0;
    ci_side = 0;
    memset((void*)(uintptr_t)CI_CAPTURE, 0, 0x1100);
    rng_fill(r, 0x8009A000, 0x24);
    rng_fill(r, TEST_AREA, 256);
    *(uint32_t*)(uintptr_t)0x8012C3EC = rng_below(r, 5) ? 0 : rng_range(r, 1, 16);
    *(uint32_t*)(uintptr_t)0x8012C3E8 = (t->index / 9) % 4;
    *(uint32_t*)(uintptr_t)0x8012C394 = rng_below(r, 2) ? rng_below(r, 65536) : 0;
    *(uint32_t*)(uintptr_t)0x8012C408 = rng_range(r, -1, 4);
    *(uint16_t*)(uintptr_t)0x8012C5CC = rng_below(r, 5) ? 0 : 1;
    *(uint16_t*)(uintptr_t)0x8012C41C = rng_below(r, 3) ? rng_below(r, 40) : 0xFFFF;
    *(uint16_t*)(uintptr_t)0x8012C4E0 = rng_below(r, 40);
    *(uint16_t*)(uintptr_t)0x8012C4E4 = rng_range(r, -1, 2);
    *(uint16_t*)(uintptr_t)0x8012C4E8 = rng_range(r, -1, 10);
    *(uint16_t*)(uintptr_t)0x8012C428 = rng_below(r, 2);
    *(uint16_t*)(uintptr_t)0x8012C454 = acceleration[(t->index / 36) % 7];
    *(uint16_t*)(uintptr_t)0x8012C5D4 = rng_range(r, 0, 5);
    *(uint16_t*)(uintptr_t)0x8012C434 = rng_below(r, 256);
    *(uint16_t*)(uintptr_t)0x8012C438 = rng_below(r, 512);
    *(uint8_t*)(uintptr_t)0x8012C56C = rng_below(r, 4);
    ci_stubs[0].return_mask = masks[t->index % 9];
    ci_stubs[0].return_bias = 0;
    for (i = 0; i < 4; i++) {
        *(int16_t*)(uintptr_t)(0x8012C3A4 + (i / 2) * 8 + (i % 2) * 2) = rng_range(r, -1024, 2048);
    }
    // Include unit -1 because a mode-three lookup can inspect the old selection sentinel.
    for (i = 0; i < 41; i++) {
        uint8_t* u = (void*)(uintptr_t)(0x800BE8C0 + (i - 1) * 0x78);
        *(uint16_t*)(u + 6) = rng_below(r, 20);
        *(int16_t*)(u + 0x48) = rng_range(r, -1024, 2048);
        *(int16_t*)(u + 0x4A) = rng_range(r, -1024, 2048);
    }
    // Enumerate zero-axis and sub-pixel scrolls in all three inline scroll blocks.
    if (t->index < 108) {
        static const int16_t deltas[][2] = {
            {0, 0}, {0, 1024}, {1024, 0}, {1, 1024}, {1024, 1}, {-1024, -1}, {-1, -1024}, {0, -1024}, {-1024, 0}};
        unsigned context = (t->index / 9) % 3, edge = t->index % 9;
        *(uint32_t*)(uintptr_t)0x8012C3EC = 0;
        *(uint32_t*)(uintptr_t)0x8012C3E8 = context ? 3 : 1;
        *(uint32_t*)(uintptr_t)0x8012C394 = 0;
        *(uint32_t*)(uintptr_t)0x8012C404 = 0;
        *(uint16_t*)(uintptr_t)0x8012C5CC = context ? 0 : 1;
        *(uint16_t*)(uintptr_t)0x8012C5C0 = 1;
        *(uint16_t*)(uintptr_t)0x8012C41C = 0;
        *(uint16_t*)(uintptr_t)0x8012C4E0 = 0;
        *(uint32_t*)(uintptr_t)0x8012C3A4 = 0;
        *(uint32_t*)(uintptr_t)0x8012C3AC = 0;
        *(int16_t*)(uintptr_t)(context ? 0x8012C3A4 : 0x800BE908) = deltas[edge][0];
        *(int16_t*)(uintptr_t)(context ? 0x8012C3A6 : 0x800BE90A) = deltas[edge][1];
        ci_stubs[0].return_mask = 1;
        ci_stubs[0].return_bias = context == 2 ? 0x40 : 0x20;
    }
    for (b = 0; b < 2; b++) {
        *(uint8_t*)(uintptr_t)(CF_PS1_DRAW + b * 0x69BC + 0x5334) = rng_below(r, 2) ? 80 : 81;
        for (j = 0; j < 5; j++) {
            cf_copy_span(ram + CF_NAT_DRAW - RAM_BASE + b * g_condor_frame_layout[0],
                         ram + CF_PS1_DRAW - RAM_BASE + b * 0x69BC, cf_spans[j]);
        }
    }
    memcpy(cf_initial_draw, ram + CF_NAT_DRAW - RAM_BASE, 2 * g_condor_frame_layout[0]);
    t->args[0] = TEST_AREA;
    t->args[1] = TEST_AREA + 0x80;
    snprintf(t->desc, sizeof(t->desc), "mode=%u state=%u input-mask=%X selected=%d", *(uint32_t*)(uintptr_t)0x8012C3E8,
             *(uint32_t*)(uintptr_t)0x8012C3EC, ci_stubs[0].return_mask, *(int16_t*)(uintptr_t)0x8012C41C);
}
static uint32_t nat_ci(const Trial* t) {
    *(uint32_t*)(uintptr_t)CONDOR_DRAW_PTR = CF_NAT_DRAW + cf_active * g_condor_frame_layout[0];
    return func_800A9B20((void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1]);
}
