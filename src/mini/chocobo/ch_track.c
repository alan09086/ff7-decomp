//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
#include <game.h>
#include <libgte.h>
#include <psxsdk/inline_c.h>
#include "chocobo_private.h"

const s32 D_800A0030 = 0x20000;

// The SDK's inline_c.h has these two; the tree's copy of it does not.
#ifndef gte_stsz3c
#define gte_stsz3c(r0) __asm__ volatile("swc2 $17, 0(%0);swc2 $18, 4(%0);swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#endif
#ifndef gte_stsz4c
#define gte_stsz4c(r0)                                                                                                 \
    __asm__ volatile("swc2 $16, 0(%0);swc2 $17, 4(%0);swc2 $18, 8(%0);swc2 $19, 12(%0)" : : "r"(r0) : "memory")
#endif

// The colour word of a Gouraud vertex, built in a register: the last byte is
// the primitive's padding and is never written.
typedef struct {
    u32 rg : 16;
    u32 b : 8;
    u32 pad : 8;
} ChocoboTrackColor;

// The second colour of a primitive is stored as a word: a struct store lets the
// scheduler move the tag load of addPrim above it.
typedef union {
    ChocoboTrackColor f;
    u32 word;
} ChocoboTrackColorWord;

// A screen position as the GTE stores it, kept in a register.
typedef union {
    u32 word;
    DVECTOR xy;
} ChocoboTrackXY;

// A Gouraud triangle of the track. The pads hold the other two colours:
// red and green of vertex 1, the blue of vertices 1 and 2, red and green of 2.
typedef struct ChocoboTrackG3 {
    /* 0x00 */ SVECTOR v[3];
    /* 0x18 */ u32 rgbc; // colour of vertex 0 and the primitive code
} ChocoboTrackG3;        // size:0x1C

// A Gouraud quad of the track. Red and green of vertex 1 are in the pad of
// v[2], its blue in the high byte of the pad of v[1]; red and green of vertex
// 2 are in the pad of v[3], its blue in the last byte of rgb3.
typedef struct ChocoboTrackG4 {
    /* 0x00 */ SVECTOR v[4];
    /* 0x20 */ ChocoboTrackColor rgb3;
    /* 0x24 */ u32 rgbc; // colour of vertex 0 and the primitive code
} ChocoboTrackG4;        // size:0x28

// A textured sprite that stands on the track, drawn as a quad facing the camera.
typedef struct ChocoboTrackSprite {
    /* 0x00 */ s16 vx;
    /* 0x02 */ s16 vy;
    /* 0x04 */ s16 vz;
    /* 0x06 */ u16 clut;
    /* 0x08 */ u16 tpage;
    /* 0x0A */ s16 size;
    /* 0x0C */ s16 height;
    /* 0x0E */ u16 uv1;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u16 uv0;
    /* 0x14 */ u16 uv2;
} ChocoboTrackSprite; // size:0x16

void ChocoboDrawTrackTris(void) {
    ChocoboTri* tri;
    POLY_G3* p;
    OT_TYPE* ot;
    s32 flag;
    VECTOR unused;
    s32 opz;
    GpuBuffer** gfx;
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < D_800F5084->nTris; i++) {
        gfx = &D_800F5074;
        tri = &D_800F5084->tris[i];
        gte_ldv3c(tri->v);
        gte_rtpt();
        p = &(*gfx)->polys[n];
        *(u32*)&p->r0 = tri->rgb[0];
        setPolyG3(p);
        gte_readflg(flag);
        if (flag < 0) {
            continue;
        }
        gte_nclip();
        *(u32*)&p->r1 = tri->rgb[1];
        *(u32*)&p->r2 = tri->rgb[2];
        gte_stopz(&opz);
        if (opz < 0) {
            continue;
        }
        if (n > 0xF8) {
            return;
        }
        gte_stsxy3_g3(p);
        ot = &(*gfx)->ot2[1];
        addPrim(ot, p);
        n++;
    }
}

void ChocoboDrawTrackSegments(void) {
    s32 count;
    s32 start;
    s32 end;

    count = D_800F5084->count;
    start = (D_800B7598 + count) % count;
    end = (D_800F507C + count) % count;
    D_800F5034 = 0;
    if (end < start) {
        func_800A2BD4(0, end);
        func_800A2BD4(start, count);
    } else {
        func_800A2BD4(start, end);
    }
}

static inline s32 ChocoboDrawTrackG3(s32 i, s32 n, s32 cull) {
    ChocoboTrackG3* src = &D_800F5084->tris3[i];
    POLY_G3* p;
    ChocoboTrackColorWord c;
    s32 flag;
    s32 opz;
    s32 sz[4];
    s32 z1;
    s32 z2;
    s32 z;

    gte_ldv3c(src->v);
    gte_rtpt();
    c.f.rg = src->v[0].pad;
    c.f.b = src->v[1].pad;
    p = (POLY_G3*)&D_800F5074->prims[n];
    *(ChocoboTrackColor*)&p->r1 = c.f;
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_nclip();
    *(u32*)&p->r0 = src->rgbc;
    gte_stopz(&opz);
    if (cull && opz <= 0) {
        return 0;
    }
    gte_stsz3c(sz);
    setlen(p, 6);
    gte_stsxy3_g3(p);
    z = sz[0];
    z1 = sz[1];
    z2 = sz[2];
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    z /= 4;
    // Dead store builds the first colour again before the second.
    c.f.rg = src->v[0].pad;
    c.f.b = src->v[1].pad;
    c.f.rg = src->v[2].pad;
    c.f.b = src->v[1].pad >> 8;
    *(u32*)&p->r2 = c.word;
    addPrim(&D_800F5074->ot[z], p);
    return 1;
}

static inline s32 ChocoboDrawTrackG4(s32 i, s32 n, s32 cull) {
    ChocoboTrackG4* src = &D_800F5084->quads[i];
    POLY_G4* p;
    ChocoboTrackColorWord c;
    s32 flag;
    s32 opz;
    s32 sz[4];
    s32 z1;
    s32 z2;
    s32 z3;
    s32 z;

    gte_ldv3c(src->v);
    gte_rtpt();
    p = (POLY_G4*)&D_800F5074->prims[n];
    *(u32*)&p->r0 = src->rgbc;
    setlen(p, 8);
    gte_nop();
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_nclip();
    *(ChocoboTrackColor*)&p->r3 = src->rgb3;
    gte_stopz(&opz);
    if (cull && opz < 0) {
        return 0;
    }
    gte_stsxy3_g3(p);
    gte_ldv0(&src->v[3]);
    gte_rtps();
    c.f.b = src->v[1].pad >> 8;
    c.f.rg = src->v[2].pad;
    *(ChocoboTrackColor*)&p->r1 = c.f;
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_stsxy(&p->x3);
    gte_stsz4c(sz);
    z = sz[0];
    z1 = sz[1];
    z2 = sz[2];
    z3 = sz[3];
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    z /= 4;
    c.f.rg = src->v[3].pad;
    c.f.b = src->rgb3.pad;
    *(u32*)&p->r2 = c.word;
    addPrim(&D_800F5074->ot[z], p);
    return 1;
}

static inline s32 ChocoboDrawTrackSprite(ChocoboTrackSprite* src, s32 n) {
    ChocoboTrackSprite s;
    POLY_FT4* p;
    s32 flag;
    s32 z;
    ChocoboTrackXY sxy;
    ChocoboTrackXY top;
    ChocoboTrackXY right;
    s32 size;

    s = *src;
    gte_ldv0(&s);
    gte_rtps();
    p = &D_800F5074->prims[n];
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_stszotz(&z);
    if (z > 4000) {
        return 0;
    }
    gte_stsxy(&sxy);
    if (sxy.xy.vx < -20 || sxy.xy.vy < -20 || sxy.xy.vx > 350 || sxy.xy.vy > 270) {
        return 0;
    }
    size = s.size * 270 / z;
    sxy.xy.vx -= size / 2;
    right.xy.vx = sxy.xy.vx + size;
    p->x0 = sxy.xy.vx;
    p->y0 = sxy.xy.vy;
    p->x1 = right.xy.vx;
    p->y1 = sxy.xy.vy;
    p->x2 = sxy.xy.vx;
    p->x3 = right.xy.vx;
    s.vy -= s.height * 4;
    gte_ldv0(&s);
    gte_rtps();
    *(u16*)&p->u0 = s.uv0;
    *(u16*)&p->u1 = s.uv1;
    gte_stsxy(&top);
    p->y2 = p->y3 = top.xy.vy;
    *(u16*)&p->u2 = s.uv2;
    *(u16*)&p->u3 = s.uv3;
    *(u32*)&p->r0 = 0x2E808080;
    p->clut = s.clut;
    p->tpage = s.tpage;
    setlen(p, 9);
    addPrim(&D_800F5074->ot[z], p);
    return 1;
}

void func_800A2BD4(s32 start, s32 end) {
    u32* list;
    s32 count;
    s32 n;
    s32 cull;
    u32 word;

    count = end - start;
    n = D_800F5034;
    list = &D_800F5084->prims[D_800F5084->segPrims[start]];
    for (; (word = *list) != -1;) {
        if (word & 0x80000000) {
            if (--count < 0) {
                break;
            }
            start++;
            cull = D_800B7500[start].unk13 & 0x80;
        }
        switch ((u8)(word >> 16)) {
        case 0:
            n += ChocoboDrawTrackG3((s16)word, n, cull);
            break;
        case 1:
            n += ChocoboDrawTrackG4((s16)word, n, cull);
            break;
        case 0x21:
            n += ChocoboDrawTrackSprite(&D_800F5084->sprites[(s16)word], n);
            break;
        }
        list++;
        if (n >= 0x9BF) {
            break;
        }
    }
    D_800F5034 = n;
}
