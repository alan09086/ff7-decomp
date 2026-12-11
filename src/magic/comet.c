//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0x14];
} TearsData; // size:0x20

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    char pad14[0xC];
} Hari1000Data;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    u8 Rotation[4];
    u8 Spin[4];
    s16 Scale;
    s16 Kind;
} CometParticleData;

extern s32 D_801D2FA8[];
extern s32 D_801D315C[];
extern ModelRenderDesc D_801D3470;
extern MATRIX D_801D3480;
extern ModelRenderDesc D_801D34A0;

extern BarrierData g_BattleEffectSlots[];

extern void* D_801EB4C0;
extern u8 D_801B13E8[];
extern u8 D_801D34C0[];
extern u16 D_801D34B8[2];
extern s32 D_801D3314;

extern ModelRenderDesc D_801D3440;
extern MATRIX D_801D3450;
extern s32 D_801D2288[];
extern s32 D_801D2CF4[];
extern VECTOR D_801D3400;
extern ModelRenderDesc D_801D33E8;
extern ModelRenderDesc D_801D33D8;
extern SVECTOR D_801D33F8;
extern MATRIX D_801D3410;
extern ModelRenderDesc D_801D3430;
extern s32 D_801D34BC;
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
void func_801B017C(void);
void func_801B0608(void);
static void func_801B0850(void);
static void func_801B0B94(void);
void func_801B0C58(void);

void func_801B1364(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1364(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;
    TILE_1* tile;
    s32 depth;
    long interp;
    long flag;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    tile = D_801EB4C0;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    depth = RotTransPers(&effect->Pos, (long*)&tile->x0, &interp, &flag);
    if (!(flag & 0x60000)) {
        SetTile1(tile);
        tile->r0 = 0xFF;
        tile->g0 = rand();
        tile->b0 = 0;
        AddPrim(&g_cDb->unk70[depth >> 2], tile);
        D_801EB4C0 = tile + 1;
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
    CometParticleData* effect;
    CometParticleData* child;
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
    effect = (CometParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    dir.vx = -effect->Velocity.vx;
    dir.vy = -effect->Velocity.vy;
    dir.vz = -effect->Velocity.vz;
    BattleMatrixFromDirection(&dir, m0);
    m0->t[0] = effect->Pos.vx;
    m0->t[1] = effect->Pos.vy;
    m0->t[2] = effect->Pos.vz;
    ScaleMatrix(m0, &D_801D3400);
    CompMatrix(&g_BattleWorldView.m, m0, m1);
    SetRotMatrix(m1);
    SetTransMatrix(m1);
    D_801EB4C0 = func_800D29D4(&D_801D33E8, g_cDb->unk70, 12, D_801EB4C0);
    RotMatrixYXZ(&D_801D33F8, m2);
    CompMatrix(m1, m2, m2);
    SetRotMatrix(m2);
    D_801EB4C0 = func_800D29D4(&D_801D33D8, g_cDb->unk70, 12, D_801EB4C0);
    D_801D3410.t[0] = effect->Pos.vx;
    D_801D3410.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D3410, m1);
    SetRotMatrix(m1);
    SetTransMatrix(m1);
    D_801EB4C0 = func_800D29D4(&D_801D3430, g_cDb->unk4078, 1, D_801EB4C0);
    if (D_80062D98 == 0) {
        SetRotMatrix(m0);
        SetTransMatrix(m0);
        for (i = 0; i < 3; i++) {
            angle = (i << 12) / 3 + rand() % 1365;
            tmp->vx = (u32)(rsin(angle) * 125) >> 9;
            tmp->vy = rcos(angle) * 1000 >> 12;
            tmp->vz = rand() % 1000;
            RotTrans(tmp, out, &flag);
            child = (CometParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            child->Pos.vx = out->vx;
            child->Pos.vy = out->vy;
            child->Pos.vz = out->vz;
            tmp->vz = 0;
            ApplyRotMatrix(tmp, out);
            child->Velocity.vx = -out->vx / 6;
            child->Velocity.vy = -out->vy / 6;
            child->Velocity.vz = -out->vz / 6;
        }
        D_801D33E8.uvOffset ^= 0x80;
        D_801D33F8.vx += 0x80;
        D_801D33F8.vy += 0x100;
        D_801D33F8.vz += 0x180;
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 15) {
            effect->StartFrame = -1;
        }
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
    }
}

void func_801B0608(void) {
    CometParticleData* effect;
    s32 frame;
    s32 delta;
    s16 scale;
    MATRIX* scratch = (MATRIX*)0x1F800000;

    effect = (CometParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        D_801D3440.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        D_801D3440.color = -(frame << 12) / 10 + 0x1000;
        SetFarColor(0xFF, 0xFF, 0xFF);
    } else {
        delta = frame - 10;
        if (delta < 0) { // match: unreachable, the original keeps this arm
            D_801D3440.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            D_801D3440.color = 0;
        } else if (delta < 15) {
            D_801D3440.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            D_801D3440.color = (delta << 12) / 15;
            SetFarColor(0, 0, 0);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = effect->AnimationFrame * 11 * 512 / 25 + 0xA00;
    D_801D3450.m[0][0] = D_801D3450.m[1][1] = D_801D3450.m[2][2] = scale;
    D_801D3450.t[0] = effect->Pos.vx;
    D_801D3450.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D3450, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    D_801D3440.model = D_801D2288;
    D_801EB4C0 = func_800D29D4(&D_801D3440, g_cDb->unk70, 12, D_801EB4C0);
    D_801D3440.model = D_801D2CF4;
    D_801D3440.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    D_801EB4C0 = func_800D29D4(&D_801D3440, g_cDb->unk70, 12, D_801EB4C0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B0850(void) {
    MATRIX matrix;
    VECTOR scale;
    SVECTOR rot;
    CometParticleData* effect;

    effect = (CometParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->Kind == 0) {
        D_801D3470.model = D_801D2FA8;
    } else {
        D_801D3470.model = D_801D315C;
    }
    if (effect->StartFrame < 2) {
        D_801D3470.flags = 0x80;
        D_801D3470.color = 0;
    } else {
        D_801D3470.flags = 0x88;
        D_801D3470.color = effect->AnimationFrame * 512;
    }
    rot.vx = effect->Rotation[0] << 4;
    rot.vy = effect->Rotation[1] << 4;
    rot.vz = effect->Rotation[2] << 4;
    RotMatrixYXZ(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    D_801EB4C0 = func_800D29D4(&D_801D3470, g_cDb->unk70, 12, D_801EB4C0);
    D_801D3480.t[0] = effect->Pos.vx;
    D_801D3480.t[1] = 0;
    D_801D3480.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D3480, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801EB4C0 = func_800D29D4(&D_801D34A0, g_cDb->unk4078, 1, D_801EB4C0);
    if (D_80062D98 == 0) {
        if (effect->StartFrame >= 2) {
            effect->AnimationFrame++;
            if (effect->AnimationFrame >= 8) {
                effect->StartFrame = -1;
                return;
            }
        }
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 50;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = -effect->Pos.vy;
            effect->Velocity.vy = -effect->Velocity.vy / 4;
            effect->Velocity.vx >>= 1;
            effect->Velocity.vz >>= 1;
            effect->StartFrame++;
            effect->Spin[0] >>= 1;
            effect->Spin[1] >>= 1;
            effect->Spin[2] >>= 1;
        }
        effect->Rotation[0] += effect->Spin[0];
        effect->Rotation[1] += effect->Spin[1];
        effect->Rotation[2] += effect->Spin[2];
    }
}

static void func_801B0B94(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D34B8[0] = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, 0x2800, 0);
    desc = (SpriteRenderDesc*)((u8*)D_801D34B8 - 8);
    D_801EB4C0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EB4C0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D3314) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0C58(void) {
    CometParticleData* effect;
    CometParticleData* child;
    VECTOR dir;
    s32 frame;
    s32 i;

    effect = (CometParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame == 0) {
        BattleFixedPointRampUpdateInit(0x800, 4);
        D_800F5B70 = D_800F5B71 = D_800F5B72 = 0;
    }
    frame -= 4;
    if (frame == 0) {
        child = (CometParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B017C)];
        child->Pos.vx =
            g_BattleModels[D_801D34BC].rootTrans.vx + (rsin(g_BattleModels[D_801D34BC].rootRot.vy) * 2000 >> 12);
        child->Pos.vy = -5000;
        child->Pos.vz =
            g_BattleModels[D_801D34BC].rootTrans.vz + (rcos(g_BattleModels[D_801D34BC].rootRot.vy) * 2000 >> 12);
        child->Velocity.vx = (effect->Pos.vx - child->Pos.vx) / 15;
        dir.vx = child->Velocity.vx;
        child->Velocity.vy = -child->Pos.vy / 15;
        dir.vy = child->Velocity.vy;
        child->Velocity.vz = (effect->Pos.vz - child->Pos.vz) / 15;
        dir.vz = child->Velocity.vz;
        VectorNormal(&dir, &dir);
        child->Pos.vx -= dir.vx * 300 >> 12;
        child->Pos.vy -= dir.vy * 300 >> 12;
        child->Pos.vz -= dir.vz * 300 >> 12;
        BattleAkaoCommand(0x21, 0x40, 0x4C, 0x4D);
    }
    if (frame == 15) {
        child = (CometParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0608)];
        child->Pos.vx = effect->Pos.vx;
        child->Pos.vy = 0;
        child->Pos.vz = effect->Pos.vz;
        for (i = 0; i < 10; i++) {
            child = (CometParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0850)];
            child->Pos = effect->Pos;
            child->Pos.vy = 0;
            child->Velocity.vx = rand() % 500 - 250;
            child->Velocity.vy = -(rand() % 200 + 300);
            child->Velocity.vz = rand() % 500 - 250;
            child->Spin[0] = (rand() & 0x3F) - 0x20;
            child->Spin[1] = (rand() & 0x3F) - 0x20;
            child->Spin[2] = (rand() & 0x3F) - 0x20;
            child->Scale = rand() % 0xC00 + 0x200;
            child->StartFrame = 0;
            child->Kind = rand() & 1;
        }
        func_800D5138(1);
    }
    if (frame == 16) {
        BattleFixedPointRampReconfigure(8);
    }
    if (frame == 15) {
        func_800D5774(effect->StartFrame);
    }
    if ((u32)(frame - 15) < 20) {
        for (i = 0; i < 1; i++) {
            child = (CometParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B94)];
            child->Pos.vx = effect->Pos.vx + (rand() % 2000 - 1000);
            child->Pos.vy = -(rand() % 1000);
            child->Pos.vz = effect->Pos.vz + (rand() % 2000 - 1000);
        }
    }
    if (frame == 35) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

static void func_801B1258(s32 target, s32 callbackArg) {
    TearsData* effect;

    effect = (TearsData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0C58)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

void func_801B12D8(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EB4C0 = effect->AnimationFrame == 0 ? D_801D34C0 : D_801B13E8;
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 4);
        effect->StartFrame = -1;
    }
}

extern u8 D_801517BC;
extern ModelRenderDesc D_801D3440;
extern MATRIX D_801D3450;
extern s32 D_801D2288[];
extern s32 D_801D2CF4[];
extern VECTOR D_801D3400;
extern ModelRenderDesc D_801D33E8;
extern ModelRenderDesc D_801D33D8;
extern SVECTOR D_801D33F8;
extern MATRIX D_801D3410;
extern ModelRenderDesc D_801D3430;
extern s32 D_801D34BC;

void func_801B1364(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B12D8);
    D_801D34BC = callbackArg;
    if (D_801517BC == 0) {
        BattleSetLoadTimToVram((u32*)D_801B13E8, 0, 0, 0);
    }
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B1258);
}
