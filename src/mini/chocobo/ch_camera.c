//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
#include <game.h>
#include <libgte.h>
#include <psxsdk/inline_c.h>
#include "chocobo_private.h"

void ChocoboQueueEvent(s16 id, s16 arg1) {
    if (D_800B7A48 == -1) {
        D_800F5054.type = -1;
        D_800F5028 = arg1;
        D_800F509C = id;
        return;
    }
    D_800B1358 = -1;
    if (id != -1) {
        D_800B753C = arg1;
        D_800F508C = arg1;
        D_800F5054 = D_800F5084->events[id - 1];
    }
}
const VECTOR D_800A0068 = {0, 0x1000, 0, 0};

void ChocoboLookAt(MATRIX* m, SVECTOR* eye, SVECTOR* at) {
    VECTOR dir;
    VECTOR side;
    VECTOR fwd;
    VECTOR up = D_800A0068;

    dir.vx = at->vx - eye->vx;
    dir.vy = at->vy - eye->vy;
    dir.vz = at->vz - eye->vz;
    VectorNormal(&dir, &fwd);
    OuterProduct12(&fwd, &up, &dir);
    VectorNormal(&dir, &side);
    OuterProduct12(&fwd, &side, &dir);
    VectorNormal(&dir, &up);
    m->m[0][0] = side.vx;
    m->m[0][1] = side.vy;
    m->m[0][2] = side.vz;
    m->m[1][0] = up.vx;
    m->m[1][1] = up.vy;
    m->m[1][2] = up.vz;
    m->m[2][0] = fwd.vx;
    m->m[2][1] = fwd.vy;
    m->m[2][2] = fwd.vz;
    ApplyMatrix(m, eye, &dir);
    m->t[0] = -dir.vx;
    m->t[1] = -dir.vy;
    m->t[2] = -dir.vz;
}

void ChocoboUpdateEventSpeed(void) {
    s32 speed;
    s32* pending;

    if (D_800F5054.type == 2) {
        switch (D_800F5054.unk1) {
        case 0:
            speed = 0;
            break;
        case 1:
            speed = D_800B75CC[D_800B753C].speed / 2;
            break;
        case 2:
            speed = D_800B75CC[D_800B753C].speed;
            break;
        case 3:
            speed = D_800B75CC[D_800B753C].speed * 2;
            break;
        }
        pending = &D_800B1358;
        if (*pending) {
            ChocoboSelectRacerAtSegment(D_800B753C, speed, D_800F5054.eye.pad);
            *pending = 0;
        }
    } else {
        ChocoboSelectRacer(D_800B753C);
    }
    if ((D_800F5048 && !D_800B7A48) || (D_800B7A48 && D_800B75CC[0].unk7E)) {
        D_800F5054.type = 10;
        D_800B759C.unk0 = -1;
        D_800B753C = D_800B7594;
    }
}

// How far the camera sits from the player in each view.
typedef struct {
    /* 0x0 */ s16 height;
    /* 0x2 */ s16 lookHeight;
    /* 0x4 */ s16 shift;
} ChocoboCameraView; // size:0x6

extern ChocoboCameraView D_800B135C[];

void ChocoboUpdateCamera(void);

void func_800A7CA4(void) {
    ChocoboUpdateEventSpeed();
    switch (D_800F5054.type) {
    case -1:
    default:
        D_800B7598 = (D_800B75CC[NUM_CHOCOBO].unk0 - 10 + D_800B74FC) % D_800B74FC;
        D_800F507C = (D_800B7598 + D_800B7500[D_800B75CC[NUM_CHOCOBO].unk0].unk12) % D_800B74FC;
        D_800B1348.vy = D_800B135C[D_800F5124].height + D_800B759C.unkC;
        D_800B1348.vx = (D_800B1348.vx + D_800B75CC[NUM_CHOCOBO].unk10 -
                         (rsin(D_800B75CC[NUM_CHOCOBO].unk32) >> D_800B135C[D_800F5124].shift)) /
                        2;
        D_800B1348.vz = (D_800B1348.vz + D_800B75CC[NUM_CHOCOBO].unk14 -
                         (-rcos(D_800B75CC[NUM_CHOCOBO].unk32) >> D_800B135C[D_800F5124].shift)) /
                        2;
        D_800B1350.vy = (D_800B1350.vy * 3 + D_800B75CC[D_800B753C].unk12 + D_800B135C[D_800F5124].lookHeight) / 4;
        D_800B1350.vx = (D_800B75CC[D_800B753C].unk10 * 7 + D_800B75CC[NUM_CHOCOBO].unk10) / 8;
        D_800B1350.vz = (D_800B75CC[D_800B753C].unk14 * 7 + D_800B75CC[NUM_CHOCOBO].unk14) / 8;
        break;
    case 1:
        D_800B1348 = D_800F5054.eye;
        if (D_800F5054.unk1) {
            SVECTOR* at;

            D_800B7598 = (D_800B75CC[D_800B753C].unk0 - 60 + D_800B74FC) % D_800B74FC;
            D_800F507C = (D_800B7598 + 120) % D_800B74FC;
            at = (SVECTOR*)&D_800B75CC[D_800B753C].unk10;
            D_800B1350.vx = at->vx;
            D_800B1350.vy = at->vy;
            D_800B1350.vz = at->vz;
        } else {
            D_800B1350 = D_800F5054.at;
            D_800B7598 = D_800F5054.eye.pad;
            D_800F507C = D_800F5054.at.pad;
        }
        break;
    case 2:
        if (D_800B75CC[NUM_CHOCOBO].unk0 > D_800B75CC[D_800B753C].unk0) {
            D_800B7598 = (D_800B75CC[D_800B753C].unk0 - 100 + D_800B74FC) % D_800B74FC;
            D_800F507C = D_800B75CC[NUM_CHOCOBO].unk0 + 10;
        } else {
            D_800B7598 = D_800B75CC[NUM_CHOCOBO].unk0 - 15;
            D_800F507C = (D_800B75CC[D_800B753C].unk0 + 100 + D_800B74FC) % D_800B74FC;
        }
        D_800B1348.vy = D_800B75CC[NUM_CHOCOBO].unk12 + D_800F5054.height;
        D_800B1348.vx =
            D_800B75CC[NUM_CHOCOBO].unk10 - (rsin(D_800B75CC[NUM_CHOCOBO].unk32) >> D_800B135C[D_800F5124].shift);
        D_800B1348.vz =
            D_800B75CC[NUM_CHOCOBO].unk14 - (-rcos(D_800B75CC[NUM_CHOCOBO].unk32) >> D_800B135C[D_800F5124].shift);
        D_800B1350.vx = (D_800B75CC[D_800B753C].unk10 + D_800B75CC[NUM_CHOCOBO].unk10) / 2;
        D_800B1350.vy = (D_800B75CC[D_800B753C].unk12 + D_800B75CC[NUM_CHOCOBO].unk12) / 2 + 200;
        D_800B1350.vz = (D_800B75CC[D_800B753C].unk14 + D_800B75CC[NUM_CHOCOBO].unk14) / 2;
        break;
    case 3: {
        SVECTOR* eye;
        SVECTOR* at;

        D_800B7598 = (D_800B75CC[D_800B753C].unk0 - 60 + D_800B74FC) % D_800B74FC;
        eye = (SVECTOR*)&D_800B75CC[D_800B753C].unk10;
        D_800B1348.vx = eye->vx;
        D_800B1348.vy = eye->vy;
        D_800B1348.vz = eye->vz;
        D_800F507C = (D_800B7598 + 120) % D_800B74FC;
        D_800B1348.vy += D_800F5054.eye.vy + rcos(D_800B7538 * 16) / D_800F5054.eye.vx;
        D_800B1348.vx -= rcos(D_800B7538 * 16) / D_800F5054.eye.vz;
        D_800B1348.vz -= rsin(D_800B7538 * 16) / D_800F5054.eye.pad;
        at = (SVECTOR*)&D_800B75CC[D_800B753C].unk10;
        D_800B1350.vx = at->vx;
        D_800B1350.vy = at->vy;
        D_800B1350.vz = at->vz;
    } break;
    case 10: {
        SVECTOR* eye;
        SVECTOR* at;
        // Position fields are separated by one complete racer record.
        SVECTOR* positions = (SVECTOR*)&D_800B75CC[0].unk10;

        D_800F507C = 70;
        eye = (SVECTOR*)((u8*)positions + sizeof(Chocobo) * D_800B753C);
        D_800B1348.vx = eye->vx;
        D_800B1348.vy = eye->vy;
        D_800B1348.vz = eye->vz;
        D_800B7598 = D_800B74FC - 20;
        D_800B1348.vy += 800;
        D_800B1348.vx -= rcos(D_800B7538 * 16) / 6;
        D_800B1348.vz -= rsin(D_800B7538 * 16) / 6;
        at = (SVECTOR*)((u8*)positions + sizeof(Chocobo) * D_800B753C);
        D_800B1350.vx = at->vx;
        D_800B1350.vy = at->vy;
        D_800B1350.vz = at->vz;
        D_800B1350.vy += 200;
    } break;
    }
    ChocoboUpdateCamera();
}
const VECTOR D_800A00A8 = {0, 0, 0, 0};
const SVECTOR D_800A00B8 = {0, 0, 0, 0};

void ChocoboUpdateCamera(void) {
    VECTOR pos = D_800A00A8;
    MATRIX m;
    SVECTOR rot = D_800A00B8;
    int flag;
    s32* snap;

    snap = &D_800B759C.unk0;
    if (*snap) {
        D_800B7340 = D_800B1348;
        D_800B7348 = D_800B1350;
        *snap = 0;
    }
    D_800B7348.vx = (D_800B7348.vx * 3 + D_800B1350.vx) / 4;
    D_800B7348.vy = (D_800B7348.vy * 7 + D_800B1350.vy) / 8;
    D_800B7348.vz = (D_800B7348.vz * 3 + D_800B1350.vz) / 4;
    D_800B7340.vx = (D_800B7340.vx * 3 + D_800B1348.vx) / 4;
    D_800B7340.vy = (D_800B7340.vy * 7 + D_800B1348.vy) / 8;
    D_800B7340.vz = (D_800B7340.vz * 3 + D_800B1348.vz) / 4;
    ChocoboLookAt(&m, &D_800B7340, &D_800B7348);
    RotMatrixYXZ(&rot, &D_800B7544);
    TransMatrix(&D_800B7544, &pos);
    MulMatrix2(&m, &D_800B7544);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    RotTrans((SVECTOR*)&pos, (VECTOR*)D_800B7544.t, &flag);
    SetRotMatrix(&D_800B7544);
    SetTransMatrix(&D_800B7544);
}

void ChocoboSetNodeStep(s16 node) {
    if (node > 0x80) {
        D_800F5084->nodes[node - 0x80].step = -1;
    } else {
        D_800F5084->nodes[node].step = 1;
    }
}
