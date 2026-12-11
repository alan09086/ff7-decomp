//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <libc.h>
typedef struct {
    /* 0x00 */ SVECTOR pos;
    /* 0x08 */ SVECTOR rotation;
    /* 0x10 */ MATRIX matrix;
} AngermaxSetup;
typedef struct {
    /* 0x00 */ u16 radius;
    /* 0x02 */ u8 pad02[0x17];
    /* 0x19 */ u8 partIndex;
    /* 0x1A */ u8 pad1A[0x136];
    /* 0x150 */ u16 rotationY;
    /* 0x152 */ u8 pad152[0xA4A];
} AngermaxModelData;
extern AngermaxSetup* D_801BDDE8;
extern AngermaxModelData D_801518F6[];
extern s32 D_801DDEDC;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData;
extern ThunderData g_BattleEffectSlots[];
extern void* D_801DDED4;
extern u8 D_801BDED4[2][MAGIC_PAGE_SIZE];
extern EffectModel D_801BD6B4;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xC];
    /* 0x18 */ s16 DepthBias;
    /* 0x1A */ char pad1A[6];
} AngermaxSpriteData; // size:0x20
extern u8 D_801BD49C[];
extern u16 D_801BDDDC[2];
extern ModelRenderDesc D_801BDDC4;
extern s32* D_801BDDE4;
void func_801B0BEC(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0BEC(targetMask, callbackArg);
    return &D_801BD6B4;
}

void func_801B0028(void) {
    AngermaxSpriteData* barrier;

    barrier = (AngermaxSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&barrier->Pos, 0x800, barrier->DepthBias);
    D_801DDED4 = func_800D29D4(&D_801BDDC4, g_cDb->unk70, 12, D_801DDED4);
    if (D_80062D98 == 0) {
        barrier->StartFrame = -1;
    }
}

void func_801B00B0(void) {
    AngermaxSpriteData* barrier;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    barrier = (AngermaxSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&barrier->Pos, 0x2000, barrier->DepthBias);
    frameSlot = D_801BDDDC;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = barrier->AnimationFrame;
    D_801DDED4 = func_800D4D90(desc, g_cDb->unk70, 12, D_801DDED4);
    if (D_80062D98 == 0) {
        barrier->AnimationFrame = (u16)barrier->AnimationFrame + 1;
        if (barrier->AnimationFrame >= D_801BD49C[0]) {
            barrier->StartFrame = -1;
        }
    }
}

void func_801B0170(void) {
    ThunderData* effect;
    u8* prim;
    s32* scratch;
    s32* pool;
    s32 otz;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    prim = D_801DDED4;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    scratch = D_801BDDE4;
    // a TILE built in the packet buffer; natively its tag has 8 bytes
    otz = RotTransPers(&effect->Pos, (long*)&((TILE*)prim)->x0, &scratch[1], &scratch[2]);
    pool = D_801BDDE4;
    pool[0] = otz;
    if ((pool[2] & 0x60000) == 0) {
        *(u32*)prim = 0x3000000;
        PSYZ_TAG_WORD(prim, 0x3000000);
        SetFarColor(0, 0, 0);
        DpqColor((CVECTOR*)&effect->TargetIndex, (effect->AnimationFrame << 12) / 5, (CVECTOR*)&((TILE*)prim)->r0);
        *(u32*)&((TILE*)prim)->w = 0x20002;
        AddPrim(&g_cDb->unk70[D_801BDDE4[0] >> 2], prim);
        D_801DDED4 = prim + sizeof(TILE);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if ((s16)effect->AnimationFrame >= 5) {
            effect->StartFrame = -1;
        } else {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk0C.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->unk0C.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->unk0C.vz;
            effect->unk0C.vx = (effect->unk0C.vx * 7) >> 3;
            effect->unk0C.vy = ((effect->unk0C.vy * 7) >> 3) + 10;
            effect->unk0C.vz = (effect->unk0C.vz * 7) >> 3;
        }
    }
}

void func_801B0350(s32 targetIndex) {
    s32 radius;
    s32 randomValue;
    s32 index;
    ThunderData* effect;
    u8* effectBytes;

    index = 0;
    BattleGetPartPosition(targetIndex, D_801518F6[targetIndex].partIndex, &D_801BDDE8->pos);
    radius = (s16)D_801518F6[targetIndex].radius;
    D_801BDDE8->pos.vx = (u16)D_801BDDE8->pos.vx + ((rand() % ((radius / 2) * 2)) - (radius / 2));
    D_801BDDE8->pos.vy = (u16)D_801BDDE8->pos.vy + ((rand() % ((radius / 2) * 2)) - (radius / 2));
    D_801BDDE8->pos.vz = (u16)D_801BDDE8->pos.vz + ((rand() % ((radius / 2) * 2)) - (radius / 2));
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
    effect->Pos = D_801BDDE8->pos;
    effect->ScaleStep = -radius;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B00B0)];
    effect->Pos = D_801BDDE8->pos;
    effect->ScaleStep = -radius;
    do {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0170)];
        effect->Pos = D_801BDDE8->pos;
        effectBytes = (u8*)&effect->TargetIndex;
        effectBytes[0] = 0xFF;
        effectBytes[1] = rand();
        effectBytes[2] = 0;
        effectBytes[3] = 0x62;
        D_801BDDE8->rotation.vx = rand() & 0xFFF;
        D_801BDDE8->rotation.vy = D_801518F6[D_801DDEDC].rotationY - 0x400;
        D_801BDDE8->rotation.vz = (rand() % 256) + 0x300;
        RotMatrixYXZ(&D_801BDDE8->rotation, &D_801BDDE8->matrix);
        index += 1;
        randomValue = rand();
        D_801BDDE8->rotation.vy = 0;
        D_801BDDE8->rotation.vz = 0;
        D_801BDDE8->rotation.vx = (randomValue % 200) + 0x12C;
        ApplyMatrixSV(&D_801BDDE8->matrix, &D_801BDDE8->rotation, &effect->unk0C);
    } while (index < 15);
}

typedef struct {
    /* 0x00 */ SVECTOR pos;
    /* 0x08 */ MATRIX m;
} AngermaxBone;
extern AngermaxBone* D_801BDE3C;
extern SVECTOR D_801BDDEC;
extern SVECTOR D_801BDDF4;
extern SVECTOR D_801BDDFC;
extern SVECTOR D_801BDE04;
extern SVECTOR D_801BDE2C;
extern SVECTOR D_801BDE34;
extern MATRIX D_801BDE0C;
extern void* D_80163C74;
extern MATRIX D_800FA6E0[][2];
void BattleComputeRelativeMatrix(MATRIX* view, MATRIX* bone, MATRIX* matrix);

void func_801B06B8(void) {
    AngermaxSpriteData* barrier;
    MATRIX m;
    long p;
    long flag;
    POLY_FT4* quad;
    s32 otz;

    barrier = (AngermaxSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleComputeRelativeMatrix(&g_BattleWorldView.m, D_800FA6E0[D_801DDEDC], &D_801BDE3C->m);
    ApplyMatrixSV(&D_801BDE3C->m, &D_801BDE34, D_801BDE3C);
    D_801BDE2C.vy = rand() & 0x3FF;
    RotMatrixYXZ(&D_801BDE2C, &D_801BDE0C);
    D_801BDE0C.t[0] = D_801BDE3C->pos.vx + D_801BDE3C->m.t[0];
    D_801BDE0C.t[2] = D_801BDE3C->pos.vz + D_801BDE3C->m.t[2];
    CompMatrix(&g_BattleWorldView.m, &D_801BDE0C, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    quad = D_80163C74;
    otz = RotAverage4(&D_801BDDEC, &D_801BDDF4, &D_801BDDFC, &D_801BDE04, (long*)&quad->x0, (long*)&quad->x1,
                      (long*)&quad->x2, (long*)&quad->x3, &p, &flag);
    if (otz > 0) {
#ifdef PLATFORM_PSYZ
        setlen(quad, 9);
#else
        quad->tag = 0x09000000;
        PSYZ_TAG_WORD(quad, 0x09000000);
#endif
        if (barrier->StartFrame == 0) {
            *(u32*)&quad->r0 = 0x2E808080;
        } else {
            *(u32*)&quad->r0 = 0x2E202020;
        }
        quad->clut = 0x78C7;
        quad->tpage = 0x3A;
        *(s16*)&quad->u0 = 0xC000;
        *(s16*)&quad->u1 = 0xC03F;
        *(s16*)&quad->u2 = 0xFF00;
        *(s16*)&quad->u3 = 0xFF3F;
        AddPrim(&g_cDb->unk70[otz >> 2], quad);
        D_80163C74 = quad + 1;
    }
    barrier->StartFrame = -1;
}

extern MATRIX D_800FA6E0[][2];
extern MATRIX* D_801BDEA0;
extern MATRIX D_801BDE40;
extern MATRIX D_801BDE60;
extern u8 D_801BDE80[0x10];
extern u8 D_801BDE90[0x10];
extern s32 D_801DDEDC;

void func_801B08C0(void) {
    ThunderData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(D_800FA6E0[D_801DDEDC], &D_801BDE40, D_801BDEA0);
    SetRotMatrix(D_801BDEA0);
    SetTransMatrix(D_801BDEA0);
    D_801DDED4 = func_800D29D4((MATRIX*)D_801BDE80, g_cDb->unk70, 12, D_801DDED4);
    CompMatrix(D_800FA6E0[D_801DDEDC], &D_801BDE60, D_801BDEA0);
    SetRotMatrix(D_801BDEA0);
    SetTransMatrix(D_801BDEA0);
    D_801DDED4 = func_800D29D4((MATRIX*)D_801BDE90, g_cDb->unk70, 12, D_801DDED4);
    barrier->StartFrame = -1;
}

extern u8 D_801517F0[0x4E];
extern s16 D_801BDEAC[];
extern s32 D_801BDEA4;
void func_801B0350(s32 targetIndex);

void func_801B09F0(void) {
    ThunderData* data;
    s16* queue;
    s32 slot;
    s32 pan;
    SVECTOR* pos;
    u16 startFrame;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (data->AnimationFrame == 8) {
            pan = BattlePositionToStereoPan(&g_BattleModels[D_801DDEDC].rootTrans);
            BattleAkaoCommand(0x28, pan, 0x111);
        }
        if (data->AnimationFrame == D_801BDEAC[data->StartFrame]) {
            slot = D_801517F0[data->StartFrame];
            D_801BDEA4 = slot;
            if (slot != 0xFF) {
                BattleEffectRegister(func_801B08C0);
                func_801B0350(D_801BDEA4);
                queue = BattleEventQueuePush(0xA);
                pos = &g_BattleModels[D_801BDEA4].rootTrans;
                *queue = *(u16*)&D_801BDEA4;
                startFrame = data->StartFrame;
                data->StartFrame = startFrame + 1;
                queue[8] = startFrame;
                pan = BattlePositionToStereoPan(pos);
                BattleAkaoCommand(0x29, pan, 0xF);
            } else {
                BattleAkaoCommand(0x28, 0x40, 0);
                data->StartFrame = -1;
            }
        }
        data->AnimationFrame++;
    }
}

static void func_801B0B8C(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DDED4 = D_801BDED4[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

extern s32 D_801DDED8;
extern u_long D_801B0C60[];
void func_801B09F0(void);

void func_801B0BEC(s32 targetMask, s32 callbackArg) {
    D_801DDED8 = targetMask;
    D_801DDEDC = callbackArg;
    BattleSetLoadTimToVram(D_801B0C60, 0, 0, 0);
    BattleEffectRegister(func_801B0B8C);
    g_BattleEffectSlots[BattleEffectRegister(func_801B09F0)].StartFrame = 0;
}
