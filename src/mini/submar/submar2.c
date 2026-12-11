//! PSYQ=3.3 CC1=2.7.2 FORCE_ADDR=true
// The sea-floor triangles, split from submar.c at func_800ACA40. In the retail
// .rodata the jump tables of func_800ACA40 follow the one of submar.c with no
// padding. One object aligns each function's jump tables to 8 bytes, so these
// functions are a second object (SUBALIGN(4) places its .rodata at 0x7C).
#include <game.h>
#include <psxsdk/inline_c.h>

// The PS1 links a primitive into an ordering-table entry by hand: the length
// in the top byte of its tag word, and 24-bit links. Natively an entry and a
// tag are two words each, and the links are full pointers.
#ifdef PLATFORM_PSYZ
#define SUBMAR_ADD_PRIM(entry, prim, len) (setlen(prim, len), addPrim(entry, prim))
#endif

// A corner of a sea-floor triangle: the point and its colour.
typedef struct {
    /* 0x0 */ SVECTOR pos;
    /* 0x8 */ u32 color;
} SubmarVertex; // size 0xC

// The scratchpad while the sea floor is drawn.
typedef struct {
    /* 0x000 */ u8 unk0[0xC];
    /* 0x00C */ u32 code; // the code of a POLY_G3 as the top byte of a colour word
    /* 0x010 */ u8 unk10[0x30];
    /* 0x040 */ u_long* ot;
    /* 0x044 */ POLY_G3* prim; // the next free primitive
    /* 0x048 */ s32 unk48;
    /* 0x04C */ s32 otz;
    /* 0x050 */ u8 unk50[0x18];
    /* 0x068 */ s32 nearZ;
    /* 0x06C */ u8 unk6C[0x188];
    /* 0x1F4 */ s32 clip; // one bit per corner that is nearer than nearZ
    /* 0x1F8 */ s32 z[3];
    /* 0x204 */ u32 unk204; // the clip ratio, kept over rtpt (which writes IR0)
    /* 0x208 */ u8 unk208[4];
    /* 0x20C */ u32 unk20C; // the colours of the two clipped corners, from dpcs
    /* 0x210 */ u32 unk210;
    /* 0x214 */ u32 unk214;
} SubmarDrawWork;

void func_800ACCA8(SubmarVertex* a, SubmarVertex* b, SubmarVertex* c);

// Draws one triangle of the sea floor. A triangle with one or two corners nearer than nearZ goes
// to func_800ACF6C or func_800ACCA8, with the corners turned so that the odd one comes first.
void func_800ACA40(SubmarVertex* a, SubmarVertex* b, SubmarVertex* c) {
    SubmarDrawWork* work;
    POLY_G3* prim;
    POLY_G3* poly;
    u_long* ot;
    s32 flag;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 nearZ;
    s32 clip;
    s32 otz;
    s32 opz;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    u32 color;
    u32 colorB;

    gte_ldv3(a, b, c);
    work = (SubmarDrawWork*)0x1F800000;
    gte_rtpt_b();
    prim = work->prim;
    color = work->code | a->color;
    colorB = b->color;
    *(u32*)&prim->r0 = color;
    color = c->color;
    *(u32*)&prim->r1 = colorB;
    *(u32*)&prim->r2 = color;
    gte_stFLAG(flag);
    gte_stSZ1(z0);
    gte_stSZ2(z1);
    gte_stSZ3(z2);
    gte_nclip_b();
    if (flag < 0 && (flag & 0x7FF9EFFF)) {
        return;
    }
    nearZ = work->nearZ;
    clip = z0 < nearZ;
    if (z1 < nearZ) {
        clip |= 2;
    }
    if (z2 < nearZ) {
        clip |= 4;
    }
    if (clip == 7) {
        return;
    }
    otz = z0;
    if (z0 < z1) {
        otz = z1;
    }
    if (otz < z2) {
        otz = z2;
    }
    otz >>= 2;
    work->otz = otz;
    if (otz >= 0x600) {
        return;
    }
    work->clip = clip;
    switch (clip) {
    case 0:
        break;
    case 7:
        return;
    case 3:
    case 4:
        work->z[0] = z2;
        work->z[1] = z0;
        work->z[2] = z1;
        break;
    case 2:
    case 5:
        work->z[0] = z1;
        work->z[1] = z2;
        work->z[2] = z0;
        break;
    case 1:
    case 6:
        // A do { } while (0) wrapper. It gives the target's register order.
        do {
            work->z[0] = z0;
            work->z[1] = z1;
            work->z[2] = z2;
        } while (0);
        break;
    }
    gte_readMAC0(opz);
    if (opz <= 0) {
        return;
    }
    switch (work->clip) {
    case 0:
        poly = work->prim;
        gte_stSXY0(xy0);
        gte_stSXY1(xy1);
        gte_stSXY2(xy2);
        *(s32*)&poly->x0 = xy0;
        *(s32*)&poly->x1 = xy1;
        *(s32*)&poly->x2 = xy2;
        ot = OT_ENTRY(work->ot, work->otz);
#ifdef PLATFORM_PSYZ
        SUBMAR_ADD_PRIM(ot, poly, 6);
#else
        *(u32*)poly = ((*ot << 8) >> 8) | 0x06000000;
        *ot = ((u32)poly << 8) >> 8;
#endif
        poly++;
        work->prim = poly;
        break;
    case 1:
        func_800ACF6C(a, b, c);
        break;
    case 2:
        func_800ACF6C(b, c, a);
        break;
    case 3:
        func_800ACCA8(c, a, b);
        break;
    case 4:
        func_800ACF6C(c, a, b);
        break;
    case 5:
        func_800ACCA8(b, c, a);
        break;
    case 6:
        func_800ACCA8(a, b, c);
        break;
    case 7:
        break;
    }
}

// The colour word of a SubmarVertex to RGBC, through $13.
#ifdef PLATFORM_PSYZ
#define gte_ldrgb_vertex(r0) Psyz_GteDataWrite(6, ((u32*)(r0))[2])
#define gte_stIR123(r0, r1, r2) ((r0) = Psyz_GteDataRead(9), (r1) = Psyz_GteDataRead(10), (r2) = Psyz_GteDataRead(11))
#else
#define gte_ldrgb_vertex(r0)                                                                                           \
    __asm__ volatile(                                                                                                  \
        "lw	$13, 8( %0 );"                                                                                             \
        "nop;"                                                                                                         \
        "mtc2	$13, $6"                                                                                                 \
        :                                                                                                              \
        : "r"(r0)                                                                                                      \
        : "$13")

// IR1, IR2 and IR3 to three registers.
#define gte_stIR123(r0, r1, r2)                                                                                        \
    __asm__ volatile("mfc2	%0, $9;"                                                                                    \
                     "mfc2	%1, $10;"                                                                                   \
                     "mfc2	%2, $11"                                                                                    \
                     : "=r"(r0), "=r"(r1), "=r"(r2))
#endif

// Clips a sea-floor triangle whose corner a is behind the near plane and b and c are not: b and c
// move to the near plane along their edges to a, with their colours depth-cued by the same ratio.
void func_800ACCA8(SubmarVertex* a, SubmarVertex* b, SubmarVertex* c) {
    SubmarDrawWork* work = (SubmarDrawWork*)0x1F800000;
    POLY_G3* poly;
    u_long* ot;
    s32 z0;
    s32 num;
    u32 ratio;
    u32 x;
    u32 y;
    u32 z;
    u32 colorB;
    s32 xy1;
    s32 xy2;

    z0 = work->z[0];
    num = (z0 - work->nearZ) << 12;
    ratio = num / (z0 - work->z[1]);
    if (ratio > 0x1000) {
        return;
    }
    gte_lddp(ratio);
    x = b->pos.vx;
    y = b->pos.vy;
    z = b->pos.vz;
    x -= a->pos.vx;
    y -= a->pos.vy;
    z -= a->pos.vz;
    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_gpf12();
    gte_stIR123(x, y, z);
    x += a->pos.vx;
    y += a->pos.vy;
    z += a->pos.vz;
    x = (y << 16) | (x & 0xFFFF);
    gte_ldVXY1(x);
    gte_ldVZ1(z);
    colorB = b->color;
    x = (colorB & 0xFF) << 4;
    y = (colorB >> 4) & 0xFF0;
    z = (colorB >> 12) & 0xFF0;
    gte_ldfcdir(x, y, z);
    gte_ldrgb_vertex(a);
    gte_dpcs();
    gte_stRGB2(colorB);
    ratio = num / (z0 - work->z[2]);
    work->unk20C = colorB;
    if (ratio > 0x1000) {
        return;
    }
    gte_lddp(ratio);
    x = c->pos.vx;
    y = c->pos.vy;
    z = c->pos.vz;
    x -= a->pos.vx;
    y -= a->pos.vy;
    z -= a->pos.vz;
    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_gpf12();
    gte_stIR123(x, y, z);
    x += a->pos.vx;
    y += a->pos.vy;
    z += a->pos.vz;
    x = (y << 16) | (x & 0xFFFF);
    gte_ldVXY2(x);
    gte_ldVZ2(z);
    z = c->color;
    x = (z & 0xFF) << 4;
    y = (z >> 4) & 0xFF0;
    z = (z >> 12) & 0xFF0;
    gte_ldfcdir(x, y, z);
    gte_ldrgb_vertex(a);
    gte_dpcs();
    gte_ldv0(a);
    gte_readRGB2(z);
    work->unk210 = z;
    gte_rtpt_b();
    poly = work->prim;
    y = work->code | a->color;
    *(u32*)&poly->r0 = y;
    *(u32*)&poly->r1 = colorB;
    *(u32*)&poly->r2 = z;
    gte_stSXY0(y);
    gte_stSXY1(xy1);
    gte_stSXY2(xy2);
    *(s32*)&poly->x0 = y;
    *(s32*)&poly->x1 = xy1;
    *(s32*)&poly->x2 = xy2;
    ot = OT_ENTRY(work->ot, work->otz);
#ifdef PLATFORM_PSYZ
    SUBMAR_ADD_PRIM(ot, poly, 6);
#else
    *(u32*)poly = ((*ot << 8) >> 8) | 0x06000000;
    *ot = ((u32)poly << 8) >> 8;
#endif
    poly++;
    work->prim = poly;
}

// Clips a sea-floor triangle whose corner a is nearer than nearZ and b and c are not: the edges
// a-b and a-c meet the near plane at two points, and two POLY_G3 cover the rest, with the colour
// of each new point depth-cued from its corner by the same ratio.
void func_800ACF6C(SubmarVertex* a, SubmarVertex* b, SubmarVertex* c) {
    SubmarDrawWork* work = (SubmarDrawWork*)0x1F800000;
    POLY_G3* poly;
    u_long* ot;
    s32 num;
    u32 ratio;
    u32 ratio2;
    u32 dp;
    u32 x;
    u32 y;
    u32 z;
    u32 x2;
    u32 y2;
    u32 z2;
    s32 xy0;
    u32 color;
    u32 rgb;
    u32 colorB;
    s32 xy1;
    s32 xy2;

    num = (work->z[1] - work->nearZ) << 12;
    ratio = num / (work->z[1] - work->z[0]);
    if (ratio > 0x1000) {
        return;
    }
    gte_lddp(ratio);
    work->unk204 = ratio;
    x = a->pos.vx;
    y = a->pos.vy;
    z = a->pos.vz;
    x -= b->pos.vx;
    y -= b->pos.vy;
    z -= b->pos.vz;
    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_gpf12();
    gte_ldv1(b);
    gte_ldv2(c);
    gte_stIR123(x, y, z);
    x += b->pos.vx;
    y += b->pos.vy;
    z += b->pos.vz;
    x = (x & 0xFFFF) | (y << 16);
    gte_ldVXY0(x);
    gte_ldVZ0(z);
    gte_rtpt();
    poly = work->prim;
    color = a->color;
    gte_ldRFC((color & 0xFF) << 4);
    gte_ldGFC((color >> 4) & 0xFF0);
    color >>= 12;
    gte_ldBFC(color & 0xFF0);
    gte_stSXY0(xy0);
    gte_stSXY1(xy1);
    gte_stSXY2(xy2);
    *(s32*)&poly->x0 = xy0;
    *(s32*)&poly->x1 = xy1;
    *(s32*)&poly->x2 = xy2;
    colorB = b->color;
    gte_ldRGBC(colorB);
    *(u32*)&poly->r1 = colorB;
    dp = work->unk204;
    gte_lddp(dp);
    gte_dpcs();
    *(u32*)&poly->r2 = c->color;
    gte_stRGB2(rgb);
    work->unk214 = rgb;
    *(u32*)&poly->r0 = work->code | ((rgb << 8) >> 8);
    ot = OT_ENTRY(work->ot, work->otz);
#ifdef PLATFORM_PSYZ
    SUBMAR_ADD_PRIM(ot, poly, 6);
#else
    *(u32*)poly = ((*ot << 8) >> 8) | 0x06000000;
    *ot = ((u32)poly << 8) >> 8;
#endif
    poly++;
    work->prim = poly;

    num = (work->z[2] - work->nearZ) << 12;
    ratio2 = num / (work->z[2] - work->z[0]);
    if (ratio2 > 0x1000) {
        return;
    }
    gte_lddp(ratio2);
    work->unk204 = ratio2;
    x2 = a->pos.vx;
    y2 = a->pos.vy;
    z2 = a->pos.vz;
    x2 -= c->pos.vx;
    y2 -= c->pos.vy;
    z2 -= c->pos.vz;
    gte_ldIR1(x2);
    gte_ldIR2(y2);
    gte_ldIR3(z2);
    gte_gpf12();
    gte_stIR123(x2, y2, z2);
    x2 += c->pos.vx;
    y2 += c->pos.vy;
    z2 += c->pos.vz;
    x2 = (x2 & 0xFFFF) | (y2 << 16);
    gte_ldVXY2(x2);
    gte_ldVZ2(z2);
    gte_ldv1(c);
    gte_rtpt();
    color = a->color;
    gte_ldRFC((color & 0xFF) << 4);
    gte_ldGFC((color >> 4) & 0xFF0);
    color >>= 12;
    gte_ldBFC(color & 0xFF0);
    gte_stSXY0(xy0);
    gte_stSXY1(xy1);
    gte_stSXY2(xy2);
    *(s32*)&poly->x0 = xy0;
    *(s32*)&poly->x1 = xy1;
    *(s32*)&poly->x2 = xy2;
    color = c->color;
    gte_ldRGBC(color);
    *(u32*)&poly->r1 = color;
    dp = work->unk204;
    gte_lddp(dp);
    gte_dpcs();
    color = work->unk214;
    color = (color << 8) >> 8;
    *(u32*)&poly->r0 = work->code | color;
    gte_readRGB2(color);
    *(u32*)&poly->r2 = color;
    ot = OT_ENTRY(work->ot, work->otz);
#ifdef PLATFORM_PSYZ
    SUBMAR_ADD_PRIM(ot, poly, 6);
#else
    *(u32*)poly = ((*ot << 8) >> 8) | 0x06000000;
    *ot = ((u32)poly << 8) >> 8;
#endif
    work->prim = poly + 1;
}
