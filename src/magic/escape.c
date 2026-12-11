//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct EscapePoint {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} EscapePoint;

// One corner of the grid: where that corner currently sits on screen, plus the
// distance from the screen centre to it, sampled once on the 8-pixel lattice
// and reused every frame as the phase of the ripple.
typedef struct EscapeCell {
    /* 0x0 */ EscapePoint Pos;
    /* 0x4 */ s32 Dist;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
} EscapeCell;

// One tile of the shattered screen: the two POLY_FT4s it is drawn with (one
// per frame buffer), the four grid corners it spans, and its own position,
// velocity, rotation and spin.
typedef struct EscapeTile {
    /* 0x00 */ POLY_FT4 prim[2];
    /* 0x50 */ EscapeCell* Corner[4];
    /* 0x60 */ SVECTOR Pos;
    /* 0x68 */ SVECTOR Vel;
    /* 0x70 */ SVECTOR Rot;
    /* 0x78 */ SVECTOR RotVel;
} EscapeTile;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ u8 unk04[0x1C];
} EscapeEffectSlot; // size:0x20

extern u8 D_800F8380;
extern EscapeEffectSlot g_BattleEffectSlots[];

extern s32 D_801B0EB8;
extern s32 D_801B0EBC;
extern VECTOR D_801B0EC0;
extern EscapeCell D_801B0ED4[22][41];
extern EscapeTile D_801B391C[840];
extern POLY_F4 D_801CDD1C[2];

void func_801B0E60(void);

static void func_801B0000(void) { func_801B0E60(); }

void func_801B0020(void) {
    RECT src;
    RECT dst;

    src.x = g_cDb->disp.disp.x;
    dst.x = src.x + 0xA0;
    src.y = dst.y = g_cDb->disp.disp.y;
    src.w = dst.w = 0xA0;
    src.h = dst.h = 0xA8;
    MoveImage(&src, 0x300, 0);
    MoveImage(&dst, 0x280, 0x100);
    DrawSync(0);
}

void func_801B009C(void) {
    s32 row;
    s32 col;
    s32 n;
    s32 x;
    s32 y;
    s32 vx;
    s32 vy;
    s32 rowY;
    s16 spinX;
    s16 spinY;
    s16 spinZ;

    for (row = 0; row < 10; row++) {
        g_BattleModels[row].specialFlags = (g_BattleModels[row].specialFlags & 0x7F) | 2;
    }

    for (row = 0; row < 22; row++) {
        for (col = 0; col < 41; col++) {
            x = col * 8 - 0xA0;
            y = row * 8 - 0x78;
            D_801B0ED4[row][col].Dist = SquareRoot0(x * x + y * y);
        }
    }

    n = 0;

    for (row = 0; row < 21; row++) {
        rowY = row - 16;
        for (col = 0; col < 40; col++) {
            vx = (col - 21) * 2;
            D_801B391C[n].Rot.vx = D_801B391C[n].Rot.vy = D_801B391C[n].Rot.vz = 0;
            spinX = (rand() & 0x3FF) - 0x200;
            D_801B391C[n].RotVel.vx = spinX;
            spinY = (rand() & 0x3FF) - 0x200;
            D_801B391C[n].RotVel.vy = spinY;
            spinZ = (rand() & 0x3FF) - 0x200;
            D_801B391C[n].RotVel.vz = spinZ;

            D_801B391C[n].Pos.vx = D_801B391C[n].Pos.vy = D_801B391C[n].Pos.vz = 0;
            D_801B391C[n].Vel.vx = vx + (rand() & 3);
            vy = rowY * 2;
            D_801B391C[n].Vel.vy = vy + (rand() & 3);
            D_801B391C[n].Vel.vz = rand() | 0xFF80;

            SetPolyFT4(&D_801B391C[n].prim[0]);
            setRGB0(&D_801B391C[n].prim[0], 0x80, 0x80, 0x80);
            SetPolyFT4(&D_801B391C[n].prim[1]);
            setRGB0(&D_801B391C[n].prim[1], 0x80, 0x80, 0x80);

            if (col < 20) {
                D_801B391C[n].prim[0].u0 = D_801B391C[n].prim[1].u0 = D_801B391C[n].prim[0].u2 =
                    D_801B391C[n].prim[1].u2 = col * 8;
                D_801B391C[n].prim[0].u1 = D_801B391C[n].prim[1].u1 = D_801B391C[n].prim[0].u3 =
                    D_801B391C[n].prim[1].u3 = col * 8 + 8;
                D_801B391C[n].prim[0].tpage = GetTPage(2, 0, 0x300, 0);
                D_801B391C[n].prim[1].tpage = GetTPage(2, 0, 0x300, 0);
            } else {
                D_801B391C[n].prim[0].u0 = D_801B391C[n].prim[1].u0 = D_801B391C[n].prim[0].u2 =
                    D_801B391C[n].prim[1].u2 = (col - 20) * 8;
                D_801B391C[n].prim[0].u1 = D_801B391C[n].prim[1].u1 = D_801B391C[n].prim[0].u3 =
                    D_801B391C[n].prim[1].u3 = (col - 20) * 8 + 8;
                D_801B391C[n].prim[0].tpage = GetTPage(2, 0, 0x280, 0x100);
                D_801B391C[n].prim[1].tpage = GetTPage(2, 0, 0x280, 0x100);
            }

            D_801B391C[n].prim[0].v0 = D_801B391C[n].prim[1].v0 = D_801B391C[n].prim[0].v1 = D_801B391C[n].prim[1].v1 =
                row * 8;
            D_801B391C[n].prim[0].v2 = D_801B391C[n].prim[1].v2 = D_801B391C[n].prim[0].v3 = D_801B391C[n].prim[1].v3 =
                row * 8 + 8;

            D_801B391C[n].Corner[0] = &D_801B0ED4[row][col];
            D_801B391C[n].Corner[1] = &D_801B0ED4[row][col + 1];
            D_801B391C[n].Corner[2] = &D_801B0ED4[row + 1][col];
            D_801B391C[n].Corner[3] = &D_801B0ED4[row + 1][col + 1];

            if (n != 0) {
                CatPrim(&D_801B391C[n - 1].prim[0], &D_801B391C[n].prim[0]);
                CatPrim(&D_801B391C[n - 1].prim[1], &D_801B391C[n].prim[1]);
            }

            n++;
        }
    }

    SetPolyF4(&D_801CDD1C[0]);
    setRGB0(&D_801CDD1C[0], 0, 0, 0);
    setXYWH(&D_801CDD1C[0], 0, 0, 0x140, 0xA6);
    SetPolyF4(&D_801CDD1C[1]);
    setRGB0(&D_801CDD1C[1], 0, 0, 0);
    setXYWH(&D_801CDD1C[1], 0, 0, 0x140, 0xA6);
}

void func_801B063C(void) {
    // Scratchpad: the tile's four corners, then their centre in the fifth
    // slot's vx/vy, then the matrix it is drawn with.
    SVECTOR* corner = (SVECTOR*)0x1F800000;
    MATRIX* m = (MATRIX*)0x1F800028;
    EscapeEffectSlot* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    POLY_FT4* prim;
    s32 frame = effect->AnimationFrame;
    s32 row;
    s32 col;
    s32 x;
    s32 y;
    s32 wave;
    s32 h;
    long p;
    long flag;

    if (frame < 30) {
        D_801B0EBC += 0x18;

        for (row = 0; row < 22; row++) {
            for (col = 0; col < 41; col++) {
                x = col * 8 - 0xA0;
                y = row * 8 - 0x78;
                wave = rsin(D_801B0ED4[row][col].Dist * 100 - frame * 500);
                wave = ((wave * D_801B0EBC) >> 12) + 0x1000;
                wave += D_801B0EBC;
                D_801B0ED4[row][col].Pos.x = ((x * wave) >> 12) + 0xA0;
                D_801B0ED4[row][col].Pos.y = ((y * wave) >> 12) + 0x78;
            }
        }

        for (row = 0; row < 840; row++) {
            *(EscapePoint*)&D_801B391C[row].prim[D_801B0EB8].x0 = D_801B391C[row].Corner[0]->Pos;
            *(EscapePoint*)&D_801B391C[row].prim[D_801B0EB8].x1 = D_801B391C[row].Corner[1]->Pos;
            *(EscapePoint*)&D_801B391C[row].prim[D_801B0EB8].x2 = D_801B391C[row].Corner[2]->Pos;
            *(EscapePoint*)&D_801B391C[row].prim[D_801B0EB8].x3 = D_801B391C[row].Corner[3]->Pos;
        }

    } else {
        frame -= 30;

        if (frame < 30) {
            h = ReadGeomScreen() * 4;

            for (row = 0; row < 840; row++) {
                corner[0].vx = D_801B391C[row].Corner[0]->Pos.x - 0xA0;
                corner[0].vy = D_801B391C[row].Corner[0]->Pos.y - 0x78;
                corner[0].vz = 0;
                corner[1].vx = D_801B391C[row].Corner[1]->Pos.x - 0xA0;
                corner[1].vy = D_801B391C[row].Corner[1]->Pos.y - 0x78;
                corner[1].vz = 0;
                corner[2].vx = D_801B391C[row].Corner[2]->Pos.x - 0xA0;
                corner[2].vy = D_801B391C[row].Corner[2]->Pos.y - 0x78;
                corner[2].vz = 0;
                corner[3].vx = D_801B391C[row].Corner[3]->Pos.x - 0xA0;
                corner[3].vy = D_801B391C[row].Corner[3]->Pos.y - 0x78;
                corner[3].vz = 0;

                corner[4].vx = (corner[0].vx + corner[1].vx + corner[2].vx + corner[3].vx) >> 2;
                corner[4].vy = (corner[0].vy + corner[1].vy + corner[2].vy + corner[3].vy) >> 2;

                corner[0].vx -= corner[4].vx;
                corner[0].vy -= corner[4].vy;
                corner[1].vx -= corner[4].vx;
                corner[1].vy -= corner[4].vy;
                corner[2].vx -= corner[4].vx;
                corner[2].vy -= corner[4].vy;
                corner[3].vx -= corner[4].vx;
                corner[3].vy -= corner[4].vy;

                D_801B391C[row].Pos.vx += D_801B391C[row].Vel.vx;
                D_801B391C[row].Pos.vy += D_801B391C[row].Vel.vy;
                D_801B391C[row].Pos.vz += D_801B391C[row].Vel.vz;
                D_801B391C[row].Vel.vz -= D_801B391C[row].Vel.vz >> 4;
                D_801B391C[row].Vel.vy += 4;

                RotMatrixYXZ(&D_801B391C[row].Rot, m);
                ScaleMatrix(m, &D_801B0EC0);

                m->t[0] = corner[4].vx * 4 + D_801B391C[row].Pos.vx;
                m->t[1] = corner[4].vy * 4 + D_801B391C[row].Pos.vy;
                m->t[2] = h + D_801B391C[row].Pos.vz;

                SetRotMatrix(m);
                SetTransMatrix(m);
                prim = &D_801B391C[row].prim[D_801B0EB8];
                RotTransPers4(&corner[0], &corner[1], &corner[2], &corner[3], (long*)&prim->x0, (long*)&prim->x1,
                              (long*)&prim->x2, (long*)&prim->x3, &p, &flag);

                D_801B391C[row].Rot.vx += D_801B391C[row].RotVel.vx;
                D_801B391C[row].Rot.vy += D_801B391C[row].RotVel.vy;
                D_801B391C[row].Rot.vz += D_801B391C[row].RotVel.vz;
            }

        } else {
            frame -= 30;

            if (frame >= 5) {
                effect->StartFrame = -1;
                return;
            }

            D_801B0EB8 ^= 1;
            effect->AnimationFrame++;
            return;
        }
    }

    AddPrims(&g_cDb->unk4080[1], &D_801B391C[0].prim[D_801B0EB8], &D_801B391C[839].prim[D_801B0EB8]);

    D_801B0EB8 ^= 1;
    effect->AnimationFrame++;
}

void func_801B0E00(void) {
    EscapeEffectSlot* slot;
    s32 i;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_800F8380 |= 7;
    for (i = 0; i < 10; i++) {
        g_BattleModels[i].specialFlags |= 2;
    }
    slot->StartFrame = -1;
}

void func_801B0020(void);
void func_801B009C(void);
void func_801B063C(void);
void func_801B0E00(void);

void func_801B0E60(void) {
    func_801B009C();
    func_801B0020();
    BattleEffectRegister(func_801B063C);
    BattleEffectRegister(func_801B0E00);
    BattleAkaoCommand(0x20, 0x40, 0x5D);
}
