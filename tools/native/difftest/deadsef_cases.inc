// ---- deadsef: displaced vertices, offsets and per-face fades ----

#define DEAD_VERTS (TEST_AREA + 0x24000)
#define DEAD_OFFSETS (TEST_AREA + 0x26000)
#define DEAD_FADES (TEST_AREA + 0x27000)
#define DEAD_WORK (TEST_AREA + 0x28000)
#define DEAD_PTRS (PKT_DESC + 0x100)

void* func_801B0060(void* desc, uint32_t* ot, int32_t shift, void* buffer,
                    void* vertices, void* offsets, void* fades);

static void gen_deadsef(Rng* r, Trial* t, const Case* c) {
    uint32_t at = MDL_DATA + 4, run, i, j, count, total = 0;
    static const uint32_t sizes[] = {16, 20, 20, 24};
    gen_gte_random(r);
    gen_camera(r);
    rng_fill(r, MDL_DATA, 0x1000);
    *(uint32_t*)(uintptr_t)MDL_DATA = 0;
    for (run = 0; run < 4; run++) {
        count = rng_below(r, 5);
        *(int16_t*)(uintptr_t)at = count;
        at += 4;
        for (i = 0; i < count; i++, at += sizes[run]) {
            for (j = 0; j < 4; j++) {
                int16_t* v = (int16_t*)(uintptr_t)(DEAD_VERTS + 32 * total + 8 * j);
                v[0] = rng_range(r, -800, 800);
                v[1] = rng_range(r, -800, 800);
                v[2] = rng_range(r, -800, 800);
                v[3] = edge16(r);
            }
            for (j = 0; j < 4; j++)
                ((int16_t*)(uintptr_t)DEAD_OFFSETS)[4 * total + j] = rng_range(r, -128, 128);
            ((int16_t*)(uintptr_t)DEAD_FADES)[total] = rng_below(r, 3) ? edge16(r) : 0;
            total++;
        }
    }
    rng_fill(r, DEAD_WORK, 24);
    *(uint32_t*)(uintptr_t)0x801B42D8U = DEAD_WORK;
    *(uint32_t*)(uintptr_t)DEAD_PTRS = DEAD_VERTS;
    *(uint32_t*)(uintptr_t)(DEAD_PTRS + 4) = DEAD_OFFSETS;
    *(uint32_t*)(uintptr_t)(DEAD_PTRS + 8) = DEAD_FADES;
    rng_fill(r, PKT_DESC, 16);
    *(uint32_t*)(uintptr_t)PKT_DESC = MDL_DATA;
    *(uint32_t*)(uintptr_t)(PKT_DESC + 4) = rng_below(r, 2) * 8 | (c->variant ? 0 : 0x80);
    gen_packet_tables(r);
    for (i = 0; i < PKT_OT_ENTRIES; i++)
        *(uint32_t*)(uintptr_t)(PKT_NAT_OT + 4 * i) = RAM_BASE | *(uint32_t*)(uintptr_t)(PKT_PS1_OT + 4 * i);
    t->args[0] = PKT_DESC;
    t->args[1] = PKT_PS1_OT;
    t->args[2] = rng_range(r, 1, 10);
    t->args[3] = PKT_PS1_PRIM;
    snprintf(t->desc, sizeof(t->desc), "polygons=%u flags=%X shift=%u", total,
        *(uint32_t*)(uintptr_t)(PKT_DESC + 4), t->args[2]);
}

static void setup_deadsef(Cpu* cpu, const Trial* t) {
    int i;
    for (i = 0; i < 4; i++) cpu->r[4 + i] = t->args[i];
    *(uint32_t*)(uintptr_t)(GUEST_SP + 16) = DEAD_PTRS;
    *(uint32_t*)(uintptr_t)(GUEST_SP + 20) = DEAD_PTRS + 4;
    *(uint32_t*)(uintptr_t)(GUEST_SP + 24) = DEAD_PTRS + 8;
}

static uint32_t nat_deadsef(const Trial* t) {
    return (uintptr_t)func_801B0060((void*)(uintptr_t)PKT_DESC, (uint32_t*)(uintptr_t)PKT_NAT_OT,
        t->args[2], (void*)(uintptr_t)PKT_NAT_PRIM, (void*)(uintptr_t)DEAD_PTRS,
        (void*)(uintptr_t)(DEAD_PTRS + 4), (void*)(uintptr_t)(DEAD_PTRS + 8));
}

static int check_deadsef(const Trial* t, uint32_t ro, uint32_t rn, uint8_t* orig, char* out, size_t len) {
    return check_packet_walk_stride(ro, rn, orig, out, len, 4);
}

