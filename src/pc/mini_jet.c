// Native build only: the hand-written GTE routines of the jet minigame
// (src/mini/jet/jet_gte.s), which the PS1 build assembles into the overlay's
// .data. They stay assembly there; here each one follows its instructions with
// the PSY-Z GTE, register by register, and writes the primitives through their
// members, since a native primitive tag is 4 bytes larger.
#include "mini/jet.h"
#include "../mini/jet/jet_private.h"
#include "mini_gte.h"

void JetProject3Points(SVECTOR* points, u_long* screen) {
    MiniGteLoadV(0, &points[0]);
    MiniGteLoadV(1, &points[1]);
    MiniGteLoadV(2, &points[2]);
    gte_rtpt();
    screen[0] = Psyz_GteDataRead(GTE_SXY0);
    screen[1] = Psyz_GteDataRead(GTE_SXY1);
    screen[2] = Psyz_GteDataRead(GTE_SXY2);
}

// Five points: the second RTPT stores two of its three results.
void JetProject6Points(SVECTOR* points, u_long* screen) {
    JetProject3Points(points, screen);
    MiniGteLoadV(0, &points[3]);
    MiniGteLoadV(1, &points[4]);
    MiniGteLoadV(2, &points[5]);
    gte_rtpt();
    screen[3] = Psyz_GteDataRead(GTE_SXY0);
    screen[4] = Psyz_GteDataRead(GTE_SXY1);
}

static void* JetDrawModel(JetModelDrawArgs* args, s32 shift) {
    JetTriangle* tri = args->tris;
    POLY_G3* prim = args->prim;
    s32 n = args->model->triCount;

    // the PS1 loop tests the count after the first triangle
    do {
        prim = MiniGteDrawG3(tri, prim, args->ot, shift, 0x1000);
        tri++;
    } while (--n != 0);
    return prim;
}

void* JetDrawModelTris(JetModelDrawArgs* args) { return JetDrawModel(args, 0); }

// The same with the depth divided by 16: the UI models sit in front of the scene.
void* JetDrawModelTrisUI(JetModelDrawArgs* args) { return JetDrawModel(args, 4); }

POLY_G3* JetDrawTriangle(JetTriangle* arg0, POLY_G3* arg1, OT_TYPE* arg2, JetTriangle* arg3) {
    return MiniGteDrawG3(arg0, arg1, arg2, 0, 0xFA0);
}

// One quad of the track: left[0], right[1] and left[8], then right[9] for the
// fourth corner, textured and depth-cued grey.
POLY_FT4* JetDrawTrackQuad(SVECTOR* arg0, POLY_FT4* arg1, OT_TYPE* arg2, SVECTOR* arg3) {
    s32 otz;

    MiniGteLoadV(0, &arg0[0]);
    MiniGteLoadV(1, &arg3[1]);
    MiniGteLoadV(2, &arg0[8]);
    gte_rtpt();
    gte_avsz3();
    otz = Psyz_GteDataRead(GTE_OTZ);
    if (otz <= 0 || otz > 0xFA0) {
        return arg1;
    }
    *(u32*)&arg1->x0 = Psyz_GteDataRead(GTE_SXY0);
    *(u32*)&arg1->x1 = Psyz_GteDataRead(GTE_SXY1);
    *(u32*)&arg1->x2 = Psyz_GteDataRead(GTE_SXY2);
    MiniGteLoadV(0, &arg3[9]);
    gte_rtps();
    *(u32*)&arg1->x3 = Psyz_GteDataRead(GTE_SXY2);
    Psyz_GteDataWrite(GTE_RGBC, 0x808080);
    gte_dpcs();
    *(u32*)&arg1->r0 = Psyz_GteDataRead(GTE_RGB2);
    arg1->code = 0x2C;
    *(u32*)&arg1->u0 = 0x78010000;
    *(u32*)&arg1->u1 = 0x2C001F;
    *(u32*)&arg1->u2 = 0x1F00;
    *(u32*)&arg1->u3 = 0x1F1F;
    setlen(arg1, 9);
    addPrim(&arg2[otz], arg1);
    return arg1 + 1;
}
