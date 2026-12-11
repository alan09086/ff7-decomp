// Phoenix and Tifa callers, with independently seeded callee outputs.
#define AKAO_COMMAND 0x800D55F4U
#define EVENT_QUEUE_PUSH 0x800D4FA8U
#define RELATIVE_MATRIX 0x800D41FCU
#define ROT_TRANS 0x8003BC6CU
#define ROT_YXZ 0x8003C21CU
#define PHOENIX_TRANSFORM (TEST_AREA + 0x1000)
#define PHOENIX_PARTICLES (TEST_AREA + 0x2000)
#define PHOENIX_EVENT (TEST_AREA + 0x3000)
void func_801B41C0(void);

static void effect_magic_relative(const uint32_t* args, uint32_t seed) {
    magic_fill_matrix(args[2], seed ^ magic_hash(args[0], 32) ^ magic_hash(args[1], 0x34));
}

static void effect_magic_rot_trans(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ magic_hash(args[0], 6)};
    unsigned i;
    for (i = 0; i < 3; i++) {
        ((int32_t*)(uintptr_t)args[1])[i] = (int32_t)rng_u32(&r);
    }
    *(uint32_t*)(uintptr_t)args[2] = rng_u32(&r);
}

static const CallStub phoenix_stubs[] = {
    {"CompMatrix", COMP_MATRIX, 3, 0, 0, effect_magic_comp},
    {"BattleEffectRegister", EFFECT_REGISTER, 1, 0, 31, NULL, 32},
    {"BattleAkaoCommand", AKAO_COMMAND, 5, 0, 0, NULL},
    {"rand", PS1_RAND, 0, 0, 0x7FFF, NULL},
    {"RotTrans", ROT_TRANS, 3, 0, 0, effect_magic_rot_trans},
    {"BattleEventQueuePush", EVENT_QUEUE_PUSH, 1, 0, 0x3C, NULL, PHOENIX_EVENT},
    {"ApplyMatrixSV", APPLY_SV, 3, 0, 0, effect_magic_sv},
    {"BattleComputeRelativeMatrix", RELATIVE_MATRIX, 3, 0, 0, effect_magic_relative},
    {"func_800D5774", 0x800D5774U, 1, 0, 0, NULL},
    {"func_801B3384", 0x801B3384U, 2, 0, 0, NULL},
    {"func_801B35F8", 0x801B35F8U, 0, 0, 0, NULL},
    {"ReadGeomScreen", GEOM_SCREEN, 0, 0, 0xFFFF, NULL, -32768},
    {"RotMatrixYXZ", ROT_YXZ, 2, 0, 0, effect_magic_rot},
    {"SetRotMatrix", SET_ROT_MATRIX, 1, 0, 0, effect_magic_set_rot},
    {"SetTransMatrix", SET_TRANS_MATRIX, 1, 0, 0, effect_magic_set_trans},
};

static void gen_phoenix(Rng* r, Trial* t, const Case* c) {
    static const int16_t frames[] = {-32768, -1, 0, 1, 9, 10, 11, 54, 55, 56, 73, 74, 75, 76,
        94, 95, 96, 109, 110, 119, 120, 121, 129, 130, 131, 149, 150, 151, 169, 170, 171,
        212, 213, 214, 215, 216, 32767};
    uint32_t cursor = rng_below(r, 32);
    int16_t frame = t->index < (int)(2 * sizeof(frames) / sizeof(frames[0])) ? frames[t->index / 2] :
        (rng_below(r, 4) ? rng_range(r, -10, 230) : edge16(r));
    (void)c;
    gen_gte_random(r);
    rng_fill(r, EFFECT_SLOTS, 64 * 32);
    rng_fill(r, 0x800FA63C, 0x38);
    rng_fill(r, 0x80153F34, 0x34);
    rng_fill(r, 0x801EC528, 32 + 8);
    rng_fill(r, 0x801EC85C, 32);
    rng_fill(r, 0x801EC954, 32);
    rng_fill(r, 0x801031E8, 8);
    rng_fill(r, 0x80158D00, 8);
    rng_fill(r, PHOENIX_TRANSFORM, 0x3C);
    rng_fill(r, PHOENIX_PARTICLES, 100 * 20);
    rng_fill(r, PHOENIX_EVENT, 0x80);
    *(uint32_t*)(uintptr_t)0x801EC87C = PHOENIX_TRANSFORM;
    *(uint32_t*)(uintptr_t)0x801EC558 = PHOENIX_PARTICLES;
    *(int32_t*)(uintptr_t)0x801EC974 = rng_u32(r);
    *(uint8_t*)(uintptr_t)0x800F8380 = rng_u32(r);
    *(int16_t*)(uintptr_t)EFFECT_CURSOR = cursor;
    *(int16_t*)(uintptr_t)(EFFECT_SLOTS + cursor * 32 + 2) = frame;
    *(uint8_t*)(uintptr_t)PAUSE_FLAG = t->index < (int)(2 * sizeof(frames) / sizeof(frames[0])) ?
        t->index % 2 : rng_below(r, 4) == 0;
    snprintf(t->desc, sizeof(t->desc), "frame=%d pause=%u cursor=%u", frame, *(uint8_t*)(uintptr_t)PAUSE_FLAG, cursor);
}

static uint32_t nat_phoenix(const Trial* t) {
    (void)t;
    func_801B41C0();
    return 0;
}

#define BATTLE_MODELS 0x801518E4U
#define PART_POSITION 0x800D3994U
void func_801B7574(void);

static void effect_tifa_position(const uint32_t* args, uint32_t seed) {
    Rng r = {seed ^ args[0] ^ (args[1] << 8)};
    int16_t* out = (int16_t*)(uintptr_t)args[2];
    unsigned i;
    for (i = 0; i < 3; i++) {
        out[i] = edge16(&r);
    }
}

static const CallStub tifa_stubs[] = {
    {"rand", PS1_RAND, 0, 0, 0x7FFF, NULL},
    {"BattleEffectRegister", EFFECT_REGISTER, 1, 0, 31, NULL, 32},
    {"rcos", 0x80039B40U, 1, 0, 0x1FFF, NULL, -4096},
    {"rsin", RSIN, 1, 0, 0x1FFF, NULL, -4096},
    {"BattleGetPartPosition", PART_POSITION, 3, 0, 0, effect_tifa_position},
    {"BattleAkaoCommand", AKAO_COMMAND, 3, 0, 0, NULL},
    {"BattlePositionToStereoPan", 0x800D56A8U, 1, 0, 0x7F, NULL},
    {"BattleSpawnPartFlickerEffect", 0x800D3E8CU, 1, 0, 0, NULL},
    {"func_800D5774", 0x800D5774U, 1, 0, 0, NULL},
    {"func_801B2378", 0x801B2378U, 1, 0, 0, NULL},
};

static void gen_tifa(Rng* r, Trial* t, const Case* c) {
    static const int16_t frames[] = {-32768, -1, 0, 1, 9, 10, 11, 12, 13, 14, 15, 16, 17, 22, 23, 24, 32767};
    static const int16_t radii[] = {-32768, -50, 0, 205, 206, 255, 256, 257, 1265, 1266, 1267, 1549, 1550, 1551, 1600, 32767};
    uint32_t cursor = rng_below(r, 32), actor = rng_below(r, 10), target = rng_below(r, 10), i;
    int16_t frame = t->index < 2 * (int)(sizeof(frames) / sizeof(frames[0])) ? frames[t->index / 2] :
        (rng_below(r, 4) ? rng_range(r, -5, 30) : edge16(r));
    int16_t radius = radii[t->index % (sizeof(radii) / sizeof(radii[0]))];
    int32_t trigger = rng_range(r, -5, 15);
    (void)c;
    gen_gte_random(r);
    rng_fill(r, EFFECT_SLOTS, 64 * 32);
    rng_fill(r, BATTLE_MODELS, 10 * 0xB9C);
    rng_fill(r, 0x801F3D60, 16);
    *(int16_t*)(uintptr_t)EFFECT_CURSOR = cursor;
    *(int16_t*)(uintptr_t)(EFFECT_SLOTS + cursor * 32 + 2) = frame;
    *(int16_t*)(uintptr_t)(EFFECT_SLOTS + cursor * 32 + 0x14) = target;
    *(int16_t*)(uintptr_t)(EFFECT_SLOTS + cursor * 32 + 0xC) = edge16(r);
    *(int32_t*)(uintptr_t)0x801F3D5C = actor;
    *(int16_t*)(uintptr_t)(BATTLE_MODELS + actor * 0xB9C + 0x12) = radius;
    *(uint8_t*)(uintptr_t)PAUSE_FLAG = t->index < 2 * (int)(sizeof(frames) / sizeof(frames[0])) ?
        t->index % 2 : rng_below(r, 4) == 0;
    for (i = 0; i < 6; i++) {
        // Include repeated spark triggers, endpoints and frames outside the interval.
        *(int32_t*)(uintptr_t)(0x801F3BC4 + i * 4) = trigger;
        *(int32_t*)(uintptr_t)(0x801F3BDC + i * 4) = rng_u32(r);
        trigger += rng_below(r, 4);
    }
    snprintf(t->desc, sizeof(t->desc), "frame=%d pause=%u cursor=%u actor=%u target=%u radius=%d", frame,
        *(uint8_t*)(uintptr_t)PAUSE_FLAG, cursor, actor, target, radius);
}

static uint32_t nat_tifa(const Trial* t) {
    (void)t;
    func_801B7574();
    return 0;
}
