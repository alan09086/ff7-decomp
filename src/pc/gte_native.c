#include <psxsdk/inline_c.h>
#include <psxsdk/inline_o.h>

// GTE loads that <psxsdk/inline_c.h> or <psxsdk/inline_o.h> has and PSY-Z does not. Each one is the macro of the PS1
// branch, written on the PSY-Z register interface.

// LZCS retains the source word; LZCR counts its leading sign bits (psx-spx).
static unsigned int g_lzcs;

void GteNativeLoadLzcs(unsigned int value) { g_lzcs = value; }

unsigned int GteNativeDataRead(unsigned int reg) {
    unsigned int value;
    unsigned int count;

    switch (reg) {
    case 30:
        return g_lzcs;
    case 31:
        value = g_lzcs;
        if (value & 0x80000000U) {
            value = ~value;
        }
        for (count = 0; count < 32 && !(value & 0x80000000U); count++) {
            value <<= 1;
        }
        return count;
    default:
        return Psyz_GteDataRead(reg);
    }
}

// gte_ldcv: lbu of three bytes, then mtc2 into IR1, IR2 and IR3
void GteNativeLdcv(const unsigned char* rgb) {
    Psyz_GteDataWrite(9, rgb[0]);
    Psyz_GteDataWrite(10, rgb[1]);
    Psyz_GteDataWrite(11, rgb[2]);
}

// gte_SetBackColor of this project: ctc2 into RBK, GBK and BBK with no shift
void GteNativeSetBackColorRaw(int rbk, int gbk, int bbk) {
    Psyz_GteCtrlWrite(13, rbk);
    Psyz_GteCtrlWrite(14, gbk);
    Psyz_GteCtrlWrite(15, bbk);
}

// gte_ldsxy3: mtc2 into SXY0, SXY2 and SXY1, in the order of the SDK macro. A write to one of these
// three registers does not push the FIFO.
void GteNativeLdsxy3(unsigned int sxy0, unsigned int sxy1, unsigned int sxy2) {
    Psyz_GteDataWrite(12, sxy0);
    Psyz_GteDataWrite(14, sxy2);
    Psyz_GteDataWrite(13, sxy1);
}

// gte_ldlvl: lwc2 of three words into IR1, IR2 and IR3
void GteNativeLdlvl(const int* vector) {
    Psyz_GteDataWrite(9, vector[0]);
    Psyz_GteDataWrite(10, vector[1]);
    Psyz_GteDataWrite(11, vector[2]);
}

// gte_ldsv: lhu of three halfwords, then mtc2 into IR1, IR2 and IR3
void GteNativeLdsv(const unsigned short* vector) {
    Psyz_GteDataWrite(9, vector[0]);
    Psyz_GteDataWrite(10, vector[1]);
    Psyz_GteDataWrite(11, vector[2]);
}

// gte_ldfcdir: ctc2 into RFC, GFC and BFC with no shift
void GteNativeLdfcdir(int rfc, int gfc, int bfc) {
    Psyz_GteCtrlWrite(21, rfc);
    Psyz_GteCtrlWrite(22, gfc);
    Psyz_GteCtrlWrite(23, bfc);
}

// libgte functions of PSY-Q that PSY-Z does not have. The game passes one
// vector as input and as output, so each result is complete before it is stored.

// ApplyMatrixSV: the rotation of ApplyMatrix, with the result stored as shorts
SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1) {
    VECTOR out;

    ApplyMatrix(m, v0, &out);
    v1->vx = out.vx;
    v1->vy = out.vy;
    v1->vz = out.vz;
    return v1;
}

// ApplyMatrixLV: the same rotation for a long vector, 4.12 fixed point
VECTOR* ApplyMatrixLV(MATRIX* m, VECTOR* v0, VECTOR* v1) {
    long long x = v0->vx;
    long long y = v0->vy;
    long long z = v0->vz;

    v1->vx = (m->m[0][0] * x + m->m[0][1] * y + m->m[0][2] * z) >> 12;
    v1->vy = (m->m[1][0] * x + m->m[1][1] * y + m->m[1][2] * z) >> 12;
    v1->vz = (m->m[2][0] * x + m->m[2][1] * y + m->m[2][2] * z) >> 12;
    return v1;
}

// ReadGeomScreen: cfc2 of H (control register 26)
long ReadGeomScreen(void) { return (long)Psyz_GteCtrlRead(26); }

// RotTransSV: V0 from v0, mvmva RT * V0 + TR (sf=1, lm=0); IR1 and IR2 are
// stored as shorts, IR3 as a word over vz and the pad, FLAG through flag
void RotTransSV(SVECTOR* v0, SVECTOR* v1, int* flag) {
    Psyz_GteDataWrite(0, *(unsigned int*)&v0->vx);
    Psyz_GteDataWrite(1, *(unsigned int*)&v0->vz);
    Psyz_GteCommand(0x0480012);
    v1->vx = (short)Psyz_GteDataRead(9);
    v1->vy = (short)Psyz_GteDataRead(10);
    *(unsigned int*)&v1->vz = Psyz_GteDataRead(11);
    *flag = (int)Psyz_GteCtrlRead(31);
}

// MulMatrix0: m2 = m0 * m1, the rotation part only, through the GTE (sf=1,
// IR saturation); m0 is left in the rotation registers, as the PS1 library
// leaves it
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2) {
    MATRIX r = *m0;
    int i;
    int j;

    MulMatrix(&r, m1);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m2->m[i][j] = r.m[i][j];
        }
    }
    SetRotMatrix(m0);
    return m2;
}

// ReadGeomOffset: cfc2 of OFX and OFY (control registers 24 and 25), whole
// pixels
void ReadGeomOffset(int* x, int* y) {
    *x = (int)Psyz_GteCtrlRead(24) >> 16;
    *y = (int)Psyz_GteCtrlRead(25) >> 16;
}

// ScaleMatrixL: row i of the rotation times v[i], each product shifted right
// by 12 in 32 bits (multu keeps the low word of the product)
MATRIX* ScaleMatrixL(MATRIX* m, VECTOR* v) {
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m->m[i][j] = (short)((int)((unsigned int)m->m[i][j] * (unsigned int)(&v->vx)[i]) >> 12);
        }
    }
    return m;
}

// DpqColor3: RGB0 to RGB2 from v0 to v2, the code byte from v2, IR0 = p;
// dpct (sf=1, lm=0) and the colour FIFO to v3 to v5
void DpqColor3(CVECTOR* v0, CVECTOR* v1, CVECTOR* v2, long p, CVECTOR* v3, CVECTOR* v4, CVECTOR* v5) {
    Psyz_GteDataWrite(20, *(unsigned int*)v0);
    Psyz_GteDataWrite(21, *(unsigned int*)v1);
    Psyz_GteDataWrite(22, *(unsigned int*)v2);
    Psyz_GteDataWrite(6, *(unsigned int*)v2);
    Psyz_GteDataWrite(8, (unsigned int)p);
    Psyz_GteCommand(0x0F8002A);
    *(unsigned int*)v3 = Psyz_GteDataRead(20);
    *(unsigned int*)v4 = Psyz_GteDataRead(21);
    *(unsigned int*)v5 = Psyz_GteDataRead(22);
}

// gteMIMefunc: for n vertices, otp[i] += (dfp[i] * p) >> 12 through gpf
// (sf=1, IR saturation), adds in 32 bits stored as shorts
void gteMIMefunc(SVECTOR* otp, SVECTOR* dfp, long n, long p) {
    long i;

    Psyz_GteDataWrite(8, (unsigned int)p);
    for (i = 0; i < n; i++) {
        Psyz_GteDataWrite(9, (unsigned int)(int)dfp[i].vx);
        Psyz_GteDataWrite(10, (unsigned int)(int)dfp[i].vy);
        Psyz_GteDataWrite(11, (unsigned int)(int)dfp[i].vz);
        Psyz_GteCommand(0x198003D);
        otp[i].vx += (short)Psyz_GteDataRead(9);
        otp[i].vy += (short)Psyz_GteDataRead(10);
        otp[i].vz += (short)Psyz_GteDataRead(11);
    }
}

// LoadAverageShort12: IR = (v0 * p0) >> 12 by gpf, then IR + ((v1 * p1) >> 12)
// by gpl (both sf=1, IR saturation), stored to v2. The library loads some
// halves zero-extended; IR1 to IR3 keep 16 bits, so the value is the same
void LoadAverageShort12(SVECTOR* v0, SVECTOR* v1, long p0, long p1, SVECTOR* v2) {
    Psyz_GteDataWrite(8, (unsigned int)p0);
    Psyz_GteDataWrite(9, (unsigned int)(int)v0->vx);
    Psyz_GteDataWrite(10, (unsigned int)(int)v0->vy);
    Psyz_GteDataWrite(11, (unsigned int)(int)v0->vz);
    Psyz_GteCommand(0x198003D);
    Psyz_GteDataWrite(8, (unsigned int)p1);
    Psyz_GteDataWrite(9, (unsigned int)(int)v1->vx);
    Psyz_GteDataWrite(10, (unsigned int)(int)v1->vy);
    Psyz_GteDataWrite(11, (unsigned int)(int)v1->vz);
    Psyz_GteCommand(0x1A8003E);
    v2->vx = (short)Psyz_GteDataRead(9);
    v2->vy = (short)Psyz_GteDataRead(10);
    *(unsigned int*)&v2->vz = Psyz_GteDataRead(11);
}

// Psy-Q's MulRotMatrix, which PSY-Z declares and lacks (condor calls it):
// m0 = R * m0, one column at a time through MVMVA with the rotation registers
// (sf=1, IR saturation), as the library assembly in libgte/mtx_00.s does. The
// last IR3 lands as a word on m[2][2] and the pad after it, as on the PS1.
MATRIX* MulRotMatrix(MATRIX* m0) {
    int ir[3][3];
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        Psyz_GteDataWrite(0, (unsigned short)m0->m[0][i] | ((unsigned int)m0->m[1][i] << 16));
        Psyz_GteDataWrite(1, (unsigned short)m0->m[2][i]);
        Psyz_GteCommand(0x486012); // mvmva 1, 0, 0, 3, 0
        for (j = 0; j < 3; j++) {
            ir[i][j] = (int)Psyz_GteDataRead(9 + j);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m0->m[j][i] = ir[i][j];
        }
    }
    *(int*)&m0->m[2][2] = ir[2][2];
    return m0;
}

// Psy-Q's SetFogNearFar, which PSY-Z declares and lacks (highway calls it):
// the depth-cue coefficients DQA and DQB for fog from depth a to depth b at the
// projection distance h, as libgte/fog_02.s computes them.
void SetFogNearFar(long a, long b, long h) {
    int d = b - a;
    int dqa;
    int dqb;

    if (d < 100) {
        return;
    }
    dqa = (int)((unsigned int)-a * (unsigned int)b) / d;
    dqb = (b << 12) / d;
    dqa = (dqa << 8) / h;
    if (dqa < -0x8000) {
        dqa = -0x8000;
    }
    if (dqa > 0x7FFF) {
        dqa = 0x7FFF;
    }
    Psyz_GteCtrlWrite(27, dqa);       // SetDQA
    Psyz_GteCtrlWrite(28, dqb << 12); // SetDQB
}
