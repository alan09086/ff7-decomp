#ifndef MINI_GTE_H
#define MINI_GTE_H
// Native build only: what the native C of the hand-written GTE routines of
// jet (src/pc/mini_jet.c) and highway (src/pc/mini_highway.c) shares. The two
// overlays draw their models with the same routine. Include it after the
// overlay's private header (JetTriangle is in src/mini/jet/jet_model.h).
#include <psyz/gte.h>

#define GTE_VXY0 0
#define GTE_VZ0 1
#define GTE_RGBC 6
#define GTE_OTZ 7
#define GTE_IR0 8
#define GTE_SXY0 12
#define GTE_SXY1 13
#define GTE_SXY2 14
#define GTE_RGB2 22
#define GTE_MAC0 24

// lwc2 of one SVECTOR into V<n>
static inline void MiniGteLoadV(s32 n, const SVECTOR* v) {
    Psyz_GteDataWrite(GTE_VXY0 + n * 2, ((const u32*)v)[0]);
    Psyz_GteDataWrite(GTE_VZ0 + n * 2, ((const u32*)v)[1]);
}

// One depth-cued, gouraud triangle. It returns the next free primitive, or
// the same one when the triangle faces away or its depth is outside 1 to max.
static inline POLY_G3* MiniGteDrawG3(JetTriangle* tri, POLY_G3* prim, OT_TYPE* ot, s32 shift, s32 max) {
    u32 ir0v0;
    u32 ir0v1;
    s32 otz;

    MiniGteLoadV(0, &tri->v0);
    gte_rtps();
    ir0v0 = Psyz_GteDataRead(GTE_IR0);
    MiniGteLoadV(0, &tri->v1);
    gte_rtps();
    ir0v1 = Psyz_GteDataRead(GTE_IR0);
    MiniGteLoadV(0, &tri->v2);
    gte_rtps();
    gte_nclip();
    if ((s32)Psyz_GteDataRead(GTE_MAC0) < 0) {
        return prim;
    }
    gte_avsz3();
    otz = (u32)Psyz_GteDataRead(GTE_OTZ) >> shift;
    if (otz <= 0 || otz > max) {
        return prim;
    }
    *(u32*)&prim->x0 = Psyz_GteDataRead(GTE_SXY0);
    *(u32*)&prim->x1 = Psyz_GteDataRead(GTE_SXY1);
    *(u32*)&prim->x2 = Psyz_GteDataRead(GTE_SXY2);
    // each vertex colour is depth-cued with the IR0 of its own RTPS
    Psyz_GteDataWrite(GTE_RGBC, *(u32*)&tri->c2);
    gte_dpcs();
    *(u32*)&prim->r2 = Psyz_GteDataRead(GTE_RGB2);
    Psyz_GteDataWrite(GTE_IR0, ir0v1);
    Psyz_GteDataWrite(GTE_RGBC, *(u32*)&tri->c1);
    gte_dpcs();
    *(u32*)&prim->r1 = Psyz_GteDataRead(GTE_RGB2);
    Psyz_GteDataWrite(GTE_IR0, ir0v0);
    Psyz_GteDataWrite(GTE_RGBC, *(u32*)&tri->c0);
    gte_dpcs();
    // the code byte comes with the colour: c0 carries it
    *(u32*)&prim->r0 = Psyz_GteDataRead(GTE_RGB2);
    setlen(prim, 6);
    addPrim(&ot[otz], prim);
    return prim + 1;
}

#endif
