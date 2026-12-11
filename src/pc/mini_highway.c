// Native build only: the hand-written GTE routines of the highway minigame
// that its C calls (asm/us/mini/highway/highway_gte.s, which config/us.yaml
// keeps as an asm segment). Each one follows its instructions with the PSY-Z
// GTE and writes the primitives through their members, since a native
// primitive tag is 4 bytes larger.
#include "mini/highway.h"
#include "../mini/highway/highway_private.h"
#include "mini_gte.h"

// The model triangles, depth-cued: the same routine as jet's JetDrawModelTris.
POLY_G3* func_800B3BFC(JetModelDrawArgs* args) {
    JetTriangle* tri = args->tris;
    POLY_G3* prim = args->prim;
    s32 n = args->model->triCount;

    do {
        prim = MiniGteDrawG3(tri, prim, args->ot, 0, 0x1000);
        tri++;
    } while (--n != 0);
    return prim;
}

// The model triangles that face the camera, with their colours as they are,
// all on the first ordering-table entry.
POLY_G3* func_800B3D28(JetModelDrawArgs* args) {
    JetTriangle* tri = args->tris;
    POLY_G3* prim = args->prim;
    s32 n = args->model->triCount;

    do {
        MiniGteLoadV(0, &tri->v0);
        gte_rtps();
        MiniGteLoadV(0, &tri->v1);
        gte_rtps();
        MiniGteLoadV(0, &tri->v2);
        gte_rtps();
        gte_nclip();
        if ((s32)Psyz_GteDataRead(GTE_MAC0) >= 0) {
            *(u32*)&prim->x0 = Psyz_GteDataRead(GTE_SXY0);
            *(u32*)&prim->x1 = Psyz_GteDataRead(GTE_SXY1);
            *(u32*)&prim->x2 = Psyz_GteDataRead(GTE_SXY2);
            *(u32*)&prim->r2 = *(u32*)&tri->c2;
            *(u32*)&prim->r1 = *(u32*)&tri->c1;
            *(u32*)&prim->r0 = *(u32*)&tri->c0;
            setlen(prim, 6);
            addPrim(args->ot, prim);
            prim++;
        }
        tri++;
    } while (--n != 0);
    return prim;
}

// One textured, semi-transparent triangle of a quad record: three corners,
// then the words of its texture coordinates, page and palette (0x1C to 0x24).
// It returns the next free primitive, or the same one when the triangle faces
// away (or, with depth, when its depth is 0 or less).
static POLY_FT3* HighwayDrawQuadTri(JetQuad* quad, POLY_FT3* prim, OT_TYPE* ot, s32 depth) {
    u32* words = (u32*)quad;
    s32 otz;

    MiniGteLoadV(0, (SVECTOR*)&words[0]);
    MiniGteLoadV(1, (SVECTOR*)&words[2]);
    MiniGteLoadV(2, (SVECTOR*)&words[4]);
    gte_rtpt();
    gte_nclip();
    if ((s32)Psyz_GteDataRead(GTE_MAC0) < 0) {
        return prim;
    }
    gte_avsz3();
    otz = 0;
    if (depth) {
        otz = Psyz_GteDataRead(GTE_OTZ);
        if (otz <= 0) {
            return prim;
        }
    }
    *(u32*)&prim->x0 = Psyz_GteDataRead(GTE_SXY0);
    *(u32*)&prim->x1 = Psyz_GteDataRead(GTE_SXY1);
    *(u32*)&prim->x2 = Psyz_GteDataRead(GTE_SXY2);
    *(u32*)&prim->r0 = 0x26808080;
    *(u32*)&prim->u0 = words[7];
    *(u32*)&prim->u1 = words[8];
    *(u32*)&prim->u2 = words[9];
    setlen(prim, 7);
    addPrim(&ot[otz], prim);
    return prim + 1;
}

POLY_FT3* func_800B3EC0(JetQuad* quad, POLY_FT3* prim, OT_TYPE* ot) { return HighwayDrawQuadTri(quad, prim, ot, 0); }

POLY_FT3* func_800B404C(JetQuad* quad, POLY_FT3* prim, OT_TYPE* ot) { return HighwayDrawQuadTri(quad, prim, ot, 1); }

// csqrt of main's Psy-Q code (asm/us/main/psxsdk/libgte/cor_05.s): the square
// root of a 20.12 number by hyperbolic CORDIC, step for step. csqrt_1 takes
// the input scaled into its range and runs steps 1 to 6, step 4 twice.
static s32 PsyqCsqrtSteps(s32 a) {
    s32 x[7];
    s32 y[7];
    s32 x3;
    s32 j;

    x[0] = a + 0x5D50AD;
    y[0] = a - 0x5D50AD;
    for (j = 1; j < 7; j++) {
        if (j == 4) {
            x3 = x[3];
            if (y[3] >= 0) {
                x[3] = x3 - (y[3] >> 4);
                y[3] = y[3] - (x3 >> 4);
            } else {
                x[3] = x3 + (y[3] >> 4);
                y[3] = y[3] + (x3 >> 4);
            }
        }
        if (y[j - 1] >= 0) {
            x[j] = x[j - 1] - (y[j - 1] >> j);
            y[j] = y[j - 1] - (x[j - 1] >> j);
        } else {
            x[j] = x[j - 1] + (y[j - 1] >> j);
            y[j] = y[j - 1] + (x[j - 1] >> j);
        }
    }
    return x[6];
}

long PsyqCsqrt(long a) {
    s32 value = a;
    s32 shift;

    if (value == 0) {
        return 0;
    }
    // Lzc: the count of leading bits equal to the sign bit, from the GTE
    Psyz_GteDataWrite(30, value);
    shift = 8 - (s32)Psyz_GteDataRead(31);
    if (shift >= 0) {
        shift >>= 1;
        value >>= shift * 2;
    } else {
        shift = (shift >> 1) + 1;
        value = (u32)value << -(shift * 2);
    }
    shift -= 6;
    if (shift >= 0) {
        return (u32)PsyqCsqrtSteps(value) << shift;
    }
    return PsyqCsqrtSteps(value) >> -shift;
}
