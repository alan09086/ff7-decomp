//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad14[0xC];
} Hari1000Data;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Vel;
    /* 0x14 */ u8 Rot[3];
    /* 0x17 */ u8 pad17;
    /* 0x18 */ u8 RotVel[3];
    /* 0x1B */ u8 pad1B;
    /* 0x1C */ s16 Scale;
    /* 0x1E */ s16 ModelIndex;
} CometeoData; // size:0x20

extern VECTOR D_801D4194;
extern ModelRenderDesc D_801D417C;
extern ModelRenderDesc D_801D416C;
extern SVECTOR D_801D418C;
extern MATRIX D_801D41A4;
extern ModelRenderDesc D_801D41C4;
extern ModelRenderDesc D_801D4204;
extern MATRIX D_801D4214;
extern ModelRenderDesc D_801D4234;
extern s32 D_801D3D3C[];
extern s32 D_801D3EF0[];
extern ModelRenderDesc D_801D41D4;
extern MATRIX D_801D41E4;
extern s32 D_801D23EC[];
extern s32 D_801D3A88[];
extern u_long D_801B154C[];
extern u8 D_801D4260[];
extern void* D_801EC260;
extern BarrierData g_BattleEffectSlots[];
extern s32 D_801D40A8;
extern u16 D_801D424C[2];
extern u8 D_801517BC;
extern s32 D_801D4250;
extern s32 D_801D4254;
extern SVECTOR D_801D4258;

static void func_801B0B88(void);
void func_801B11F4(void);
void func_801B1488(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1488(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;
    TILE_1* tile;
    s32 depth;
    long interp;
    long flag;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    tile = D_801EC260;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    depth = RotTransPers(&effect->Pos, (long*)&tile->x0, &interp, &flag);
    if (!(flag & 0x60000)) {
        SetTile1(tile);
        tile->r0 = 0xFF;
        tile->g0 = rand();
        tile->b0 = 0;
        AddPrim(&g_cDb->unk70[depth >> 2], tile);
        D_801EC260 = tile + 1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 6) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B017C(void) {
    CometeoData* effect;
    CometeoData* child;
    SVECTOR dir;
    s32 flag;
    MATRIX* m0;
    MATRIX* m1;
    MATRIX* m2;
    SVECTOR* tmp;
    VECTOR* out;
    s32 i;
    s32 angle;

    m0 = (MATRIX*)0x1F800000;
    m1 = (MATRIX*)0x1F800020;
    m2 = (MATRIX*)0x1F800040;
    tmp = (SVECTOR*)0x1F800060;
    out = (VECTOR*)0x1F800068;
    effect = (CometeoData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    dir.vx = -effect->Vel.vx;
    dir.vy = -effect->Vel.vy;
    dir.vz = -effect->Vel.vz;
    BattleMatrixFromDirection(&dir, m0);
    m0->t[0] = effect->Pos.vx;
    m0->t[1] = effect->Pos.vy;
    m0->t[2] = effect->Pos.vz;
    ScaleMatrix(m0, &D_801D4194);
    CompMatrix(&g_BattleWorldView.m, m0, m1);
    SetRotMatrix(m1);
    SetTransMatrix(m1);
    D_801EC260 = func_800D29D4(&D_801D417C, g_cDb->unk70, 12, D_801EC260);
    RotMatrixYXZ(&D_801D418C, m2);
    CompMatrix(m1, m2, m2);
    SetRotMatrix(m2);
    D_801EC260 = func_800D29D4(&D_801D416C, g_cDb->unk70, 12, D_801EC260);
    D_801D41A4.t[0] = effect->Pos.vx;
    D_801D41A4.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D41A4, m1);
    SetRotMatrix(m1);
    SetTransMatrix(m1);
    D_801EC260 = func_800D29D4(&D_801D41C4, g_cDb->unk4078, 1, D_801EC260);
    if (D_80062D98 == 0) {
        SetRotMatrix(m0);
        SetTransMatrix(m0);
        for (i = 0; i < 3; i++) {
            angle = (i << 12) / 3 + rand() % 1365;
            tmp->vx = (u32)(rsin(angle) * 125) >> 9;
            tmp->vy = rcos(angle) * 1000 >> 12;
            tmp->vz = rand() % 1000;
            RotTrans(tmp, out, &flag);
            child = (CometeoData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            child->Pos.vx = out->vx;
            child->Pos.vy = out->vy;
            child->Pos.vz = out->vz;
            tmp->vz = 0;
            ApplyRotMatrix(tmp, out);
            child->Vel.vx = -out->vx / 6;
            child->Vel.vy = -out->vy / 6;
            child->Vel.vz = -out->vz / 6;
        }
        D_801D417C.uvOffset ^= 0x80;
        D_801D418C.vx += 0x80;
        D_801D418C.vy += 0x100;
        D_801D418C.vz += 0x180;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 10) {
            effect->StartFrame = -1;
        }
        effect->Pos.vx += effect->Vel.vx;
        effect->Pos.vy += effect->Vel.vy;
        effect->Pos.vz += effect->Vel.vz;
    }
}

void func_801B0608(void) {
    CometeoData* effect;
    s32 frame;
    s32 delta;
    s16 scale;
    MATRIX* scratch = (MATRIX*)0x1F800000;

    effect = (CometeoData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801D41D4.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        D_801D41D4.color = -(frame << 12) / 10 + 0x1000;
        SetFarColor(0xFF, 0xFF, 0xFF);
    } else {
        delta = frame - 10;
        if (delta < 0) { // match: unreachable, the original keeps this arm
            D_801D41D4.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            D_801D41D4.color = 0;
        } else if (delta < 10) {
            D_801D41D4.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            D_801D41D4.color = (delta << 12) / 10;
            SetFarColor(0, 0, 0);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = effect->AnimationFrame * 9 * 512 / 10 + 0x800;
    D_801D41E4.m[0][0] = D_801D41E4.m[1][1] = D_801D41E4.m[2][2] = scale;
    D_801D41E4.t[0] = effect->Pos.vx;
    D_801D41E4.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D41E4, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    D_801D41D4.model = D_801D23EC;
    D_801EC260 = func_800D29D4(&D_801D41D4, g_cDb->unk70, 12, D_801EC260);
    D_801D41D4.model = D_801D3A88;
    D_801D41D4.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    D_801EC260 = func_800D29D4(&D_801D41D4, g_cDb->unk70, 12, D_801EC260);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0844(void) {
    CometeoData* effect;
    MATRIX m;
    VECTOR scale;
    SVECTOR rot;

    effect = (CometeoData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->ModelIndex == 0) {
        D_801D4204.model = D_801D3D3C;
    } else {
        D_801D4204.model = D_801D3EF0;
    }
    if (effect->StartFrame < 2) {
        D_801D4204.flags = MODEL_DEPTH_CUE;
        D_801D4204.color = 0;
    } else {
        D_801D4204.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        D_801D4204.color = effect->AnimationFrame * 0x200;
    }
    rot.vx = effect->Rot[0] << 4;
    rot.vy = effect->Rot[1] << 4;
    rot.vz = effect->Rot[2] << 4;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = effect->Pos.vx;
    m.t[1] = effect->Pos.vy;
    m.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&m, &scale);
    CompMatrix(&g_BattleWorldView.m, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    SetFarColor(0, 0, 0);
    D_801EC260 = func_800D29D4(&D_801D4204, g_cDb->unk70, 12, D_801EC260);
    D_801D4214.t[0] = effect->Pos.vx;
    D_801D4214.t[1] = 0;
    D_801D4214.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D4214, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    D_801EC260 = func_800D29D4(&D_801D4234, g_cDb->unk4078, 1, D_801EC260);
    if (D_80062D98 == 0) {
        if (effect->StartFrame >= 2) {
            effect->AnimationFrame++;
            if (effect->AnimationFrame >= 8) {
                effect->StartFrame = -1;
                return;
            }
        }
        effect->Pos.vx += effect->Vel.vx;
        effect->Pos.vy += effect->Vel.vy;
        effect->Pos.vz += effect->Vel.vz;
        effect->Vel.vy += 0x32;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = -effect->Pos.vy;
            effect->Vel.vy = -effect->Vel.vy / 4;
            effect->Vel.vx >>= 1;
            effect->Vel.vz >>= 1;
            effect->StartFrame++;
            effect->RotVel[0] >>= 1;
            effect->RotVel[1] >>= 1;
            effect->RotVel[2] >>= 1;
        }
        effect->Rot[0] += effect->RotVel[0];
        effect->Rot[1] += effect->RotVel[1];
        effect->Rot[2] += effect->RotVel[2];
    }
}

static void func_801B0B88(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D424C[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, 0x2500, 0);
    desc = (SpriteRenderDesc*)((u8*)D_801D424C - 8);
    D_801EC260 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EC260);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D40A8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0C4C(void) {
    CometeoData* effect;
    CometeoData* child;
    VECTOR dir;
    s32 i;

    effect = (CometeoData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0) {
        child = (CometeoData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B017C)];
        child->Pos.vx =
            g_BattleModels[D_801D4250].rootTrans.vx + (rsin(g_BattleModels[D_801D4250].rootRot.vy) * 3000 >> 12);
        child->Pos.vy = -6000;
        child->Pos.vz =
            g_BattleModels[D_801D4250].rootTrans.vz + (rcos(g_BattleModels[D_801D4250].rootRot.vy) * 3000 >> 12);
        child->Vel.vx = (effect->Pos.vx - child->Pos.vx) / 10;
        dir.vx = child->Vel.vx;
        child->Vel.vy = (effect->Pos.vy - child->Pos.vy) / 10;
        dir.vy = child->Vel.vy;
        child->Vel.vz = (effect->Pos.vz - child->Pos.vz) / 10;
        dir.vz = child->Vel.vz;
        VectorNormal(&dir, &dir);
        child->Pos.vx -= dir.vx * 500 >> 12;
        child->Pos.vy -= dir.vy * 500 >> 12;
        child->Pos.vz -= dir.vz * 500 >> 12;
    }
    if (effect->AnimationFrame == 9) {
        child = (CometeoData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0608)];
        child->Pos = effect->Pos;
        for (i = 0; i < 5; i++) {
            child = (CometeoData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0844)];
            child->Pos = effect->Pos;
            child->Pos.vy = 0;
            child->Vel.vx = rand() % 500 - 250;
            child->Vel.vy = -(rand() % 200 + 300);
            child->Vel.vz = rand() % 500 - 250;
            child->RotVel[0] = (rand() & 0x3F) - 0x20;
            child->RotVel[1] = (rand() & 0x3F) - 0x20;
            child->RotVel[2] = (rand() & 0x3F) - 0x20;
            child->Scale = rand() % 0xE00 + 0x200;
            child->StartFrame = 0;
            child->ModelIndex = rand() & 1;
        }
    }
    if ((u32)((u16)effect->AnimationFrame - 10) < 15) {
        for (i = 0; i < 1; i++) {
            child = (CometeoData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B88)];
            child->Pos.vx = effect->Pos.vx + (rand() % 0xA00 - 0x500);
            child->Pos.vy = effect->Pos.vy - rand() % 0x500;
            child->Pos.vz = effect->Pos.vz + (rand() % 0xA00 - 0x500);
        }
    }
    if (effect->AnimationFrame == 25) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_801B0C4C(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u8 D_801517F0[0x4E];

void func_801B11F4(void) {
    BarrierData* effect;
    BarrierData* spawn;
    s16* event;
    s32 elapsed;
    s32 roll;
    s32 kind;
    u16 baseX;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        elapsed = effect->AnimationFrame;
        if (elapsed == 0) {
            BattleFixedPointRampUpdateInit(0x800, 8);
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
        } else {
            elapsed -= 8;
            if (elapsed >= 0) {
                if (elapsed - 20 >= 0) {
                    if (((elapsed - 20) & 7) == 0) {
                        kind = D_801517F0[effect->StartFrame];
                        if (kind != 0xFF) {
                            event = BattleEventQueuePush(0xA);
                            event[0] = kind;
                            event[8] = effect->StartFrame;
                            effect->StartFrame++;
                        }
                    }
                }
                if (elapsed < 60) {
                    if (elapsed == (elapsed / 10) * 10) {
                        spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C4C)];
                        roll = rand();
                        baseX = D_801D4258.vx;
                        spawn->unk6 = 0;
                        spawn->TargetIndex = (u16)baseX + roll % 6000 - 0xBB8;
                        spawn->Pos.vx = (u16)D_801D4258.vz + rand() % 6000 - 0xBB8;
                    }
                } else {
                    effect->StartFrame = -1;
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B13FC(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EC260 = effect->AnimationFrame == 0 ? D_801D4260 : D_801B154C;
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 4);
        effect->StartFrame = -1;
    }
}

void func_801B1488(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B13FC);
    D_801D4254 = targetMask;
    D_801D4250 = callbackArg;
    BattleEntityGetCenter(targetMask, &D_801D4258);
    if (D_801517BC == 0) {
        BattleSetLoadTimToVram(D_801B154C, 0, 0, 0);
    }
    g_BattleEffectSlots[BattleEffectRegister(func_801B11F4)].StartFrame = 0;
    BattleAkaoCommand(0x21, BattleEntityGetStereoPan(targetMask), 0x94, 0x19C);
}
