// The functions under test: where the original is, how to fill its inputs,
// how to call its C body, and what to compare.
//
// Add a function: one Case row, a generator, and the native call. The body
// itself comes from src/ through run.sh (whole file or extracted guarded
// body), never from a copy here.
#include "difftest.h"
#include <stdio.h>
// Not <psyz/gte.h>: its include path brings PSY-Z's libc headers.
unsigned int Psyz_GteDataRead(unsigned reg);
void Psyz_GteDataWrite(unsigned reg, unsigned int value);
#include <string.h>

typedef struct {
    int32_t vx, vy, vz, pad;
} DtVector; // VECTOR

// The C bodies, from src/ (see run.sh).
void BattleModelFlipR11R21R31(void);
void BattleModelFlipR12R22R32(void);
void BattleModelFlipR13R23R33(void);
int32_t func_800D32B4(int32_t xy0, int32_t xy1, int32_t xy2);
int32_t func_800D3354(int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3);
int32_t func_800D8304(int32_t xy0, int32_t xy1, int32_t xy2);
int32_t func_800D83A4(int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3);
void func_8001C3CC(void* dst, const void* src, uint32_t size);
int32_t func_800A3534(int32_t y, int32_t x);
int32_t func_800A35F4(DtVector* vec);
int32_t func_800A9914(int32_t y, int32_t x);
int32_t func_800A99D4(DtVector* vec);
void func_800A9FD0(void* obj);
void func_800D1530(void);
void func_800BCA78(void* vertices, int32_t nearDepth);
void func_800BCB2C(void);
int32_t func_800BCECC(void* tri, void* point, int32_t* height);
void* BattleEffectSpriteAdd(void* desc, uint32_t** ot, int otLen, void* prim);
void* func_800D4D90(void* desc, uint32_t** ot, int otLen, void* prim);
void func_800BCBE8(void* tris, void* end, void* norms, uint32_t* prims);
void* func_800D7D3C(void* model, uint32_t** ot, int otLen, void* prim);
void* func_800D29D4(void* desc, uint32_t** ot, int otLen, void* prim);
void FieldModelAnimCalcMtrxs(void* model, void* matrix, uint8_t animationId, int32_t frame);
void func_800AF11C(void* model, void* matrix, int32_t animationId, int32_t frame);
void func_800B1E98(void* model, void* matrix, int32_t animationId, int32_t frame);
void WmCalculateBoneMatrixes(void* model, void* matrix, int32_t animationId, int32_t frame);

const Overlay g_overlays[] = {
    {"main", "main.exe", 0x80010000U, 0x800},   {"battle", "battle.exe", 0x800A0000U, 0},
    {"submar", "submar.exe", 0x800A0000U, 0},   {"world", "world.exe", 0x800A0000U, 0},
    {"field", "field.exe", 0x800A0000U, 0},     {"chocobo", "chocobo.exe", 0x800A0000U, 0},
    {"highway", "highway.exe", 0x800A0000U, 0},
    {"mgicmenu", "mgicmenu.exe", 0x801D0000U, 0},
    {"nanntoka", "nanntoka.exe", 0x801B0000U, 0},
    {"lgirl", "lgirl.exe", 0x801B0000U, 0},
    {"tifa", "tifa.exe", 0x801B0000U, 0},
    {"phoenix", "phoenix.exe", 0x801B0000U, 0},
    {"satan", "satan.exe", 0x801B0000U, 0},
    {"condor", "condor.exe", 0x800A0000U, 0}, {"hmoon", "hmoon.exe", 0x801B0000U, 0},
    {"deadsef", "deadsef.exe", 0x801B0000U, 0},
};
const int g_noverlays = sizeof(g_overlays) / sizeof(g_overlays[0]);

// ---- GTE ----

int16_t edge16(Rng* r) {
    switch (rng_below(r, 10)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return -1;
    case 3:
        return 0x7FFF;
    case 4:
        return (int16_t)0x8000;
    case 5:
    case 6:
    case 7:
        return (int16_t)rng_range(r, -4096, 4096); // 4.12 fixed point
    default:
        return (int16_t)rng_u32(r);
    }
}

void gen_gte_random(Rng* r) {
    uint32_t regs[64];
    int i;
    for (i = 0; i < 64; i++) {
        regs[i] = rng_u32(r);
    }
    // Rotation matrix (control 0-4): 16-bit halves from the edge mix.
    for (i = 0; i < 5; i++) {
        regs[32 + i] = (uint16_t)edge16(r) | ((uint32_t)(uint16_t)edge16(r) << 16);
    }
    gte_load(regs);
}

static void gen_flip(Rng* r, Trial* t, const Case* c) {
    (void)c;
    gen_gte_random(r);
    snprintf(t->desc, sizeof(t->desc), "R11R12=%08X R13R21=%08X R22R23=%08X R31R32=%08X R33=%08X", gte_ctrl_read(0),
             gte_ctrl_read(1), gte_ctrl_read(2), gte_ctrl_read(3), gte_ctrl_read(4));
}

static uint32_t nat_flip11(const Trial* t) {
    (void)t;
    BattleModelFlipR11R21R31();
    return 0;
}
static uint32_t nat_flip12(const Trial* t) {
    (void)t;
    BattleModelFlipR12R22R32();
    return 0;
}
static uint32_t nat_flip13(const Trial* t) {
    (void)t;
    BattleModelFlipR13R23R33();
    return 0;
}

// ---- clip tests: points in $t0-$t3, 1 when the exit is `jr $at` ----

static int16_t clip_coord(Rng* r, int is_y, int side) {
    static const int16_t edges[] = {-32768, -1000, -2, -1, 0, 1, 2, 165, 166, 167, 319, 320, 321, 1000, 32767};
    uint32_t k = rng_below(r, 8);
    int lim = is_y ? 166 : 320;
    if (side >= 0 && k < 5) {
        // beyond the side this trial pushes the points to
        if ((side & 1) == 0) {
            return (int16_t)rng_range(r, side == 0 ? -40 : -32768, -1);
        }
        return (int16_t)rng_range(r, lim, side == 1 ? lim + 40 : 32767);
    }
    if (k < 7) {
        return edges[rng_below(r, sizeof(edges) / sizeof(edges[0]))];
    }
    return (int16_t)rng_range(r, -100, lim + 100);
}

static void gen_clip(Rng* r, Trial* t, const Case* c) {
    int n = c->variant;                  // 3 or 4 points
    int side = (int)rng_below(r, 6) - 2; // -2, -1: no side; 0..3: x<0, x>=320 (or y)
    int axis = (int)rng_below(r, 2);     // which coordinate gets the side
    int i;
    char* p = t->desc;
    gen_gte_random(r);
    for (i = 0; i < 4; i++) {
        int16_t x = clip_coord(r, 0, (axis == 0 && side >= 0) ? side : -1);
        int16_t y = clip_coord(r, 1, (axis == 1 && side >= 0) ? side : -1);
        t->args[i] = (uint16_t)x | ((uint32_t)(uint16_t)y << 16);
    }
    p += sprintf(p, "points");
    for (i = 0; i < n; i++) {
        p += sprintf(p, " %08X", t->args[i]);
    }
}

static void setup_t0(Cpu* cpu, const Trial* t) {
    int i;
    for (i = 0; i < 4; i++) {
        cpu->r[8 + i] = t->args[i];
    }
}

static uint32_t res_exit_at(const Cpu* cpu) { return cpu->stop_arg == 1; }

static uint32_t nat_800D32B4(const Trial* t) {
    return (uint32_t)func_800D32B4((int32_t)t->args[0], (int32_t)t->args[1], (int32_t)t->args[2]);
}
static uint32_t nat_800D8304(const Trial* t) {
    return (uint32_t)func_800D8304((int32_t)t->args[0], (int32_t)t->args[1], (int32_t)t->args[2]);
}
static uint32_t nat_800D3354(const Trial* t) {
    return (uint32_t)func_800D3354((int32_t)t->args[0], (int32_t)t->args[1], (int32_t)t->args[2], (int32_t)t->args[3]);
}
static uint32_t nat_800D83A4(const Trial* t) {
    return (uint32_t)func_800D83A4((int32_t)t->args[0], (int32_t)t->args[1], (int32_t)t->args[2], (int32_t)t->args[3]);
}

// ---- main func_8001C3CC: copy loop (dst, src, size) ----

static void gen_copy(Rng* r, Trial* t, const Case* c) {
    uint32_t src, dst, size;
    uint32_t k = rng_below(r, 10);
    gen_gte_random(r);
    size = k < 5 ? rng_below(r, 65) : k < 9 ? rng_below(r, 1025) : rng_below(r, 8193);
    switch (c->variant) {
    case 0: // aligned, apart
        src = TEST_AREA + 4 * rng_below(r, 0x4000);
        dst = TEST_AREA + 0x30000 + 4 * rng_below(r, 0x4000);
        break;
    case 1: // aligned, overlapping by less than one 16-byte block
        src = TEST_AREA + 0x100 + 4 * rng_below(r, 0x4000);
        dst = src + 4 * (uint32_t)rng_range(r, -4, 4);
        size = rng_below(r, 257);
        break;
    default: // any alignment, apart
        src = TEST_AREA + rng_below(r, 0x10000);
        dst = TEST_AREA + 0x30000 + rng_below(r, 0x10000);
        size = rng_below(r, 65);
        break;
    }
    rng_fill(r, src - 64, size + 128);
    rng_fill(r, dst - 64, size + 128);
    t->args[0] = dst;
    t->args[1] = src;
    t->args[2] = size;
    snprintf(t->desc, sizeof(t->desc), "dst=%08X src=%08X size=%u", dst, src, size);
}

static uint32_t nat_copy(const Trial* t) {
    func_8001C3CC((void*)(uintptr_t)t->args[0], (const void*)(uintptr_t)t->args[1], t->args[2]);
    return 0;
}

// ---- submar func_800A3534: ratan2(y, x) ----

static const int32_t atan_edges[] = {
    0, 1, -1, 2, -2, 0x1FFFFF, 0x200000, -0x1FFFFF, -0x200000, 0x7FFFFFFF, (int32_t)0x80000000, 0x400000, 1024, -1024};
#define N_ATAN_EDGES (int)(sizeof(atan_edges) / sizeof(atan_edges[0]))

static int32_t atan_arg(Rng* r) {
    switch (rng_below(r, 10)) {
    case 0:
    case 1:
    case 2:
        return (int32_t)rng_u32(r);
    case 3:
    case 4:
    case 5:
        return rng_range(r, -0x10000, 0x10000);
    case 6:
    case 7: {
        int32_t v = rng_range(r, 0x1F0000, 0x210000);
        return rng_below(r, 2) ? v : -v;
    }
    case 8:
        return atan_edges[rng_below(r, N_ATAN_EDGES)];
    default:
        return rng_range(r, -10, 10);
    }
}

static void gen_atan(Rng* r, Trial* t, const Case* c) {
    (void)c;
    gen_gte_random(r);
    if (t->index < N_ATAN_EDGES * N_ATAN_EDGES) {
        // the first trials: every pair of edge values
        t->args[0] = (uint32_t)atan_edges[t->index / N_ATAN_EDGES];
        t->args[1] = (uint32_t)atan_edges[t->index % N_ATAN_EDGES];
    } else {
        t->args[0] = (uint32_t)atan_arg(r);
        t->args[1] = (uint32_t)atan_arg(r);
    }
    snprintf(t->desc, sizeof(t->desc), "y=%d x=%d", (int32_t)t->args[0], (int32_t)t->args[1]);
}

static uint32_t nat_atan(const Trial* t) { return (uint32_t)func_800A3534((int32_t)t->args[0], (int32_t)t->args[1]); }

// ---- submar func_800A35F4: VectorNormal(VECTOR*) ----

static int32_t vn_comp(Rng* r) {
    switch (rng_below(r, 8)) {
    case 0:
        return (int32_t)rng_u32(r); // the GTE takes the low 16 bits
    case 1:
        return rng_range(r, -16, 16);
    case 2:
        return edge16(r);
    case 3:
        return rng_range(r, -4096, 4096);
    default:
        return (int16_t)rng_u32(r);
    }
}

static void gen_vn(Rng* r, Trial* t, const Case* c) {
    uint32_t addr = TEST_AREA + 16 * rng_below(r, 0x1000);
    DtVector* v = (DtVector*)(uintptr_t)addr;
    (void)c;
    gen_gte_random(r);
    rng_fill(r, addr, 16);
    v->vx = vn_comp(r);
    v->vy = vn_comp(r);
    v->vz = vn_comp(r);
    if (t->index < 4) {
        // the first trials: the zero vector (LZCR 32), the largest square sum, unit axes
        static const int32_t edges[4][3] = {{0, 0, 0}, {-32768, -32768, -32768}, {32767, 32767, 32767}, {1, 0, 0}};
        v->vx = edges[t->index][0];
        v->vy = edges[t->index][1];
        v->vz = edges[t->index][2];
    }
    t->args[0] = addr;
    snprintf(t->desc, sizeof(t->desc), "vec=%08X {%d, %d, %d}", addr, v->vx, v->vy, v->vz);
}

static uint32_t nat_vn(const Trial* t) { return (uint32_t)func_800A35F4((DtVector*)(uintptr_t)t->args[0]); }

static uint32_t nat_atan_copy(const Trial* t) {
    return (uint32_t)func_800A9914((int32_t)t->args[0], (int32_t)t->args[1]);
}
static uint32_t nat_vn_copy(const Trial* t) { return (uint32_t)func_800A99D4((DtVector*)(uintptr_t)t->args[0]); }

// ---- submar func_800A9FD0: the object's direction from D_800AE8D0 ----

#define SUBMAR_STATE 0x800AE8D0U // D_800AE8D0: unk0 VECTOR, unk1C and unk2C SVECTOR

static void gen_9fd0(Rng* r, Trial* t, const Case* c) {
    uint32_t obj = TEST_AREA + 8 * rng_below(r, 0x1000);
    int32_t* pos = (int32_t*)(uintptr_t)obj;
    int32_t* origin = (int32_t*)(uintptr_t)SUBMAR_STATE;
    int16_t* dir1 = (int16_t*)(uintptr_t)(SUBMAR_STATE + 0x1C);
    int16_t* dir2 = (int16_t*)(uintptr_t)(SUBMAR_STATE + 0x2C);
    int i;
    (void)c;
    gen_gte_random(r);
    rng_fill(r, obj, 0xC8);
    rng_fill(r, SUBMAR_STATE, 0x40);
    for (i = 0; i < 3; i++) {
        if (t->index == 0) {
            pos[i] = origin[i]; // the first trial: the zero distance
        } else if (rng_below(r, 10) < 7) {
            // a distance in 20.12 that fits 16 bits after >> 12
            pos[i] = origin[i] + ((int32_t)edge16(r) << 12) + (int32_t)rng_below(r, 0x1000);
        }
        dir1[i] = edge16(r);
        dir2[i] = edge16(r);
    }
    t->args[0] = obj;
    snprintf(t->desc, sizeof(t->desc),
             "obj=%08X pos={%d, %d, %d} origin={%d, %d, %d} unk1C={%d, %d, %d} unk2C={%d, %d, %d}", obj, pos[0], pos[1],
             pos[2], origin[0], origin[1], origin[2], dir1[0], dir1[1], dir1[2], dir2[0], dir2[1], dir2[2]);
}

static uint32_t nat_9fd0(const Trial* t) {
    func_800A9FD0((void*)(uintptr_t)t->args[0]);
    return 0;
}

// ---- battle2 func_800D1530: 1024 nops ----

static void gen_gte_only(Rng* r, Trial* t, const Case* c) {
    (void)c;
    gen_gte_random(r);
    snprintf(t->desc, sizeof(t->desc), "GTE state only");
}

static uint32_t nat_nops(const Trial* t) {
    (void)t;
    func_800D1530();
    return 0;
}

// ---- world: the GTE loops over the block vertices ----

static int16_t world_coord(Rng* r) { return rng_below(r, 4) ? (int16_t)rng_range(r, -2048, 2048) : edge16(r); }

static void fill_svectors(Rng* r, uint32_t addr, int n) {
    int16_t* v = (int16_t*)(uintptr_t)addr;
    int i;
    for (i = 0; i < 4 * n; i++) {
        v[i] = (i & 3) == 3 ? (int16_t)rng_u32(r) : world_coord(r);
    }
}

static void gen_bca78(Rng* r, Trial* t, const Case* c) {
    uint32_t verts = TEST_AREA + 8 * rng_below(r, 0x1000);
    int32_t near;
    gen_gte_random(r);
    rng_fill(r, SPAD_BASE, SPAD_SIZE);
    fill_svectors(r, verts, 122);
    if (c->variant == 0) {
        uint32_t k = rng_below(r, 10);
        near = k == 0 ? 0 : k == 1 ? 0x7FFFFFFF : (int32_t)rng_below(r, k < 6 ? 0x400 : 0x10000);
    } else {
        near = -1 - (int32_t)rng_below(r, 0x10000);
    }
    t->args[0] = verts;
    t->args[1] = (uint32_t)near;
    snprintf(t->desc, sizeof(t->desc), "vertices=%08X nearDepth=%d R11R12=%08X TRZ=%08X H=%08X", verts, near,
             gte_ctrl_read(0), gte_ctrl_read(7), gte_ctrl_read(26));
}

static uint32_t nat_bca78(const Trial* t) {
    func_800BCA78((void*)(uintptr_t)t->args[0], (int32_t)t->args[1]);
    return 0;
}

static void gen_bcb2c(Rng* r, Trial* t, const Case* c) {
    (void)c;
    gen_gte_random(r);
    fill_svectors(r, SPAD_BASE, 128);
    snprintf(t->desc, sizeof(t->desc), "scratchpad vertices, R11R12=%08X TRZ=%08X H=%08X", gte_ctrl_read(0),
             gte_ctrl_read(7), gte_ctrl_read(26));
}

static uint32_t nat_bcb2c(const Trial* t) {
    (void)t;
    func_800BCB2C();
    return 0;
}

// func_800BCECC(tri, point, height): the height of the point on a triangle of
// scratchpad vertices, 0 when the point is outside.
static void gen_bcecc(Rng* r, Trial* t, const Case* c) {
    uint32_t tri = TEST_AREA + 4 * rng_below(r, 0x1000);
    uint32_t point = TEST_AREA + 0x10000 + 8 * rng_below(r, 0x1000);
    uint32_t height = TEST_AREA + 0x20000 + 4 * rng_below(r, 0x1000);
    uint8_t* tb = (uint8_t*)(uintptr_t)tri;
    int16_t* p = (int16_t*)(uintptr_t)point;
    int16_t* sp = (int16_t*)(uintptr_t)SPAD_BASE;
    (void)c;
    gen_gte_random(r);
    fill_svectors(r, SPAD_BASE, 128);
    rng_fill(r, tri, 12);
    rng_fill(r, point, 8);
    rng_fill(r, height, 4);
    if (rng_below(r, 10) == 0) {
        // a flat triangle: the normal's y is 0 and the height is the mean
        tb[1] = tb[0];
        tb[2] = tb[0] ^ (uint8_t)rng_below(r, 2);
    }
    if (rng_below(r, 2)) {
        // a point inside the triangle (for one of the two windings)
        int16_t* a = sp + 4 * (tb[0] & 0x7F);
        int16_t* b = sp + 4 * (tb[1] & 0x7F);
        int16_t* cc = sp + 4 * (tb[2] & 0x7F);
        int32_t wa = (int32_t)rng_below(r, 100) + 1, wb = (int32_t)rng_below(r, 100) + 1;
        int32_t wc = (int32_t)rng_below(r, 100) + 1, sum = wa + wb + wc;
        p[0] = (int16_t)((a[0] * wa + b[0] * wb + cc[0] * wc) / sum);
        p[2] = (int16_t)((a[2] * wa + b[2] * wb + cc[2] * wc) / sum);
    }
    t->args[0] = tri;
    t->args[1] = point;
    t->args[2] = height;
    snprintf(t->desc, sizeof(t->desc), "tri=%08X {%u, %u, %u} point={%d, %d, %d}", tri, tb[0] & 0x7F, tb[1] & 0x7F,
             tb[2] & 0x7F, p[0], p[1], p[2]);
}

static uint32_t nat_bcecc(const Trial* t) {
    return (uint32_t)func_800BCECC(
        (void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1], (int32_t*)(uintptr_t)t->args[2]);
}

// ---- GPU packets: the two layouts ----
//
// On the PS1 a primitive starts with one tag word (24-bit link, 8-bit length)
// and an ordering-table entry is one word with a 24-bit link. In PSY-Z a
// primitive starts with two words (`addr` and `len`, P_TAG), and a table entry
// is a full pointer: 4 bytes apart where the body indexes the table as
// `u_long*`, 8 where it indexes `OT_TYPE` (`tag` and `len`). The harness gives
// each side its own table and packet buffer, with the same content in its own
// layout, and compares them link by link and payload by payload.

#define PKT_DESC (TEST_AREA + 0x0000)
#define PKT_PS1_OT (TEST_AREA + 0x1000) // up to 4096 entries
#define PKT_NAT_OT (TEST_AREA + 0x5000) // up to 4096 entries of 8 bytes
#define PKT_PS1_PRIM (TEST_AREA + 0xD000)
#define PKT_NAT_PRIM (TEST_AREA + 0xE000)
#define PKT_OT_ENTRIES 4096
#define PS1_FT4_SIZE 0x28
#define PS1_GT3_SIZE 0x28

typedef struct {
    uint32_t ps1_size;  // one PS1 packet
    uint32_t nat_size;  // the same packet natively
    uint32_t slots;     // packets the buffers hold
    uint32_t ot_stride; // bytes between native table entries
} PacketLayout;

static uint32_t rd32(const uint8_t* ram, uint32_t addr) {
    uint32_t v;
    memcpy(&v, ram + (addr - RAM_BASE), 4);
    return v;
}

// The native pointer for a PS1 link: a packet start in the PS1 buffer maps
// to the same packet in the native buffer, anything else to its RAM address.
static uint32_t link_to_native(const PacketLayout* l, uint32_t link) {
    uint32_t a = RAM_BASE | (link & 0xFFFFFF);
    if (a >= PKT_PS1_PRIM && a < PKT_PS1_PRIM + l->slots * l->ps1_size && (a - PKT_PS1_PRIM) % l->ps1_size == 0) {
        return PKT_NAT_PRIM + (a - PKT_PS1_PRIM) / l->ps1_size * l->nat_size;
    }
    return a;
}

// Fills both tables and both packet buffers with the same content. The table
// links point below 0x80100000, never into the packet buffers.
static void gen_packet_buffers(Rng* r, const PacketLayout* l) {
    uint32_t i;
    for (i = 0; i < PKT_OT_ENTRIES; i++) {
        uint32_t link = rng_below(r, 0x100000) & ~3U;
        *(uint32_t*)(uintptr_t)(PKT_PS1_OT + 4 * i) = link;
        *(uint32_t*)(uintptr_t)(PKT_NAT_OT + l->ot_stride * i) = RAM_BASE | link;
        if (l->ot_stride == 8) {
            *(uint32_t*)(uintptr_t)(PKT_NAT_OT + 8 * i + 4) = rng_u32(r);
        }
    }
    for (i = 0; i < l->slots; i++) {
        uint32_t p = PKT_PS1_PRIM + i * l->ps1_size, n = PKT_NAT_PRIM + i * l->nat_size;
        uint32_t tag;
        rng_fill(r, p, l->ps1_size);
        tag = *(uint32_t*)(uintptr_t)p;
        *(uint32_t*)(uintptr_t)n = link_to_native(l, tag);
        *(uint32_t*)(uintptr_t)(n + 4) = tag >> 24;
        memcpy((void*)(uintptr_t)(n + 8), (void*)(uintptr_t)(p + 4), l->ps1_size - 4);
    }
}

// Compares the tables and every packet slot (a slot neither side wrote is
// equal from the input). With `has_ret`, the return values are the next free
// packet and must point at the same slot.
static int check_packets(
    const PacketLayout* l, int has_ret, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen) {
    uint8_t* ram = g_ram_base();
    uint32_t i, k;
    if (has_ret) {
        uint32_t used_o = ret_orig - PKT_PS1_PRIM, used_n = ret_nat - PKT_NAT_PRIM;
        if (used_o % l->ps1_size || used_n % l->nat_size || used_o / l->ps1_size != used_n / l->nat_size) {
            snprintf(out, outlen, "packets: the original returns %08X (%u bytes on), C %08X (%u bytes on)", ret_orig,
                     used_o, ret_nat, used_n);
            return 1;
        }
    }
    for (i = 0; i < PKT_OT_ENTRIES; i++) {
        uint32_t e = rd32(orig, PKT_PS1_OT + 4 * i);
        uint32_t want = link_to_native(l, e);
        uint32_t got = rd32(ram, PKT_NAT_OT + l->ot_stride * i);
        if ((e >> 24) != 0 || want != got) {
            snprintf(out, outlen, "OT entry %u: original %08X (native %08X), C %08X", i, e, want, got);
            return 1;
        }
        if (l->ot_stride == 8 && rd32(ram, PKT_NAT_OT + 8 * i + 4) != rd32(orig, PKT_NAT_OT + 8 * i + 4)) {
            snprintf(out, outlen, "OT entry %u: C changed its len word", i);
            return 1;
        }
    }
    for (k = 0; k < l->slots; k++) {
        uint32_t p = PKT_PS1_PRIM + k * l->ps1_size, q = PKT_NAT_PRIM + k * l->nat_size;
        uint32_t tag = rd32(orig, p);
        uint32_t addr = rd32(ram, q), len = rd32(ram, q + 4);
        if (link_to_native(l, tag) != addr || (tag >> 24) != len) {
            snprintf(out, outlen, "packet %u tag: original %08X (native %08X, len %u), C addr %08X len %u", k, tag,
                     link_to_native(l, tag), tag >> 24, addr, len);
            return 1;
        }
        for (i = 4; i < l->ps1_size; i++) {
            uint8_t a = orig[p + i - RAM_BASE], b = ram[q + 4 + i - RAM_BASE];
            if (a != b) {
                snprintf(out, outlen, "packet %u byte %u: original %02X, C %02X", k, i, a, b);
                return 1;
            }
        }
    }
    // Both sides agree there: hide these ranges from the byte compare.
    memcpy(ram + (PKT_PS1_OT - RAM_BASE), orig + (PKT_PS1_OT - RAM_BASE), 4 * PKT_OT_ENTRIES);
    memcpy(orig + (PKT_NAT_OT - RAM_BASE), ram + (PKT_NAT_OT - RAM_BASE), l->ot_stride * PKT_OT_ENTRIES);
    memcpy(ram + (PKT_PS1_PRIM - RAM_BASE), orig + (PKT_PS1_PRIM - RAM_BASE), l->slots * l->ps1_size);
    memcpy(orig + (PKT_NAT_PRIM - RAM_BASE), ram + (PKT_NAT_PRIM - RAM_BASE), l->slots * l->nat_size);
    return 0;
}

// ---- battle2 BattleEffectSpriteAdd(desc, ot, otLen, prim): one POLY_FT4 ----

static void gen_sprite(Rng* r, Trial* t, const Case* c) {
    int16_t* d = (int16_t*)(uintptr_t)PKT_DESC;
    int32_t otLen = rng_range(r, 1, 12);
    int32_t z;
    uint32_t k = rng_below(r, 10);
    (void)c;
    gen_gte_random(r);
    rng_fill(r, PKT_DESC, 16);
    d[0] = rng_below(r, 2) ? (int16_t)rng_range(r, -512, 512) : edge16(r);
    d[1] = rng_below(r, 2) ? (int16_t)rng_range(r, -512, 512) : edge16(r);
    // TRZ: behind the camera, or a depth whose table index fits the table
    z = k == 0 ? -(int32_t)rng_below(r, 0x10000) : k == 1 ? 0 : (int32_t)rng_range(r, 1, 0xFFFF);
    gte_ctrl_write(7, (uint32_t)z);
    PacketLayout l = {PS1_FT4_SIZE, g_native_poly_ft4_size, 1, 8};
    gen_packet_buffers(r, &l);
    t->args[0] = PKT_DESC;
    t->args[1] = PKT_PS1_OT;
    t->args[2] = (uint32_t)otLen;
    t->args[3] = PKT_PS1_PRIM;
    snprintf(t->desc, sizeof(t->desc), "desc={x %d, y %d, %08X %08X %08X} otLen=%d TRZ=%d", d[0], d[1],
             *(uint32_t*)(uintptr_t)(PKT_DESC + 4), *(uint32_t*)(uintptr_t)(PKT_DESC + 8),
             *(uint32_t*)(uintptr_t)(PKT_DESC + 12), otLen, z);
}

static uint32_t nat_sprite(const Trial* t) {
    return (uint32_t)(uintptr_t)BattleEffectSpriteAdd((void*)(uintptr_t)t->args[0], (uint32_t**)(uintptr_t)PKT_NAT_OT,
                                                      (int)t->args[2], (void*)(uintptr_t)PKT_NAT_PRIM);
}

static int check_sprite(const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen) {
    PacketLayout l = {PS1_FT4_SIZE, g_native_poly_ft4_size, 1, 8};
    (void)t;
    return check_packets(&l, 1, ret_orig, ret_nat, orig, out, outlen);
}

static uint32_t mut_sprite_byte(const Trial* t) {
    uint32_t ret = nat_sprite(t);
    if (ret != PKT_NAT_PRIM) {
        *(volatile uint8_t*)(uintptr_t)(PKT_NAT_PRIM + 8 + 0x1A) ^= 1; // the tpage of the packet
    }
    return ret;
}

// ---- battle2 func_800D4D90(desc, ot, otLen, prim): one POLY_FT4 per quad of a frame ----

#define PKT_ANIM (TEST_AREA + 0x20000) // SpriteAnim: unk0, frameCount, then the frames
#define SPRITE_MAX_QUADS 6

static void gen_sprite_parts(Rng* r, Trial* t, const Case* c) {
    uint8_t* d = (uint8_t*)(uintptr_t)PKT_DESC;
    uint32_t nframes = 1 + rng_below(r, 4), sel = rng_below(r, nframes), f, q, at = PKT_ANIM + 8;
    int32_t otLen = rng_range(r, 1, 12);
    uint32_t k = rng_below(r, 10);
    int32_t z = k == 0 ? -(int32_t)rng_below(r, 0x10000) : k == 1 ? 0 : (int32_t)rng_range(r, 1, 0xFFFF);
    uint16_t index;
    (void)c;
    gen_gte_random(r);
    gte_ctrl_write(7, (uint32_t)z);
    rng_fill(r, PKT_ANIM, 0x1000);
    for (f = 0; f < nframes; f++) {
        // the selected frame may be empty (0) or negative; the others have quads
        int16_t count = (int16_t)rng_range(r, f == sel ? -1 : 0, SPRITE_MAX_QUADS);
        int16_t* hdr = (int16_t*)(uintptr_t)at;
        if (f == sel && rng_below(r, 4)) {
            count = (int16_t)rng_range(r, 1, SPRITE_MAX_QUADS);
        }
        hdr[1] = count;
        at += 4;
        for (q = 0; q < (uint32_t)(count > 0 ? count : 0); q++, at += 0x14) {
            int16_t* xy = (int16_t*)(uintptr_t)(at + 4);
            uint32_t* flags = (uint32_t*)(uintptr_t)at;
            *flags = rng_u32(r) & (rng_below(r, 2) ? 0x303U : 0xFFFFFFFFU);
            xy[0] = rng_below(r, 4) ? (int16_t)rng_range(r, -256, 256) : edge16(r);
            xy[1] = rng_below(r, 4) ? (int16_t)rng_range(r, -256, 256) : edge16(r);
        }
    }
    rng_fill(r, PKT_DESC, 12);
    *(uint32_t*)(uintptr_t)PKT_DESC = PKT_ANIM;
    index = (uint16_t)(sel | (rng_below(r, 2) ? 0x8000 : 0));
    memcpy(d + 8, &index, 2);
    PacketLayout l = {PS1_FT4_SIZE, g_native_poly_ft4_size, SPRITE_MAX_QUADS, 8};
    gen_packet_buffers(r, &l);
    t->args[0] = PKT_DESC;
    t->args[1] = PKT_PS1_OT;
    t->args[2] = (uint32_t)otLen;
    t->args[3] = PKT_PS1_PRIM;
    snprintf(t->desc, sizeof(t->desc), "frames=%u frameIndex=%04X quads=%d otLen=%d TRZ=%d", nframes, index,
             *(int16_t*)(uintptr_t)(PKT_ANIM + 8 + 2), otLen, z);
}

static uint32_t nat_sprite_parts(const Trial* t) {
    return (uint32_t)(uintptr_t)func_800D4D90((void*)(uintptr_t)t->args[0], (uint32_t**)(uintptr_t)PKT_NAT_OT,
                                              (int)t->args[2], (void*)(uintptr_t)PKT_NAT_PRIM);
}

static int check_sprite_parts(
    const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen) {
    PacketLayout l = {PS1_FT4_SIZE, g_native_poly_ft4_size, SPRITE_MAX_QUADS, 8};
    (void)t;
    return check_packets(&l, 1, ret_orig, ret_nat, orig, out, outlen);
}

// ---- world func_800BCBE8(tris, end, norms, prims): one POLY_GT3 per visible triangle ----
//
// The table is the global D_800BD130 (OT_TYPE*): the original reads the PS1
// table from it, the native call gets the native one, and the check puts the
// PS1 value back before the byte compare.

#define WM_OT_PTR 0x800BD130U
#define WM_NEAR 0x800BD134U
#define WM_FOG 0x800BD138U
#define WM_HIT 0x800BD13CU
#define WM_TRI_WATCH 0x800BD144U
#define WM_TEXTURES 0x800BD148U // u32[0x200]
#define WM_TRIS (TEST_AREA + 0x30000)
#define WM_NORMS (TEST_AREA + 0x31000)
#define WM_MAX_TRIS 8

static const PacketLayout* gt3_layout(void) {
    static PacketLayout l;
    l.ps1_size = PS1_GT3_SIZE;
    l.nat_size = g_native_poly_gt3_size;
    l.slots = WM_MAX_TRIS;
    l.ot_stride = 8;
    return &l;
}

static void gen_bcbe8(Rng* r, Trial* t, const Case* c) {
    int16_t* sv = (int16_t*)(uintptr_t)SPAD_BASE;
    uint32_t ntris = rng_below(r, WM_MAX_TRIS + 1), i; // 0: the loop still runs once
    uint32_t k = rng_below(r, 4);
    (void)c;
    gen_gte_random(r);
    for (i = 0; i < 128; i++) { // WmScreenVertex: x, y, z, insideX, insideY
        sv[4 * i] = (int16_t)rng_range(r, -100, 420);
        sv[4 * i + 1] = (int16_t)rng_range(r, -100, 340);
        sv[4 * i + 2] = (int16_t)rng_u32(r);
        sv[4 * i + 3] = (int16_t)((rng_below(r, 4) != 0) | ((rng_below(r, 4) != 0) << 8));
    }
    rng_fill(r, WM_TRIS, 12 * WM_MAX_TRIS);
    fill_svectors(r, WM_NORMS, 128);
    rng_fill(r, WM_TEXTURES, 0x800);
    *(uint32_t*)(uintptr_t)WM_OT_PTR = PKT_PS1_OT;
    *(int32_t*)(uintptr_t)WM_NEAR = k == 0 ? 5500 : (int32_t)rng_below(r, 0x10000);
    *(int32_t*)(uintptr_t)WM_FOG = k == 1 ? 0 : k == 2 ? 16000 : (int32_t)rng_below(r, 0x10000);
    *(int32_t*)(uintptr_t)WM_HIT = (int32_t)rng_below(r, 2);
    *(uint32_t*)(uintptr_t)WM_TRI_WATCH = rng_below(r, 2) ? WM_TRIS + 12 * rng_below(r, WM_MAX_TRIS) : 0;
    gen_packet_buffers(r, gt3_layout());
    t->args[0] = WM_TRIS;
    t->args[1] = WM_TRIS + 12 * ntris;
    t->args[2] = WM_NORMS;
    t->args[3] = PKT_PS1_PRIM;
    snprintf(t->desc, sizeof(t->desc), "tris=%u near=%d fog=%d watch=%08X", ntris, *(int32_t*)(uintptr_t)WM_NEAR,
             *(int32_t*)(uintptr_t)WM_FOG, *(uint32_t*)(uintptr_t)WM_TRI_WATCH);
}

static uint32_t nat_bcbe8(const Trial* t) {
    *(uint32_t*)(uintptr_t)WM_OT_PTR = PKT_NAT_OT;
    func_800BCBE8((void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1], (void*)(uintptr_t)t->args[2],
                  (uint32_t*)(uintptr_t)PKT_NAT_PRIM);
    return 0;
}

static int check_bcbe8(const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen) {
    uint8_t* ram = g_ram_base();
    (void)t;
    if (rd32(orig, WM_OT_PTR) != PKT_PS1_OT || rd32(ram, WM_OT_PTR) != PKT_NAT_OT) {
        snprintf(out, outlen, "D_800BD130 changed: original %08X, C %08X", rd32(orig, WM_OT_PTR), rd32(ram, WM_OT_PTR));
        return 1;
    }
    memcpy(ram + (WM_OT_PTR - RAM_BASE), orig + (WM_OT_PTR - RAM_BASE), 4);
    return check_packets(gt3_layout(), 0, ret_orig, ret_nat, orig, out, outlen);
}

// ---- packets of several sizes: walk both buffers by the tag lengths ----
//
// The buffers start filled with one byte value on both sides, so a byte that
// neither side writes is equal whatever the layout.

#define PKT_FILL 0x5A
#define PKT_BUF_SIZE 0x800
#define PKT_MAX 64

typedef struct {
    uint32_t n;
    uint32_t ps1[PKT_MAX], nat[PKT_MAX], len[PKT_MAX];
} PacketWalk;

static void gen_packet_tables(Rng* r) {
    uint32_t i;
    for (i = 0; i < PKT_OT_ENTRIES; i++) {
        uint32_t link = rng_below(r, 0x100000) & ~3U;
        *(uint32_t*)(uintptr_t)(PKT_PS1_OT + 4 * i) = link;
        *(uint32_t*)(uintptr_t)(PKT_NAT_OT + 8 * i) = RAM_BASE | link;
        *(uint32_t*)(uintptr_t)(PKT_NAT_OT + 8 * i + 4) = rng_u32(r);
    }
    memset((void*)(uintptr_t)PKT_PS1_PRIM, PKT_FILL, PKT_BUF_SIZE);
    memset((void*)(uintptr_t)PKT_NAT_PRIM, PKT_FILL, PKT_BUF_SIZE);
}

static uint32_t walk_link(const PacketWalk* w, uint32_t link) {
    uint32_t a = RAM_BASE | (link & 0xFFFFFF), i;
    for (i = 0; i < w->n; i++) {
        if (w->ps1[i] == a) {
            return w->nat[i];
        }
    }
    return a;
}

static int check_packet_walk_stride(uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen, uint32_t stride) {
    uint8_t* ram = g_ram_base();
    PacketWalk w;
    uint32_t p = PKT_PS1_PRIM, q = PKT_NAT_PRIM, i, k;
    w.n = 0;
    while (p < ret_orig && q < ret_nat && w.n < PKT_MAX) {
        uint32_t lo = rd32(orig, p) >> 24, ln = rd32(ram, q + 4);
        if (lo != ln || lo == 0) {
            snprintf(out, outlen, "packet %u: original length %u, C length %u", w.n, lo, ln);
            return 1;
        }
        w.ps1[w.n] = p;
        w.nat[w.n] = q;
        w.len[w.n++] = lo;
        p += 4 + 4 * lo;
        q += 8 + 4 * lo;
    }
    if (p != ret_orig || q != ret_nat || p > PKT_PS1_PRIM + PKT_BUF_SIZE || q > PKT_NAT_PRIM + PKT_BUF_SIZE) {
        snprintf(out, outlen, "packets: the original returns %08X, C %08X, after %u packets", ret_orig, ret_nat, w.n);
        return 1;
    }
    for (i = 0; i < PKT_OT_ENTRIES; i++) {
        uint32_t e = rd32(orig, PKT_PS1_OT + 4 * i), want = walk_link(&w, e);
        uint32_t got = rd32(ram, PKT_NAT_OT + stride * i);
        if ((e >> 24) != 0 || want != got || (stride == 8 && rd32(ram, PKT_NAT_OT + stride * i + 4) != rd32(orig, PKT_NAT_OT + stride * i + 4))) {
            snprintf(out, outlen, "OT entry %u: original %08X (native %08X), C %08X", i, e, want, got);
            return 1;
        }
    }
    for (k = 0; k < w.n; k++) {
        uint32_t tag = rd32(orig, w.ps1[k]), addr = rd32(ram, w.nat[k]);
        if (walk_link(&w, tag) != addr) {
            snprintf(
                out, outlen, "packet %u link: original %08X (native %08X), C %08X", k, tag, walk_link(&w, tag), addr);
            return 1;
        }
        for (i = 4; i < 4 + 4 * w.len[k]; i++) {
            uint8_t a = orig[w.ps1[k] + i - RAM_BASE], b = ram[w.nat[k] + 4 + i - RAM_BASE];
            if (a != b) {
                snprintf(out, outlen, "packet %u (length %u) byte %u: original %02X, C %02X", k, w.len[k], i, a, b);
                return 1;
            }
        }
    }
    for (i = p; i < PKT_PS1_PRIM + PKT_BUF_SIZE; i++) {
        if (orig[i - RAM_BASE] != PKT_FILL) {
            snprintf(out, outlen, "the original wrote %08X, after its last packet", i);
            return 1;
        }
    }
    for (i = q; i < PKT_NAT_PRIM + PKT_BUF_SIZE; i++) {
        if (ram[i - RAM_BASE] != PKT_FILL) {
            snprintf(out, outlen, "C wrote %08X, after its last packet", i);
            return 1;
        }
    }
    memcpy(ram + (PKT_PS1_OT - RAM_BASE), orig + (PKT_PS1_OT - RAM_BASE), 4 * PKT_OT_ENTRIES);
    memcpy(orig + (PKT_NAT_OT - RAM_BASE), ram + (PKT_NAT_OT - RAM_BASE), stride * PKT_OT_ENTRIES);
    memcpy(ram + (PKT_PS1_PRIM - RAM_BASE), orig + (PKT_PS1_PRIM - RAM_BASE), PKT_BUF_SIZE);
    memcpy(orig + (PKT_NAT_PRIM - RAM_BASE), ram + (PKT_NAT_PRIM - RAM_BASE), PKT_BUF_SIZE);
    return 0;
}

static int check_packet_walk(uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen) {
    return check_packet_walk_stride(ret_orig, ret_nat, orig, out, outlen, 8);
}

// ---- battle2 func_800D7D3C(model, ot, otLen, prim): textured triangles and quads ----
//
// ModelOffsetRenderDesc: ModelRenderDesc (model, flags, uvOffset, color,
// tpage, clut) and one SVECTOR offset per polygon. The model: a byte offset
// from the vertex block to the polygon runs, the vertex block (SVECTORs), then
// a count and tpage bits, ModelTexTri entries, a word count, ModelTexQuad
// entries. A vertex field is a byte offset into the vertex block.

#define MDL_DATA (TEST_AREA + 0x20000)
#define MDL_OFFSETS (TEST_AREA + 0x22000)
#define MDL_VERTICES 24

// A camera that sees most of the model, or (one trial in four) the random state.
static void gen_camera(Rng* r) {
    int i;
    if (rng_below(r, 4) == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        int16_t a = (int16_t)rng_range(r, -800, 800), b = (int16_t)rng_range(r, -800, 800);
        if (i == 0) {
            a = (int16_t)(4096 - rng_below(r, 400)); // R11
        } else if (i == 2) {
            a = (int16_t)(4096 - rng_below(r, 400)); // R22
        } else if (i == 4) {
            a = (int16_t)(4096 - rng_below(r, 400)); // R33
            b = (int16_t)rng_u32(r);
        }
        gte_ctrl_write(i, (uint16_t)a | ((uint32_t)(uint16_t)b << 16));
    }
    gte_ctrl_write(5, (uint32_t)rng_range(r, -300, 300));
    gte_ctrl_write(6, (uint32_t)rng_range(r, -300, 300));
    gte_ctrl_write(7, (uint32_t)rng_range(r, 600, 8000));
    gte_ctrl_write(24, 160U << 16);
    gte_ctrl_write(25, 120U << 16);
    gte_ctrl_write(26, (uint32_t)rng_range(r, 200, 1000));
    gte_ctrl_write(29, 0x155);
    gte_ctrl_write(30, 0x100);
}

// Variant 0: func_800D7D3C (two runs, an offset per polygon). Variant 1:
// func_800D29D4 (four runs: textured triangles and quads, then Gouraud
// triangles and quads, ModelColorTri 0x14 and ModelColorQuad 0x18 bytes).
static void gen_model_tex(Rng* r, Trial* t, const Case* c) {
    uint32_t ntri = rng_below(r, 9), nquad = rng_below(r, 9), ncol3 = 0, ncol4 = 0, i, k;
    uint32_t* model = (uint32_t*)(uintptr_t)MDL_DATA;
    uint32_t verts = MDL_DATA + 4, at;
    int32_t otLen = rng_range(r, 1, 10);
    uint8_t* d = (uint8_t*)(uintptr_t)PKT_DESC;
    (void)c;
    gen_gte_random(r);
    gen_camera(r);
    rng_fill(r, MDL_DATA, 0x800);
    model[0] = 8 * MDL_VERTICES;
    fill_svectors(r, verts, MDL_VERTICES);
    for (i = 0; i < MDL_VERTICES; i++) {
        int16_t* v = (int16_t*)(uintptr_t)(verts + 8 * i);
        if (rng_below(r, 10)) {
            v[0] = (int16_t)rng_range(r, -600, 600);
            v[1] = (int16_t)rng_range(r, -600, 600);
            v[2] = (int16_t)rng_range(r, -600, 600);
        }
    }
    at = verts + 8 * MDL_VERTICES;
    *(int16_t*)(uintptr_t)at = (int16_t)ntri;
    at += 4;
    // uv0Clut: the clut half below 0x4000, as in real data; random clut words
    // make the original's `add` of the desc clut overflow in half the trials.
    for (k = 0; k < ntri; k++, at += 0x10) {
        int16_t* e = (int16_t*)(uintptr_t)at;
        for (i = 0; i < 3; i++) {
            e[i] = (int16_t)(8 * rng_below(r, MDL_VERTICES));
        }
        *(uint32_t*)(uintptr_t)(at + 8) &= 0x3FFFFFFFU;
    }
    *(uint32_t*)(uintptr_t)at = nquad;
    at += 4;
    for (k = 0; k < nquad; k++, at += 0x14) {
        int16_t* e = (int16_t*)(uintptr_t)at;
        for (i = 0; i < 4; i++) {
            e[i] = (int16_t)(8 * rng_below(r, MDL_VERTICES));
        }
        *(uint32_t*)(uintptr_t)(at + 8) &= 0x3FFFFFFFU;
    }
    if (c->variant == 1) {
        ncol3 = rng_below(r, 9);
        ncol4 = rng_below(r, 9);
        *(int16_t*)(uintptr_t)at = (int16_t)ncol3;
        at += 4;
        for (k = 0; k < ncol3; k++, at += 0x14) {
            for (i = 0; i < 3; i++) {
                ((int16_t*)(uintptr_t)at)[i] = (int16_t)(8 * rng_below(r, MDL_VERTICES));
            }
        }
        *(uint32_t*)(uintptr_t)at = ncol4;
        at += 4;
        for (k = 0; k < ncol4; k++, at += 0x18) {
            for (i = 0; i < 4; i++) {
                ((int16_t*)(uintptr_t)at)[i] = (int16_t)(8 * rng_below(r, MDL_VERTICES));
            }
        }
        *(uint32_t*)(uintptr_t)0x800D3544U = rng_u32(r); // D_800D3544, D_800D3546: the counters
    }
    // one offset per polygon, and two more: the original reads one entry early
    fill_svectors(r, MDL_OFFSETS, ntri + nquad + 2);
    for (i = 0; i < 4 * (ntri + nquad + 2); i++) {
        ((int16_t*)(uintptr_t)MDL_OFFSETS)[i] = (int16_t)rng_range(r, -64, 64);
    }
    rng_fill(r, PKT_DESC, 0x14);
    *(uint32_t*)(uintptr_t)PKT_DESC = MDL_DATA;
    *(uint32_t*)(uintptr_t)(PKT_DESC + 0x10) = MDL_OFFSETS;
    *(uint16_t*)(uintptr_t)(PKT_DESC + 0xE) &= 0x3FFF; // clut
    if (rng_below(r, 5) == 0) {
        *(uint16_t*)(uintptr_t)(PKT_DESC + 0xA) = 0; // color 0: the colour paths without dpcs/dpct
    }
    gen_packet_tables(r);
    t->args[0] = PKT_DESC;
    t->args[1] = PKT_PS1_OT;
    t->args[2] = (uint32_t)otLen;
    t->args[3] = PKT_PS1_PRIM;
    snprintf(t->desc, sizeof(t->desc),
             "runs=%u/%u/%u/%u flags=%08X uvOffset=%04X color=%04X tpage=%04X clut=%04X otLen=%d TRZ=%d H=%u", ntri,
             nquad, ncol3, ncol4, *(uint32_t*)(d + 4), *(uint16_t*)(d + 8), *(uint16_t*)(d + 10), *(uint16_t*)(d + 12),
             *(uint16_t*)(d + 14), otLen, (int32_t)gte_ctrl_read(7), gte_ctrl_read(26));
}

static uint32_t nat_model_tex(const Trial* t) {
    return (uint32_t)(uintptr_t)func_800D7D3C((void*)(uintptr_t)t->args[0], (uint32_t**)(uintptr_t)PKT_NAT_OT,
                                              (int)t->args[2], (void*)(uintptr_t)PKT_NAT_PRIM);
}

static uint32_t nat_model_all(const Trial* t) {
    return (uint32_t)(uintptr_t)func_800D29D4((void*)(uintptr_t)t->args[0], (uint32_t**)(uintptr_t)PKT_NAT_OT,
                                              (int)t->args[2], (void*)(uintptr_t)PKT_NAT_PRIM);
}

static int check_model_tex(
    const Trial* t, uint32_t ret_orig, uint32_t ret_nat, uint8_t* orig, char* out, size_t outlen) {
    (void)t;
    return check_packet_walk(ret_orig, ret_nat, orig, out, outlen);
}

// ---- field FieldModelAnimCalcMtrxs(model, matrix, animationId, frame): bone matrices ----
//
// FieldModelEntry (0x24 bytes) points at the model data: FieldModelBone
// entries (length, parent, hasPart), and at animationOffset the
// FieldModelAnimation table (0x10 bytes each). An animation's data: a word,
// one FieldModelBoneAnim (8 bytes) per bone, then the rotation bytes and the
// translation halfwords at their offsets, indexed by frameCount * index +
// frame. The bone matrices go to the scratchpad (root at 0x1F800020), and to
// partMatrices for bones with a part.

#define FM_ENTRY (TEST_AREA + 0x0000)
#define FM_MATRIX (TEST_AREA + 0x0100)
#define FM_DATA (TEST_AREA + 0x1000)  // model data: bones, then the animation table
#define FM_ANIM (TEST_AREA + 0x4000)  // animation data
#define FM_PARTS (TEST_AREA + 0x8000) // one MATRIX per bone
#define FM_MAX_BONES 24
#define FM_ANIMS 3

static void gen_bones(Rng* r, Trial* t, const Case* c) {
    uint8_t* e = (uint8_t*)(uintptr_t)FM_ENTRY;
    uint32_t bones = 1 + rng_below(r, FM_MAX_BONES), i, a;
    uint32_t frames = 1 + rng_below(r, 16), rots = 1 + rng_below(r, 32), trans = 1 + rng_below(r, 16);
    uint32_t statics = 1 + rng_below(r, 16), anim_table = 4 * FM_MAX_BONES;
    uint8_t id = (uint8_t)rng_below(r, FM_ANIMS);
    int32_t frame = (int32_t)rng_below(r, frames);
    int16_t* m = (int16_t*)(uintptr_t)FM_MATRIX;
    (void)c;
    gen_gte_random(r);
    rng_fill(r, SPAD_BASE, SPAD_SIZE);
    *(uint32_t*)(uintptr_t)SPAD_BASE = rng_below(r, 4); // scratch flags: translations, own transform
    rng_fill(r, FM_ENTRY, 0x24);
    e[0] = rng_below(r, 10) ? 1 : 0; // flags: 0 returns at once
    e[2] = (uint8_t)bones;
    *(int32_t*)(e + 0x08) = rng_range(r, -2000, 2000);
    *(int32_t*)(e + 0x0C) = rng_range(r, -2000, 2000);
    *(int32_t*)(e + 0x10) = rng_range(r, -2000, 2000);
    *(uint16_t*)(e + 0x1A) = (uint16_t)anim_table;
    *(uint32_t*)(e + 0x1C) = FM_DATA;
    *(uint32_t*)(e + 0x20) = FM_PARTS;
    rng_fill(r, FM_MATRIX, 0x20);
    for (i = 0; i < 9; i++) {
        m[i] = (int16_t)rng_range(r, -4096, 4096);
    }
    for (i = 0; i < 3; i++) {
        *(int32_t*)(uintptr_t)(FM_MATRIX + 0x14 + 4 * i) = rng_range(r, -4000, 4000);
    }
    rng_fill(r, FM_DATA, 0x200);
    for (i = 0; i < bones; i++) {
        uint8_t* b = (uint8_t*)(uintptr_t)(FM_DATA + 4 * i);
        *(int16_t*)b = (int16_t)rng_range(r, -300, 300);
        b[2] = (uint8_t)(int8_t)((int32_t)rng_below(r, i + 1) - 1); // -1 (root) or an earlier bone
        b[3] = (uint8_t)rng_below(r, 2);
    }
    rng_fill(r, FM_ANIM, 0x1000);
    for (a = 0; a < FM_ANIMS; a++) {
        uint8_t* an = (uint8_t*)(uintptr_t)(FM_DATA + anim_table + 0x10 * a);
        uint32_t rot_off = 4 + 8 * bones, tr_off = (rot_off + frames * rots + 1) & ~1U;
        uint32_t st_off = tr_off + 2 * frames * trans;
        *(uint16_t*)an = (uint16_t)frames;
        an[2] = (uint8_t)bones;
        an[3] = (uint8_t)trans;
        an[4] = (uint8_t)statics;
        an[5] = (uint8_t)rots;
        *(uint16_t*)(an + 6) = (uint16_t)tr_off;
        *(uint16_t*)(an + 8) = (uint16_t)st_off;
        *(uint16_t*)(an + 10) = (uint16_t)rot_off;
        *(uint32_t*)(an + 12) = FM_ANIM;
    }
    for (i = 0; i < bones; i++) {
        uint8_t* ba = (uint8_t*)(uintptr_t)(FM_ANIM + 4 + 8 * i);
        uint32_t j;
        ba[0] = (uint8_t)rng_u32(r);
        for (j = 0; j < 3; j++) {
            // an animated angle indexes the rotation bytes; a fixed one is the angle
            ba[1 + j] = (ba[0] & (1 << j)) ? (uint8_t)rng_below(r, rots) : (uint8_t)rng_u32(r);
            ba[4 + j] = (ba[0] & (0x10 << j))  ? (uint8_t)rng_below(r, trans)
                        : rng_below(r, 4) == 0 ? 0xFF
                                               : (uint8_t)rng_below(r, statics);
        }
    }
    {
        // the translations, in a sane range
        uint8_t* an = (uint8_t*)(uintptr_t)(FM_DATA + anim_table);
        uint32_t tr = FM_ANIM + *(uint16_t*)(an + 6), n = 2 * frames * trans + 2 * statics;
        for (i = 0; i < n / 2; i++) {
            ((int16_t*)(uintptr_t)tr)[i] = (int16_t)rng_range(r, -500, 500);
        }
    }
    t->args[0] = FM_ENTRY;
    t->args[1] = FM_MATRIX;
    t->args[2] = id;
    t->args[3] = (uint32_t)frame;
    snprintf(t->desc, sizeof(t->desc), "flags=%u bones=%u anim=%u frame=%d frames=%u scratch flags=%u", e[0], bones, id,
             frame, frames, *(uint32_t*)(uintptr_t)SPAD_BASE);
}

static uint32_t nat_bones(const Trial* t) {
    FieldModelAnimCalcMtrxs(
        (void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1], (uint8_t)t->args[2], (int32_t)t->args[3]);
    return 0;
}

// The three copies: the same layouts (ChocoboModel has FieldModelEntry's
// fields at the same offsets), each with its own overlay and sine table.
static uint32_t nat_bones_chocobo(const Trial* t) {
    func_800AF11C((void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1], (int32_t)t->args[2], (int32_t)t->args[3]);
    return 0;
}
static uint32_t nat_bones_highway(const Trial* t) {
    func_800B1E98((void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1], (int32_t)t->args[2], (int32_t)t->args[3]);
    return 0;
}
static uint32_t nat_bones_world(const Trial* t) {
    WmCalculateBoneMatrixes(
        (void*)(uintptr_t)t->args[0], (void*)(uintptr_t)t->args[1], (int32_t)t->args[2], (int32_t)t->args[3]);
    return 0;
}

// ---- battle-result experience bars ----

int32_t func_80015668(int32_t finish);

static void gen_result_exp(Rng* r, Trial* t, const Case* c) {
    uint8_t* save = (uint8_t*)(uintptr_t)0x8009C6E4U;
    uint32_t* current = (uint32_t*)(uintptr_t)0x80075D04U;
    uint32_t* target = (uint32_t*)(uintptr_t)0x80075D14U;
    uint32_t* thresholds = (uint32_t*)(uintptr_t)0x80075D24U;
    int slot, member, level;
    gen_gte_random(r);
    rng_fill(r, 0x80075D04U, 0xE8);
    rng_fill(r, 0x8009C6E4U, 0x10F4);
    rng_fill(r, 0x8009D7E4U, 0x24);
    *(uint32_t*)(uintptr_t)0x80062E24U = rng_below(r, 4);
    *(uint32_t*)(uintptr_t)0x80062E28U = rng_below(r, 8);
    *(uint32_t*)(uintptr_t)0x80062E2CU = rng_below(r, 8);
    for (member = 0; member < 9; member++) {
        save[0x54 + member * 0x84] = member;
        save[0x55 + member * 0x84] = rng_range(r, 1, 99);
    }
    for (slot = 0; slot < 3; slot++) {
        uint32_t xp = rng_below(r, 10000);
        uint32_t mode = rng_below(r, 9);
        save[0x4F8 + slot] = rng_below(r, 12); // includes three IDs absent from the character table
        if (rng_below(r, 5) == 0) save[0x4F8 + slot] = 255;
        for (level = 0; level < 12; level++) {
            thresholds[slot * 12 + level] = xp;
            xp += rng_below(r, 1000); // includes equal thresholds
        }
        current[slot] = thresholds[slot * 12 + rng_below(r, 12)];
        if (mode == 0) current[slot] = 0;
        if (mode == 1) current[slot] = xp + 1000;
        if (mode == 2) current[slot] = rng_below(r, xp + 1);
        target[slot] = mode == 3 ? current[slot] : rng_below(r, xp + 1000);
        if (mode == 7) {
            thresholds[slot * 12] = thresholds[slot * 12 + 1] = 1000;
            current[slot] = 999;
            target[slot] = 2000;
        }
        if (mode == 8) {
            thresholds[slot * 12] = 0;
            thresholds[slot * 12 + 1] = 1000;
            current[slot] = 999;
            target[slot] = 2000;
        }
        ((uint8_t*)(uintptr_t)0x80075DE8U)[slot] = rng_range(r, 1, 99);
    }
    t->args[0] = rng_below(r, 4) == 0;
    snprintf(t->desc, sizeof(t->desc), "finish=%u party=%u,%u,%u tick=%u", t->args[0], save[0x4F8],
             save[0x4F9], save[0x4FA], *(uint32_t*)(uintptr_t)0x80062E24U);
}

static void setup_result_exp(Cpu* cpu, const Trial* t) {
    cpu->r[4] = t->args[0];
    cpu->r[28] = 0x80062D44U;
}

static uint32_t nat_result_exp(const Trial* t) {
    return func_80015668(t->args[0]);
}

// ---- field part colours: the same polygons, two native packet buffers ----

#define KAWAI_PART PKT_DESC
#define KAWAI_NATIVE_PART (PKT_DESC + 0x40)
#define KAWAI_DATA (TEST_AREA + 0x20000)
static const uint32_t kawai_ps1_sizes[8] = {52, 40, 40, 32, 20, 24, 28, 36};
static const uint32_t kawai_poly_sizes[8] = {24, 20, 12, 12, 8, 8, 16, 20};
static const uint8_t kawai_codes[8] = {0x3C, 0x34, 0x2C, 0x24, 0x20, 0x28, 0x30, 0x38};

void KawaiGradientColor(void* part);
void KawaiSetColorToPartPktsBelowLvl(void* part, int16_t r, int16_t g, int16_t b);

static void gen_kawai(Rng* r, Trial* t, const Case* c) {
    uint8_t* part = (uint8_t*)(uintptr_t)KAWAI_PART;
    uint8_t* native_part = (uint8_t*)(uintptr_t)KAWAI_NATIVE_PART;
    uint32_t vertices = rng_below(r, 31), at, type, i, j, buffer;
    uint32_t ps1_size = 0, nat_size = 0;
    int16_t* gradient = (int16_t*)(uintptr_t)(SPAD_BASE + 0x3F0);
    gen_gte_random(r);
    rng_fill(r, SPAD_BASE, SPAD_SIZE);
    rng_fill(r, KAWAI_PART, 0x80);
    rng_fill(r, KAWAI_DATA, 0x1000);
    part[2] = vertices;
    at = KAWAI_DATA + 4 + 8 * (vertices + 3); // the original preloads past the last vertex
    *(uint16_t*)(part + 14) = at - KAWAI_DATA;
    for (type = 0; type < 8; type++) {
        uint32_t count = vertices ? rng_below(r, 3) : 0;
        part[4 + type] = count;
        ps1_size += count * kawai_ps1_sizes[type];
        nat_size += count * g_native_field_packet_sizes[type];
        for (i = 0; i < count; i++, at += kawai_poly_sizes[type]) {
            uint32_t indices = 0;
            for (j = 0; j < 4; j++) indices |= rng_below(r, vertices) << (8 * j);
            *(uint32_t*)(uintptr_t)at = indices;
        }
    }
    *(uint16_t*)(part + 22) = ps1_size;
    *(uint32_t*)(part + 24) = KAWAI_DATA;
    *(uint32_t*)(part + 28) = PKT_PS1_PRIM;
    memcpy(native_part, part, 32);
    *(uint16_t*)(native_part + 22) = nat_size;
    *(uint32_t*)(native_part + 28) = PKT_NAT_PRIM;
    for (buffer = 0; buffer < 2; buffer++) {
        uint32_t p = PKT_PS1_PRIM + ps1_size * buffer;
        uint32_t n = PKT_NAT_PRIM + nat_size * buffer;
        for (type = 0; type < 8; type++) {
            for (i = 0; i < part[4 + type]; i++) {
                uint32_t link = rng_below(r, 4) ? (4 * rng_below(r, 0x40000) | 4) : 0;
                uint32_t len = kawai_ps1_sizes[type] / 4 - 1;
                rng_fill(r, p, kawai_ps1_sizes[type]);
                *(uint32_t*)(uintptr_t)p = link | (len << 24);
                ((uint8_t*)(uintptr_t)p)[7] = kawai_codes[type] | rng_below(r, 4);
                *(uint32_t*)(uintptr_t)n = RAM_BASE | link;
                *(uint32_t*)(uintptr_t)(n + 4) = len;
                memcpy((void*)(uintptr_t)(n + 8), (void*)(uintptr_t)(p + 4), kawai_ps1_sizes[type] - 4);
                p += kawai_ps1_sizes[type];
                n += g_native_field_packet_sizes[type];
            }
        }
    }
    *(uint8_t*)(uintptr_t)0x800DF114U = rng_below(r, 2);
    // Bounded transforms ensure both sides visit vertices above and below the level.
    if (rng_below(r, 2)) {
        for (i = 0; i < 5; i++) gte_ctrl_write(i, 0);
        gte_ctrl_write(0, 4096);
        gte_ctrl_write(2, 4096);
        gte_ctrl_write(4, 4096);
        for (i = 5; i < 8; i++) gte_ctrl_write(i, rng_range(r, -1000, 1000));
        for (i = 0; i < vertices + 3; i++) {
            int16_t* v = (int16_t*)(uintptr_t)(KAWAI_DATA + 4 + 8 * i);
            for (j = 0; j < 3; j++) v[j] = rng_range(r, -2000, 2000);
        }
    }
    if (c->variant == 0) {
        for (i = 0; i < 8; i++) gradient[i] = edge16(r);
        gradient[3] = rng_range(r, -8000, 8000);
        gradient[7] = gradient[3] + (rng_below(r, 2) ? rng_range(r, 2, 16000) : -rng_range(r, 2, 16000));
        *(uint32_t*)(uintptr_t)(SPAD_BASE + 0x3EC) = rng_below(r, 8);
    } else {
        *(uint32_t*)(uintptr_t)(SPAD_BASE + 0x200) = t->index % 8;
        *(int16_t*)(uintptr_t)(SPAD_BASE + 0x204) = edge16(r);
    }
    t->args[0] = KAWAI_PART;
    t->args[1] = (int32_t)edge16(r);
    t->args[2] = (int32_t)edge16(r);
    t->args[3] = (int32_t)edge16(r);
    t->aux[0] = ps1_size;
    t->aux[1] = nat_size;
    snprintf(t->desc, sizeof(t->desc), "vertices=%u counts=%u/%u/%u/%u/%u/%u/%u/%u buffer=%u flags=%X level=%d", vertices,
        part[4], part[5], part[6], part[7], part[8], part[9], part[10], part[11],
        *(uint8_t*)(uintptr_t)0x800DF114U, *(uint32_t*)(uintptr_t)(SPAD_BASE + 0x200),
        *(int16_t*)(uintptr_t)(SPAD_BASE + 0x204));
}

static uint32_t nat_kawai_gradient(const Trial* t) {
    KawaiGradientColor((void*)(uintptr_t)KAWAI_NATIVE_PART);
    return 0;
}

static uint32_t nat_kawai_below(const Trial* t) {
    KawaiSetColorToPartPktsBelowLvl((void*)(uintptr_t)KAWAI_NATIVE_PART, t->args[1], t->args[2], t->args[3]);
    return 0;
}

static int check_kawai(const Trial* t, uint32_t ro, uint32_t rn, uint8_t* orig, char* out, size_t len) {
    uint8_t* ram = g_ram_base();
    uint32_t buffer, type, i, j;
    for (buffer = 0; buffer < 2; buffer++) {
        uint32_t p = PKT_PS1_PRIM + t->aux[0] * buffer;
        uint32_t n = PKT_NAT_PRIM + t->aux[1] * buffer;
        for (type = 0; type < 8; type++) {
            uint32_t count = orig[KAWAI_PART + 4 + type - RAM_BASE];
            for (i = 0; i < count; i++) {
                uint32_t tag = rd32(orig, p);
                if ((RAM_BASE | (tag & 0xFFFFFF)) != rd32(ram, n) || (tag >> 24) != rd32(ram, n + 4)) {
                    snprintf(out, len, "buffer %u type %u packet %u: tag differs", buffer, type, i);
                    return 1;
                }
                for (j = 4; j < kawai_ps1_sizes[type]; j++) {
                    if (orig[p + j - RAM_BASE] != ram[n + 4 + j - RAM_BASE]) {
                        snprintf(out, len, "buffer %u type %u packet %u byte %u: original %02X C %02X", buffer, type, i, j,
                            orig[p + j - RAM_BASE], ram[n + 4 + j - RAM_BASE]);
                        return 1;
                    }
                }
                p += kawai_ps1_sizes[type];
                n += g_native_field_packet_sizes[type];
            }
        }
    }
    memcpy(ram + PKT_PS1_PRIM - RAM_BASE, orig + PKT_PS1_PRIM - RAM_BASE, t->aux[0] * 2);
    memcpy(orig + PKT_NAT_PRIM - RAM_BASE, ram + PKT_NAT_PRIM - RAM_BASE, t->aux[1] * 2);
    return 0;
}

// ---- mutants: wrong on purpose, to show that each comparison can fail ----

static uint32_t mut_kawai_packet(const Trial* t) {
    nat_kawai_gradient(t);
    if (t->aux[1]) {
        *(uint8_t*)(uintptr_t)(PKT_NAT_PRIM + 8) ^= 1;
    }
    return 0;
}

static uint32_t mut_kawai_tag(const Trial* t) {
    nat_kawai_gradient(t);
    if (t->aux[1]) {
        *(uint32_t*)(uintptr_t)PKT_NAT_PRIM ^= 4;
    }
    return 0;
}

static uint32_t mut_bcbe8_nothing(const Trial* t) {
    (void)t;
    *(uint32_t*)(uintptr_t)WM_OT_PTR = PKT_NAT_OT;
    return 0;
}

static uint32_t mut_flip13_for_12(const Trial* t) { return nat_flip13(t); }
static uint32_t mut_flip11_touch_gte(const Trial* t) {
    BattleModelFlipR11R21R31();
    Psyz_GteDataWrite(0, Psyz_GteDataRead(0) ^ 1);
    return 0;
}
static uint32_t mut_clip_inverted(const Trial* t) { return !nat_800D32B4(t); }
static uint32_t mut_copy_short(const Trial* t) {
    func_8001C3CC((void*)(uintptr_t)t->args[0], (const void*)(uintptr_t)t->args[1], t->args[2] ? t->args[2] - 1 : 0);
    return 0;
}
static uint32_t mut_atan_swapped(const Trial* t) {
    return (uint32_t)func_800A3534((int32_t)t->args[1], (int32_t)t->args[0]);
}
static uint32_t mut_vn_scratchpad(const Trial* t) {
    *(volatile uint8_t*)(uintptr_t)(SPAD_BASE + 0x123) ^= 0x40;
    return nat_vn(t);
}

// ---- call recorder control: six arguments, two calls, a same-file callee ----
#define CALL_FIXTURE_CODE (TEST_AREA + 0x50000)
#define CALL_FIXTURE_TARGET 0x80001000U
uint32_t dt_fixture_body(uint32_t x);
uint64_t dt_stub_dt_fixture_callee(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);

static const CallStub fixture_stubs[] = {{"dt_fixture_callee", CALL_FIXTURE_TARGET, 6, 1, 0, NULL}};

static void gen_call_fixture(Rng* r, Trial* t, const Case* c) {
    uint32_t code[] = {
        0x27BDFFE0, // addiu sp, sp, -32
        0xAFBF001C, // sw ra, 28(sp)
        0xAFB00018, // sw s0, 24(sp)
        0x24050002, 0x24060003, 0x24070004, // a1..a3 = 2,3,4
        0x24080005, 0xAFA80010, 0x24080006, 0xAFA80014, // stack arguments 5,6
        (3U << 26) | ((CALL_FIXTURE_TARGET >> 2) & 0x3FFFFFF), 0,
        0x00408021, // s0 = first return
        0x24040007, 0x24050008, 0x24060009, 0x2407000A,
        0x2408000B, 0xAFA80010, 0x2408000C, 0xAFA80014,
        (3U << 26) | ((CALL_FIXTURE_TARGET >> 2) & 0x3FFFFFF), 0,
        0x00501021, // v0 += s0
        0x8FB00018, 0x8FBF001C, 0x27BD0020, 0x03E00008, 0,
    };
    (void)c;
    gen_gte_random(r);
    memcpy((void*)(uintptr_t)CALL_FIXTURE_CODE, code, sizeof(code));
    t->args[0] = rng_u32(r);
    snprintf(t->desc, sizeof(t->desc), "same-file calls, x=%08X", t->args[0]);
}

static uint32_t nat_call_fixture(const Trial* t) { return dt_fixture_body(t->args[0]); }
static uint32_t mut_call_argument(const Trial* t) {
    uint32_t first = dt_stub_dt_fixture_callee(t->args[0] ^ 1, 2, 3, 4, 5, 6);
    return first + (uint32_t)dt_stub_dt_fixture_callee(7, 8, 9, 10, 11, 12);
}
static uint32_t mut_call_skip(const Trial* t) {
    return (uint32_t)dt_stub_dt_fixture_callee(t->args[0], 2, 3, 4, 5, 6);
}

// Synthetic LZCS/LZCR body and mutant, using the production native macro.
uint32_t dt_fixture_lzcr(uint32_t value, unsigned variant);
#define LZCR_CODE (TEST_AREA + 0x51000)
static void gen_lzcr(Rng* r, Trial* t, const Case* c) {
    static const uint32_t edges[] = {0, 0xFFFFFFFFU, 1, 0x7FFFFFFFU, 0x80000000U};
    static const uint32_t code[] = {
        0x4884F000, 0, 0, // mtc2 a0,LZCS
        0x4802F800, 0, 0x03E00008, 0, // mfc2 v0,LZCR; nop; jr ra; nop
    };
    gen_gte_random(r);
    memcpy((void*)(uintptr_t)LZCR_CODE, code, sizeof(code));
    t->args[0] = t->index < 5 ? edges[t->index] : rng_u32(r);
    snprintf(t->desc, sizeof(t->desc), "LZCS=%08X", t->args[0]);
}
static uint32_t nat_lzcr(const Trial* t) { return dt_fixture_lzcr(t->args[0], t->index % 3); }
static uint32_t mut_lzcr(const Trial* t) {
    uint32_t result = nat_lzcr(t);
    if (t->index & 1) {
        return result ^ 1;
    }
    // A correct return must still fail when native LZCS differs.
    GteNativeLoadLzcs(t->args[0] ^ 1);
    return result;
}

#include "submar_cases.inc"
#include "calling_cases.inc"
#include "condor_frame_cases.inc"
#include "menu_cases.inc"
#include "reward_menu_cases.inc"
#include "deadsef_cases.inc"
#include "magic_calling_cases.inc"
#include "magic2_calling_cases.inc"
#include "condor_input_cases.inc"

// ---- the table ----

#define B "battle"
const Case g_cases[] = {
    {"func_800A32C8", "func_800A32C8", "submar", 0x800A32C8U, 155, 0x27BDFFD8U, CMP_GTE, 0, gen_submar_orientation, NULL, NULL, nat_32c8,
     "Orientation with recorded normalizer and arctangent calls", NULL, 0, 0, submar_32c8_stubs, 2},
    {"func_800A96C8", "func_800A96C8", "submar", 0x800A96C8U, 147, 0x27BDFFD8U, CMP_GTE, 1, gen_submar_orientation, NULL, NULL, nat_96c8,
     "Orientation with recorded normalizer and arctangent calls", NULL, 0, 0, submar_96c8_stubs, 2},

    {"func_800A36F4", "func_800A36F4", "submar", 0x800A36F4U, 794, 0x27BDFFF0U, CMP_GTE, 0, gen_36f4, NULL, NULL, nat_36f4,
     "Twelve submarines: steering, motion, sinking, waypoints, targeting, shots and state timers"},

    {"native:LZCR", "native:LZCR", "main", LZCR_CODE, 7, 0, CMP_RET | CMP_GTE, 0,
     gen_lzcr, NULL, NULL, nat_lzcr, "Native leading sign count and retained LZCS"},
    {"mutant:LZCR", "mutant", "main", LZCR_CODE, 7, 0, CMP_RET | CMP_GTE | MUTANT, 0,
     gen_lzcr, NULL, NULL, mut_lzcr, "Wrong leading sign count"},
    {"func_801B7574", "func_801B7574", "tifa", 0x801B7574U, 621, 0x3C028006U, CMP_GTE, 0,
     gen_tifa, NULL, NULL, nat_tifa, "Tifa impacts and sparks with seeded callees", NULL, 0, 0,
     tifa_stubs, sizeof(tifa_stubs) / sizeof(tifa_stubs[0])},
    {"func_801B41C0", "func_801B41C0", "phoenix", 0x801B41C0U, 391, 0x27BDFFD0U, CMP_GTE, 0,
     gen_phoenix, NULL, NULL, nat_phoenix, "Phoenix timeline with seeded callees", NULL, 0, 0,
     phoenix_stubs, sizeof(phoenix_stubs) / sizeof(phoenix_stubs[0])},
    {"func_800A832C", "func_800A832C", "submar", 0x800A832CU, 390, 0x27BDFFD0U, CMP_GTE, 0, gen_832c, NULL, NULL, nat_832c,
     "Motion, floor, ceiling, pickups and timers; real rotation callee", NULL, 0x800A8124U, 0x800A832CU, submar_832c_stubs, 1},
    {"func_800A8124", "func_800A8124", "submar", 0x800A8124U, 130, 0x84820000U, CMP_GTE, 0, gen_8124, NULL, NULL, nat_8124,
     "Euler rotation; all GTE registers and output bytes"},
    {"BattleModelFlipR12R22R32", "BattleModelFlipR12R22R32", B, 0x800D3474U, 21, 0x48420000U, CMP_GTE, 0, gen_flip,
     NULL, NULL, nat_flip12, NULL},
    {"BattleModelFlipR13R23R33", "BattleModelFlipR13R23R33", B, 0x800D34C8U, 22, 0x48420800U, CMP_GTE, 0, gen_flip,
     NULL, NULL, nat_flip13, NULL},
    {"BattleModelFlipR11R21R31", "BattleModelFlipR11R21R31", B, 0x800D3418U, 23, 0x48420000U, CMP_GTE, 0, gen_flip,
     NULL, NULL, nat_flip11, "compiled code with a guarded body: the control case"},
    {"func_800D32B4", "func_800D32B4", B, 0x800D32B4U, 40, 0x00081400U, CMP_RET | CMP_GTE, 3, gen_clip, setup_t0,
     res_exit_at, nat_800D32B4, "result: 1 for the `jr $at` exit"},
    {"func_800D8304", "func_800D8304", B, 0x800D8304U, 40, 0x00081400U, CMP_RET | CMP_GTE, 3, gen_clip, setup_t0,
     res_exit_at, nat_800D8304, "result: 1 for the `jr $at` exit"},
    {"func_800D3354", "func_800D3354", B, 0x800D3354U, 49, 0x00081400U, CMP_RET | CMP_GTE, 4, gen_clip, setup_t0,
     res_exit_at, nat_800D3354, "result: 1 for the `jr $at` exit"},
    {"func_800D83A4", "func_800D83A4", B, 0x800D83A4U, 49, 0x00081400U, CMP_RET | CMP_GTE, 4, gen_clip, setup_t0,
     res_exit_at, nat_800D83A4, "result: 1 for the `jr $at` exit"},
    {"func_8001C3CC", "func_8001C3CC", "main", 0x8001C3CCU, 26, 0x2CC20010U, CMP_GTE, 0, gen_copy, NULL, NULL, nat_copy,
     "aligned buffers that do not overlap"},
    {"func_8001C3CC:overlap", "func_8001C3CC", "main", 0x8001C3CCU, 26, 0x2CC20010U, CMP_GTE, 1, gen_copy, NULL, NULL,
     nat_copy, "aligned buffers less than 16 bytes apart"},
    {"func_8001C3CC:unaligned", "func_8001C3CC", "main", 0x8001C3CCU, 26, 0x2CC20010U, CMP_GTE, 2, gen_copy, NULL, NULL,
     nat_copy, "buffers at any byte address"},
    {"func_800A3534", "func_800A3534", "submar", 0x800A3534U, 48, 0x04810002U, CMP_RET | CMP_GTE, 0, gen_atan, NULL,
     NULL, nat_atan, NULL},
    {"func_800A35F4", "func_800A35F4", "submar", 0x800A35F4U, 64, 0x00804021U, CMP_RET | CMP_GTE, 0, gen_vn, NULL, NULL,
     nat_vn, NULL},
    {"func_800A35F4:nogte", "func_800A35F4", "submar", 0x800A35F4U, 64, 0x00804021U, CMP_RET, 0, gen_vn, NULL, NULL,
     nat_vn, "GTE registers left out of the comparison"},
    {"func_800A35F4:ctrl", "func_800A35F4", "submar", 0x800A35F4U, 64, 0x00804021U, CMP_RET | CMP_GTE_CTRL, 0, gen_vn,
     NULL, NULL, nat_vn, "GTE control registers only"},

    {"func_800A9914", "func_800A9914", "submar", 0x800A9914U, 48, 0x04810002U, CMP_RET | CMP_GTE, 0, gen_atan, NULL,
     NULL, nat_atan_copy, "second copy of func_800A3534; the body calls it"},
    {"func_800A99D4", "func_800A99D4", "submar", 0x800A99D4U, 64, 0x00804021U, CMP_RET | CMP_GTE, 0, gen_vn, NULL, NULL,
     nat_vn_copy, "second copy of func_800A35F4; the body calls it"},
    {"func_800A99D4:nogte", "func_800A99D4", "submar", 0x800A99D4U, 64, 0x00804021U, CMP_RET, 0, gen_vn, NULL, NULL,
     nat_vn_copy, "GTE registers left out of the comparison"},
    {"func_800A99D4:ctrl", "func_800A99D4", "submar", 0x800A99D4U, 64, 0x00804021U, CMP_RET | CMP_GTE_CTRL, 0, gen_vn,
     NULL, NULL, nat_vn_copy, "GTE control registers only"},
    {"func_800A9FD0", "func_800A9FD0", "submar", 0x800A9FD0U, 108, 0x00804021U, CMP_GTE, 0, gen_9fd0, NULL, NULL,
     nat_9fd0, NULL},
    {"func_800A9FD0:nogte", "func_800A9FD0", "submar", 0x800A9FD0U, 108, 0x00804021U, 0, 0, gen_9fd0, NULL, NULL,
     nat_9fd0, "GTE registers left out of the comparison"},
    {"func_800A9FD0:ctrl", "func_800A9FD0", "submar", 0x800A9FD0U, 108, 0x00804021U, CMP_GTE_CTRL, 0, gen_9fd0, NULL,
     NULL, nat_9fd0, "GTE control registers only"},
    {"func_800D1530", "func_800D1530", B, 0x800D1530U, 1026, 0x00000000U, CMP_GTE, 0, gen_gte_only, NULL, NULL,
     nat_nops, "1024 nops"},
    {"func_800BCA78", "func_800BCA78", "world", 0x800BCA78U, 45, 0x3C0F1F80U, CMP_GTE, 0, gen_bca78, NULL, NULL,
     nat_bca78, "nearDepth >= 0"},
    {"func_800BCA78:negative", "func_800BCA78", "world", 0x800BCA78U, 45, 0x3C0F1F80U, CMP_GTE, 1, gen_bca78, NULL,
     NULL, nat_bca78, "nearDepth < 0: the first pass reads $t6 before it is set"},
    {"func_800BCB2C", "func_800BCB2C", "world", 0x800BCB2CU, 47, 0x3C081F80U, CMP_GTE, 0, gen_bcb2c, NULL, NULL,
     nat_bcb2c, NULL},
    // 150 instructions and the 3 of func_800BD124 (return 0), which it reaches by branch
    {"func_800BCECC", "func_800BCECC", "world", 0x800BCECCU, 153, 0x8C8A0000U, CMP_RET | CMP_GTE, 0, gen_bcecc, NULL,
     NULL, nat_bcecc, NULL},
    {"func_800BCECC:nogte", "func_800BCECC", "world", 0x800BCECCU, 153, 0x8C8A0000U, CMP_RET, 0, gen_bcecc, NULL, NULL,
     nat_bcecc, "GTE registers left out of the comparison"},
    {"func_800BCECC:ctrl", "func_800BCECC", "world", 0x800BCECCU, 153, 0x8C8A0000U, CMP_RET | CMP_GTE_CTRL, 0,
     gen_bcecc, NULL, NULL, nat_bcecc, "GTE control registers only"},

    {"BattleEffectSpriteAdd", "BattleEffectSpriteAdd", B, 0x800D6260U, 77, 0x8C880000U, CMP_GTE, 0, gen_sprite, NULL,
     NULL, nat_sprite, "one POLY_FT4, compared in the two packet layouts", check_sprite},

    {"func_800D4D90", "func_800D4D90", B, 0x800D4D90U, 134, 0x94980008U, CMP_GTE, 0, gen_sprite_parts, NULL, NULL,
     nat_sprite_parts, "POLY_FT4 per quad, compared in the two packet layouts", check_sprite_parts},

    {"func_800BCBE8", "func_800BCBE8", "world", 0x800BCBE8U, 185, 0x24A5FFF4U, CMP_GTE, 0, gen_bcbe8, NULL, NULL,
     nat_bcbe8, "POLY_GT3 per triangle, compared in the two packet layouts", check_bcbe8},

    // calls func_800D8304 and func_800D83A4 (the clip tests), which run in the interpreter
    {"func_800D7D3C", "func_800D7D3C", B, 0x800D7D3CU, 370, 0xAFB0FFFCU, CMP_GTE, 0, gen_model_tex, NULL, NULL,
     nat_model_tex, "POLY_FT3 and POLY_FT4, walked by length; the clip tests run as callees", check_model_tex,
     0x800D8304U, 0x800D8468U},
    // calls the three flips and two clip tests (0x800D32B4 to 0x800D3520), which run in the interpreter
    {"func_800D29D4", "func_800D29D4", B, 0x800D29D4U, 568, 0xAFB0FFFCU, CMP_GTE, 1, gen_model_tex, NULL, NULL,
     nat_model_all, "four polygon runs, walked by length; the flips and clip tests run as callees", check_model_tex,
     0x800D32B4U, 0x800D3520U},

    {"FieldModelAnimCalcMtrxs", "FieldModelAnimCalcMtrxs", "field", 0x800AEE24U, 562, 0x27BDFF90U, CMP_GTE, 0,
     gen_bones, NULL, NULL, nat_bones, NULL},
    {"FieldModelAnimCalcMtrxs:nogte", "FieldModelAnimCalcMtrxs", "field", 0x800AEE24U, 562, 0x27BDFF90U, 0, 0,
     gen_bones, NULL, NULL, nat_bones, "GTE registers left out of the comparison"},
    {"FieldModelAnimCalcMtrxs:ctrl", "FieldModelAnimCalcMtrxs", "field", 0x800AEE24U, 562, 0x27BDFF90U, CMP_GTE_CTRL, 0,
     gen_bones, NULL, NULL, nat_bones, "GTE control registers only"},
    {"func_800AF11C", "func_800AF11C", "chocobo", 0x800AF11CU, 562, 0x27BDFF90U, CMP_GTE, 0, gen_bones, NULL, NULL,
     nat_bones_chocobo, "copy of FieldModelAnimCalcMtrxs"},
    {"func_800AF11C:ctrl", "func_800AF11C", "chocobo", 0x800AF11CU, 562, 0x27BDFF90U, CMP_GTE_CTRL, 0, gen_bones, NULL,
     NULL, nat_bones_chocobo, "GTE control registers only"},
    {"func_800B1E98", "func_800B1E98", "highway", 0x800B1E98U, 562, 0x27BDFF90U, CMP_GTE, 0, gen_bones, NULL, NULL,
     nat_bones_highway, "copy of FieldModelAnimCalcMtrxs"},
    {"func_800B1E98:ctrl", "func_800B1E98", "highway", 0x800B1E98U, 562, 0x27BDFF90U, CMP_GTE_CTRL, 0, gen_bones, NULL,
     NULL, nat_bones_highway, "GTE control registers only"},
    {"WmCalculateBoneMatrixes", "WmCalculateBoneMatrixes", "world", 0x800C1490U, 562, 0x27BDFF90U, CMP_GTE, 0,
     gen_bones, NULL, NULL, nat_bones_world, "copy of FieldModelAnimCalcMtrxs"},
    {"WmCalculateBoneMatrixes:ctrl", "WmCalculateBoneMatrixes", "world", 0x800C1490U, 562, 0x27BDFF90U, CMP_GTE_CTRL, 0,
     gen_bones, NULL, NULL, nat_bones_world, "GTE control registers only"},

    {"mutant:flip-column", "mutant", B, 0x800D3474U, 21, 0x48420000U, CMP_GTE | MUTANT, 0, gen_flip, NULL, NULL,
     mut_flip13_for_12, "R12R22R32 original against the R13R23R33 body: GTE control"},
    {"mutant:gte-data", "mutant", B, 0x800D3418U, 23, 0x48420000U, CMP_GTE | MUTANT, 0, gen_flip, NULL, NULL,
     mut_flip11_touch_gte, "R11R21R31 body that also flips bit 0 of VXY0: GTE data"},
    {"mutant:clip-exit", "mutant", B, 0x800D32B4U, 40, 0x00081400U, CMP_RET | CMP_GTE | MUTANT, 3, gen_clip, setup_t0,
     res_exit_at, mut_clip_inverted, "the inverted result: return value"},
    {"mutant:copy-short", "mutant", "main", 0x8001C3CCU, 26, 0x2CC20010U, CMP_GTE | MUTANT, 0, gen_copy, NULL, NULL,
     mut_copy_short, "one byte short: RAM"},
    {"mutant:atan-args", "mutant", "submar", 0x800A3534U, 48, 0x04810002U, CMP_RET | CMP_GTE | MUTANT, 0, gen_atan,
     NULL, NULL, mut_atan_swapped, "x and y swapped: return value"},
    {"mutant:packet", "mutant", B, 0x800D6260U, 77, 0x8C880000U, CMP_GTE | MUTANT, 0, gen_sprite, NULL, NULL,
     mut_sprite_byte, "one packet byte changed: the packet compare", check_sprite},
    {"mutant:gt3-nothing", "mutant", "world", 0x800BCBE8U, 185, 0x24A5FFF4U, MUTANT, 0, gen_bcbe8, NULL, NULL,
     mut_bcbe8_nothing, "a body that does nothing: the packet compare", check_bcbe8},
    {"mutant:scratchpad", "mutant", "submar", 0x800A35F4U, 64, 0x00804021U, CMP_RET | MUTANT, 0, gen_vn, NULL, NULL,
     mut_vn_scratchpad, "a stray scratchpad write: scratchpad"},
    {"func_80015668", "func_80015668", "main", 0x80015668U, 210, 0x27BDFFF8U, CMP_RET | CMP_GTE, 0,
     gen_result_exp, setup_result_exp, NULL, nat_result_exp, "experience bars, all party slots and level boundaries"},
    {"KawaiGradientColor", "KawaiGradientColor", "field", 0x800B8CF0U, 903, 0x27BDFF90U, CMP_GTE, 0,
     gen_kawai, NULL, NULL, nat_kawai_gradient, "eight polygon types, both packet buffers, nonzero gradient range", check_kawai},
    {"KawaiSetColorToPartPktsBelowLvl", "KawaiSetColorToPartPktsBelowLvl", "field", 0x800B2F40U, 1587, 0x27BDFF50U, CMP_GTE, 1,
     gen_kawai, NULL, NULL, nat_kawai_below, "eight polygon types, all eight flag combinations", check_kawai},
    {"mutant:kawai-packet", "mutant", "field", 0x800B8CF0U, 903, 0x27BDFF90U, CMP_GTE | MUTANT, 0,
     gen_kawai, NULL, NULL, mut_kawai_packet, "one native field packet payload byte changed", check_kawai},
    {"mutant:kawai-tag", "mutant", "field", 0x800B8CF0U, 903, 0x27BDFF90U, CMP_GTE | MUTANT, 0,
     gen_kawai, NULL, NULL, mut_kawai_tag, "one native field packet link changed", check_kawai},
    {"calls:control", "calls:control", "main", CALL_FIXTURE_CODE, 29, 0, CMP_RET | CMP_GTE, 0,
     gen_call_fixture, NULL, NULL, nat_call_fixture, "same-file redirect, six arguments, two seeded returns",
     NULL, 0, 0, fixture_stubs, 1},
    {"mutant:call-argument", "mutant", "main", CALL_FIXTURE_CODE, 29, 0, CMP_RET | CMP_GTE | MUTANT, 0,
     gen_call_fixture, NULL, NULL, mut_call_argument, "wrong argument to a stubbed callee", NULL, 0, 0, fixture_stubs, 1},
    {"mutant:call-skip", "mutant", "main", CALL_FIXTURE_CODE, 29, 0, CMP_RET | CMP_GTE | MUTANT, 0,
     gen_call_fixture, NULL, NULL, mut_call_skip, "one skipped call", NULL, 0, 0, fixture_stubs, 1},
    {"func_801B4B98", "func_801B4B98", "satan", 0x801B4B98U, 244, 0x3C028006U, CMP_GTE, 0,
     gen_satan, NULL, NULL, nat_satan, "beam spawns, seeded matrix/vector calls", NULL, 0, 0,
     satan_stubs, 5, normalize_satan_call},
    {"func_801B0240", "func_801B0240", "nanntoka", 0x801B0240U, 343, 0x27BDFFB8U, CMP_GTE, 0,
     gen_nanntoka, NULL, NULL, nat_nanntoka, "840 particles and 15 offsets, full 15-bit rand stream", NULL, 0, 0,
     nanntoka_stubs, 4, normalize_nanntoka_call},
    {"func_801B0270", "func_801B0270", "lgirl", 0x801B0270U, 345, 0x27BDFF58U, CMP_GTE, 0,
     gen_lgirl, NULL, NULL, nat_lgirl, "sprite trails, seeded matrices and queue headers", NULL, 0, 0,
     lgirl_stubs, 10, normalize_lgirl_call},
    {"func_800A46E4", "func_800A46E4", "condor", 0x800A46E4U, 274, 0x27BDFFB0U, CMP_RET | CMP_GTE, 0,
     gen_condor, NULL, NULL, nat_condor, "scroll tiles, AddPrim recorded", check_condor, 0, 0,
     condor_stubs, 1, normalize_condor_call},
    {"func_800B9668", "func_800B9668", "condor", 0x800B9668U, 1127, 0x27BDFF40U, CMP_GTE, 0,
     gen_cf, NULL, NULL, nat_cf, "frame rendering, translated sprite runs and draw buffers", check_cf, 0, 0,
     cf_stubs, sizeof(cf_stubs) / sizeof(cf_stubs[0]), normalize_cf},
    {"func_800A9B20", "func_800A9B20", "condor", 0x800A9B20U, 1703, 0x27BDFFB0U, CMP_RET | CMP_GTE, 0,
     gen_ci, NULL, NULL, nat_ci, "input frame, seeded hit tests and movement", check_cf, 0, 0,
     ci_stubs, sizeof(ci_stubs) / sizeof(ci_stubs[0]), normalize_ci},
    {"mutant:condor-payload", "mutant", "condor", 0x800B9668U, 1127, 0x27BDFF40U, CMP_GTE | MUTANT, 0,
     gen_cf, NULL, NULL, mutant_cf_payload, "one sprite payload byte changed", check_cf, 0, 0,
     cf_stubs, sizeof(cf_stubs) / sizeof(cf_stubs[0]), normalize_cf},
    {"mutant:condor-link", "mutant", "condor", 0x800B9668U, 1127, 0x27BDFF40U, CMP_GTE | MUTANT, 0,
     gen_cf, NULL, NULL, mutant_cf_link, "one ordering-table pointer changed", check_cf, 0, 0,
     cf_stubs, sizeof(cf_stubs) / sizeof(cf_stubs[0]), normalize_cf},
    {"func_801B05E8", "func_801B05E8", "hmoon", 0x801B05E8U, 179, 0x27BDFFA0U, CMP_GTE, 0,
     gen_hmoon, NULL, NULL, nat_hmoon, "255 wave packets, rsin and RotAverage4 recorded", check_hmoon, 0, 0,
     hmoon_stubs, 2, normalize_hmoon_call},
    {"func_801D0490", "func_801D0490", "mgicmenu", 0x801D0490U, 2342, 0x3C02801DU, CMP_GTE, 0,
     gen_magic_menu, NULL, NULL, nat_magic_menu, "magic menu, drawing and healing calls recorded", NULL, 0, 0,
     magic_menu_stubs, sizeof(magic_menu_stubs)/sizeof(magic_menu_stubs[0]), normalize_magic_menu},
    {"func_801B0060", "func_801B0060", "deadsef", 0x801B0060U, 865, 0x27BDFF98U, CMP_GTE, 0,
     gen_deadsef, setup_deadsef, NULL, nat_deadsef, "all four polygon runs, depth cue enabled", check_deadsef},
    {"func_801B0060:no-depth-cue", "func_801B0060", "deadsef", 0x801B0060U, 865, 0x27BDFF98U, CMP_GTE, 1,
     gen_deadsef, setup_deadsef, NULL, nat_deadsef, "unset FT3 colour initialized to zero", check_deadsef},
    {"func_80021F58", "func_80021F58", "main", 0x80021F58U, 769, 0x93820096U, CMP_GTE, 0,
     gen_reward_menu, setup_result_exp, NULL, nat_reward_menu, "reward menu, drawing calls recorded", NULL, 0, 0,
     reward_menu_stubs, sizeof(reward_menu_stubs)/sizeof(reward_menu_stubs[0]), normalize_reward_menu},
};
const int g_ncases = sizeof(g_cases) / sizeof(g_cases[0]);
