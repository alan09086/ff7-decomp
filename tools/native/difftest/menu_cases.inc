// Magic-menu calls and memory effects.
void func_801D0490(int32_t frame);
extern const unsigned g_mgicmenu_layout[];
#define MAGIC_CAPTURE (TEST_AREA + 0x60000)
static unsigned magic_capture_count[2];
static uint32_t magic_window_ptr[2], magic_rect_ptr[2];

static void effect_magic_rect(const uint32_t* args, uint32_t seed) {
    int16_t* rect = (void*)(uintptr_t)args[0];
    unsigned i;
    (void)seed;
    for (i = 0; i < 4; i++) {
        rect[i] = args[i + 1];
    }
}

static void effect_magic_buttons(const uint32_t* args, uint32_t seed) {
    Rng r = {seed};
    uint8_t* table = (void*)(uintptr_t)args[0];
    unsigned index = (args[0] - 0x801D2A7CU) / 18;
    unsigned columns = index == 2 ? 3 : index >= 3 ? 2 : 1;
    unsigned total = index == 2 ? 18 : index == 3 ? 8 : index == 4 ? 12 : 3;
    table[10] = rng_below(&r, columns);
    table[11] = rng_below(&r, total < 7 ? total : 7);
    *(int16_t*)(table + 2) = rng_below(&r, total < 8 ? 1 : total - 7);
}

static void effect_magic_mp(const uint32_t* args, uint32_t seed) {
    int16_t* mp = (void*)(uintptr_t)(0x8009D84CU + 1088 * args[0] + 0x14);
    (void)seed;
    *mp = *mp > (int32_t)args[1] ? *mp - args[1] : 0;
}

static void effect_magic_hp(const uint32_t* args, uint32_t seed) {
    int16_t* hp = (void*)(uintptr_t)(0x8009D84CU + 1088 * args[0] + 0x10);
    int32_t value = *hp + (int32_t)args[1];
    (void)seed;
    *hp = value > hp[1] ? hp[1] : value;
}

static const CallStub magic_menu_stubs[] = {
    {"SysMenuDrawString", 0x80026F44U, 4, 0, 0, NULL},
    {"SysMenuDrawWindow", 0x8001E040U, 1, 0, 0, NULL},
    {"SysMenuDrawMenuList", 0x800230C4U, 1, 0, 0, NULL},
    {"SysMenuDrawCursor", 0x8001EB2CU, 2, 0, 0, NULL},
    {"SysMenuDrawCharNameLvHpMpByPartyId", 0x80020B68U, 3, 0, 0, NULL},
    {"SysMenuDrawAvatar", 0x8001CF3CU, 10, 0, 0, NULL},
    {"SysMenuSetDrawMode", 0x80026A34U, 4, 0, 0, NULL},
    {"SysKernGetString", 0x80015248U, 3, 0, 0, NULL},
    {"SysGetSingleStringWidth", 0x80026B70U, 1, 0, 0xFF, NULL},
    {"SysMenuSetWindowRect", 0x8001DE0CU, 5, 0, 0, effect_magic_rect},
    {"SysMenuDrawDigitsWithoutLeadingZeroes", 0x80028E00U, 5, 0, 0, NULL},
    {"SysMenuDrawTexturedRect", 0x80028CA0U, 8, 0, 0, NULL},
    {"SysMenuDrawDigitsWithLeadingZeroes", 0x80029114U, 5, 0, 0, NULL},
    {"SysMenuDrawScrollbar", 0x80028484U, 1, 0, 0, NULL},
    {"SysMenuSetDrawenv", 0x80026A94U, 2, 0, 0, NULL},
    {"func_801D03F0", 0x801D03F0U, 0, 0, 0, NULL},
    {"SysMenuHandleButtons", 0x800264A8U, 1, 0, 0, effect_magic_buttons},
    {"SysMenuGetMenuListState", 0x80023050U, 0, 0, 1, NULL},
    {"func_801D0124", 0x801D0124U, 1, 0, 0, NULL},
    {"SysMenuSetMenuListAnimation", 0x8002305CU, 2, 0, 0, NULL},
    {"SysMenuLoadMenuFileById", 0x8002120CU, 1, 0, 0, NULL},
    {"func_801D0378", 0x801D0378U, 1, 0, 1, NULL},
    {"SysMenuRemoveMpByPartyId", 0x80025988U, 2, 0, 0, effect_magic_mp},
    {"SystemMenuAddHpByPartyId", 0x800258BCU, 2, 0, 0, effect_magic_hp},
    {"SysMenuRequestAddWindow", 0x8001F6C0U, 2, 0, 0, NULL},
};

static void capture_magic_rect(uint32_t* ptr, unsigned size, int native) {
    memcpy((void*)(uintptr_t)(MAGIC_CAPTURE + magic_capture_count[native]), (void*)(uintptr_t)*ptr, size);
    magic_capture_count[native] += size;
}

static void normalize_magic_menu(uint32_t callee, uint32_t* args, int native) {
    if (callee == 0x8001DE0CU) {
        if (!magic_window_ptr[native]) {
            magic_window_ptr[native] = args[0];
        }
        if (args[0] == magic_window_ptr[native]) {
            args[0] = MAGIC_CAPTURE;
        }
    } else if (callee == 0x8001E040U) {
        capture_magic_rect(&args[0], 8, native);
        if (args[0] == magic_window_ptr[native]) {
            args[0] = MAGIC_CAPTURE;
        }
    } else if (callee == 0x80026A34U || callee == 0x80026A94U) {
        unsigned index = callee == 0x80026A34U ? 3 : 1;
        if (!magic_rect_ptr[native]) {
            magic_rect_ptr[native] = args[index];
        }
        capture_magic_rect(&args[index], 8, native);
        if (args[index] == magic_rect_ptr[native]) {
            args[index] = MAGIC_CAPTURE + 8;
        }
        if (native && callee == 0x80026A94U && args[0] == 0x800706A4U + g_mgicmenu_layout[0]) {
            args[0] = 0x800706A4U + 0x5C;
        }
    } else if (callee == 0x80028484U) {
        capture_magic_rect(&args[0], 14, native);
    }
}

static void gen_magic_menu(Rng* r, Trial* t, const Case* c) {
    uint8_t* save = (void*)(uintptr_t)0x8009C6E4U;
    unsigned i, j;
    static const uint8_t spell_ids[] = {0, 1, 2, 7, 8, 0x33, 0xFF, 3, 0xFE};
    static const uint16_t pressed[] = {0, 0x20, 0x40, 4, 8, 0xA000, 0xA00C};
    static const uint16_t repeat[] = {0, 0x40, 4, 8};
    (void)c;
    gen_gte_random(r);
    memset(magic_capture_count, 0, sizeof(magic_capture_count));
    memset(magic_window_ptr, 0, sizeof(magic_window_ptr));
    memset(magic_rect_ptr, 0, sizeof(magic_rect_ptr));
    memset((void*)(uintptr_t)MAGIC_CAPTURE, 0, 4096);
    rng_fill(r, 0x8009C6E4U, 0x10F4);
    rng_fill(r, 0x8009D84CU, 1088 * 3);
    rng_fill(r, 0x801D2934U, 0x1C4);
    *(int32_t*)(uintptr_t)0x801D2930U = t->index % 5;
    *(int32_t*)(uintptr_t)0x801D2AE8U = rng_below(r, 3);
    *(int32_t*)(uintptr_t)0x801D2AECU = rng_below(r, 2);
    for (i = 0; i < 14; i++) {
        *(int32_t*)(uintptr_t)(0x800491D0U + 4 * i) = rng_below(r, 9);
    }
    for (i = 0; i < 9; i++) {
        save[0x55 + 132 * i] = rng_range(r, 1, 99);
    }
    for (i = 0; i < 6; i++) {
        int16_t* rect = (void*)(uintptr_t)(0x801D2A4CU + 8 * i);
        rect[0] = rng_range(r, -100, 364);
        rect[1] = rng_range(r, -100, 240);
        rect[2] = rng_range(r, 16, 364);
        rect[3] = rng_range(r, 16, 240);
    }
    for (i = 0; i < 5; i++) {
        uint8_t* table = (void*)(uintptr_t)(0x801D2A7CU + 18 * i);
        unsigned total = i == 2 ? 18 : i == 3 ? 8 : i == 4 ? 12 : 3;
        memset(table, 0, 18);
        *(int16_t*)(table + 2) = rng_below(r, total < 8 ? 1 : total - 7);
        *(int16_t*)(table + 8) = rng_below(r, 2);
        table[10] = rng_below(r, i == 2 ? 3 : i >= 3 ? 2 : 1);
        table[11] = rng_below(r, total < 7 ? total : 7);
        table[15] = rng_range(r, -4, 4);
    }
    for (i = 0; i < 3; i++) {
        uint8_t* active = (void*)(uintptr_t)(0x8009D84CU + 1088 * i);
        save[0x4F8 + i] = rng_below(r, 5) ? rng_below(r, 11) : 255;
        *(int16_t*)(active + 0x10) = rng_below(r, 4) ? rng_range(r, 1, 9999) : 0;
        *(int16_t*)(active + 0x12) = rng_range(r, 1, 9999);
        *(int16_t*)(active + 0x14) = rng_range(r, 0, 999);
        *(uint16_t*)(active + 0xC) = rng_range(r, 0, 255);
        for (j = 0; j < 96; j++) {
            uint8_t* magic = active + 0x108 + 8 * j;
            magic[0] = spell_ids[rng_below(r, 9)];
            magic[1] = rng_below(r, 100);
            magic[2] = rng_below(r, 4);
            magic[4] = rng_below(r, 4);
        }
    }
    // Repeated spell IDs make every healing dispatch common. Enumerate live/dead
    // party combinations, target modes and empty support labels on screen 1.
    if (t->index % 5 == 1) {
        unsigned spell = (t->index / 5) % 9;
        unsigned alive = (t->index / 45) % 8;
        *(uint32_t*)(uintptr_t)0x801D2AECU = (t->index / 360) % 2;
        for (i = 0; i < 3; i++) {
            uint8_t* active = (void*)(uintptr_t)(0x8009D84CU + 1088 * i);
            *(int16_t*)(active + 0x10) = (alive & (1U << i)) ? 300 : 0;
            *(int16_t*)(active + 0x12) = 1200;
            *(int16_t*)(active + 0x14) = t->index % 13 ? 999 : 0;
            for (j = 0; j < 56; j++) {
                active[0x108 + 8 * j] = spell_ids[spell];
            }
        }
    }
    if (t->index % 13 == 0) {
        for (i = 0; i < 3; i++) {
            uint8_t* active = (void*)(uintptr_t)(0x8009D84CU + 1088 * i);
            for (j = 0; j < 96; j++) {
                uint8_t* magic = active + 0x108 + 8 * j;
                magic[2] = magic[4] = magic[7] = 0;
            }
        }
    }
    // Party navigation requires at least one occupied slot.
    save[0x4F8 + *(uint32_t*)(uintptr_t)0x801D2AE8U] = rng_below(r, 11);
    *(uint16_t*)(uintptr_t)0x80062D7CU = pressed[rng_below(r, 7)];
    *(uint16_t*)(uintptr_t)0x80062D7EU = repeat[rng_below(r, 4)];
    *(uint32_t*)(uintptr_t)0x80062F58U = rng_below(r, 2);
    if (t->index % 5 == 1 && t->index % 7) {
        *(uint16_t*)(uintptr_t)0x80062D7CU = 0x20;
    }
    t->args[0] = rng_below(r, 1000);
    snprintf(t->desc, sizeof(t->desc), "screen=%u party=%u pressed=%04x repeat=%04x", t->index % 5,
             *(uint32_t*)(uintptr_t)0x801D2AE8U, *(uint16_t*)(uintptr_t)0x80062D7CU,
             *(uint16_t*)(uintptr_t)0x80062D7EU);
}

static uint32_t nat_magic_menu(const Trial* t) {
    func_801D0490(t->args[0]);
    return 0;
}
