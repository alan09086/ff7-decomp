// Reward-menu calls and all RAM changes.
void func_80021F58(void);
#define MENU_CAPTURE (TEST_AREA + 0x60000)
static unsigned menu_capture_count[2];
static uint32_t menu_rect_ptr[2], menu_tw_ptr[2];

static void effect_menu_rect(const uint32_t* args, uint32_t seed) {
    int16_t* rect = (int16_t*)(uintptr_t)args[0];
    unsigned i;
    (void)seed;
    for (i = 0; i < 4; i++) rect[i] = args[i + 1];
}

static const CallStub reward_menu_stubs[] = {
    {"func_80015668", 0x80015668U, 1, 0, 1, NULL},
    {"func_8001FAAC", 0x8001FAACU, 1, 0, 0, NULL},
    {"func_80021D5C", 0x80021D5CU, 2, 0, 0, NULL},
    {"SysMenuDrawTexturedRect", 0x80028CA0U, 8, 0, 0, NULL},
    {"SysMenuDrawDigitsWithoutLeadingZeroes", 0x80028E00U, 5, 0, 0, NULL},
    {"GetTPage", 0x8004656CU, 4, 0, 0, NULL},
    {"SysMenuSetDrawMode", 0x80026A34U, 4, 0, 0, NULL},
    {"SysKernGetString", 0x80015248U, 3, 0, 0, NULL},
    {"SysMenuDrawString", 0x80026F44U, 4, 0, 0, NULL},
    {"SysMenuSetWindowRect", 0x8001DE0CU, 5, 0, 0, effect_menu_rect},
    {"SysMenuDrawWindow", 0x8001E040U, 1, 0, 0, NULL},
    {"SysMenuSound", 0x8001FA28U, 1, 0, 0, NULL},
    {"func_80021BAC", 0x80021BACU, 2, 0, 0, NULL},
    {"func_80021C4C", 0x80021C4CU, 3, 0, 0, NULL},
    {"func_80021E70", 0x80021E70U, 4, 0, 0, NULL},
    {"SysMenuDrawProgressBar", 0x800285ACU, 7, 0, 0, NULL},
    {"SysMenuDrawAvatar", 0x8001CF3CU, 10, 0, 0, NULL},
    {"func_8001FA68", 0x8001FA68U, 1, 0, 0, NULL},
};

static void normalize_reward_menu(uint32_t callee, uint32_t* args, int native) {
    // Snapshot all eight payload bytes before canonicalizing local stack pointers.
    unsigned slot;
    if (callee == 0x8001DE0CU) {
        if (!menu_rect_ptr[native]) menu_rect_ptr[native] = args[0];
        if (args[0] == menu_rect_ptr[native]) args[0] = MENU_CAPTURE;
    } else if (callee == 0x8001E040U || callee == 0x80026A34U) {
        slot = callee == 0x8001E040U ? 0 : 3;
        if (slot == 3 && !menu_tw_ptr[native]) menu_tw_ptr[native] = args[slot];
        if (args[slot] == (slot == 0 ? menu_rect_ptr[native] : menu_tw_ptr[native])) {
            memcpy((void*)(uintptr_t)(MENU_CAPTURE + menu_capture_count[native]++ * 8),
                   (void*)(uintptr_t)args[slot], 8);
            args[slot] = MENU_CAPTURE + (slot == 3 ? 8 : 0);
        }
    }
}

static void gen_reward_menu(Rng* r, Trial* t, const Case* c) {
    uint8_t* save = (void*)(uintptr_t)0x8009C6E4U;
    unsigned i;
    static const int16_t transitions[] = {-1, 0, 1, 19, 20, 21, 99, 100, 101};
    (void)c;
    gen_gte_random(r);
    memset(menu_capture_count, 0, sizeof(menu_capture_count));
    memset(menu_rect_ptr, 0, sizeof(menu_rect_ptr));
    memset(menu_tw_ptr, 0, sizeof(menu_tw_ptr));
    memset((void*)(uintptr_t)MENU_CAPTURE, 0, 512);
    rng_fill(r, 0x8009C6E4U, 0x10F4);
    rng_fill(r, 0x8009D7D8U, 0xD00);
    rng_fill(r, 0x80069800U, 48);
    *(uint8_t*)(uintptr_t)0x80062DDAU = rng_below(r, 2);
    *(int16_t*)(uintptr_t)0x80062EA8U = transitions[rng_below(r, 9)];
    *(int16_t*)(uintptr_t)0x80062FF4U = rng_range(r, -6, 6);
    *(int16_t*)(uintptr_t)0x80062DD8U = rng_below(r, 2);
    *(uint8_t*)(uintptr_t)0x80062EBCU = rng_below(r, 49);
    *(uint8_t*)(uintptr_t)0x80062EC4U = rng_below(r, 49);
    *(uint8_t*)(uintptr_t)0x80062EC8U = rng_below(r, 3) ? 0 : rng_range(r, 1, 150);
    *(uint8_t*)(uintptr_t)0x80062FECU = rng_u32(r);
    *(uint16_t*)(uintptr_t)0x80062D7CU = rng_below(r, 2) ? 0 : rng_u32(r);
    // The original reads the mapping even for an empty party slot.
    for (i = 0; i < 256; i++) *(uint32_t*)(uintptr_t)(0x800491D0U + 4*i) = rng_below(r, 9);
    for (i = 0; i < 3; i++) {
        uint8_t* reward = (void*)(uintptr_t)(0x80069830U + 6*i);
        uint8_t* level = (void*)(uintptr_t)(0x8009D7E4U + 12*i);
        uint8_t* active = (void*)(uintptr_t)(0x8009D84CU + 1088*i);
        save[0x4F8+i] = rng_below(r, 5) ? rng_below(r, 9) : 255;
        level[9] = rng_below(r, 5) ? rng_range(r, 1, 99) : 0;
        *(uint16_t*)(level + 10) = rng_u32(r) & 0x3FF;
        reward[0] = rng_below(r, 2) ? level[9] : rng_range(r, 1, 99);
        reward[1] = rng_below(r, 17); reward[4] = rng_below(r, 11);
        reward[2] = reward[1] && rng_below(r, 3) == 0 ? rng_range(r, 1, 80) : 0;
        reward[3] = rng_below(r, 3) ? 0 : rng_range(r, 1, 80);
        reward[5] = reward[4] && rng_below(r, 3) == 0 ? rng_range(r, 1, 80) : 0;
        *(uint16_t*)(uintptr_t)(0x80062F34U + 2*i) = rng_u32(r);
        *(int16_t*)(active + 0x10) = rng_below(r, 4) ? rng_range(r, 1, 9999) : 0;
        *(int16_t*)(active + 0x12) = edge16(r);
    }
    snprintf(t->desc, sizeof(t->desc), "enabled=%u transition=%d party=%u,%u,%u", *(uint8_t*)(uintptr_t)0x80062DDAU,
             *(int16_t*)(uintptr_t)0x80062EA8U, save[0x4F8], save[0x4F9], save[0x4FA]);
}

static uint32_t nat_reward_menu(const Trial* t) {
    (void)t;
    func_80021F58();
    return 0;
}
