//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ union {
        SVECTOR Pos;
        struct {
            s16 TargetIndex;
            s16 CallbackArg;
            char pad08[4];
        } director;
    } u;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

typedef struct {
    SVECTOR head;
    SVECTOR tail;
} BlaverTrailPoint;

extern BlaverTrailPoint D_801BE9D4[16];
extern SVECTOR D_801BE9B0;
extern s32 D_801B15A0;
void BattleComputeRelativeMatrix(MATRIX* view, MATRIX* bone, MATRIX* matrix);

extern MATRIX D_800FA6E0[][2];
extern s32 D_801BE62C;
extern u16 D_801BE97C[];
extern SVECTOR D_801BE980;
extern VECTOR D_801BE99C;

extern ThunderData g_BattleEffectSlots[];
extern void* D_801DEAD4;
extern u8 D_801BEAD4[2][MAGIC_PAGE_SIZE];
extern EffectModel D_801B07A0;
extern u_long D_801B15A8[];

void func_801B04C0(void);
void func_801B067C(s32 target, s32 callbackArg);
void func_801B0730(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0730(targetMask, callbackArg);
    return &D_801B07A0;
}

void func_801B0028(void) {
    s32 flag;
    MATRIX* matrix;
    ThunderData* effect;
    u16* frameIndex;
    s32 frameCount;

    frameIndex = D_801BE97C;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameCount = D_801BE62C;
    if ((D_801BE97C[0] = (s8)((u16)effect->AnimationFrame >> 8)) >= frameCount) {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(D_800FA6E0[effect->u.Pos.vy]);
    SetTransMatrix(D_800FA6E0[effect->u.Pos.vy]);
    RotTrans(&D_801BE980, &D_801BE99C, &flag);
    matrix = (MATRIX*)((u8*)&D_801BE99C - 0x14);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801DEAD4 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 0xC, D_801DEAD4);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 0x100;
    }
}

void func_801B014C(void) {
    MATRIX matrix;
    VECTOR tail;
    s32 flag;
    s32 p;
    ThunderData* effect;
    POLY_FT4* prim;
    s32 depth;
    s32 headSlot;
    s32 slot;
    s32 slotIndex;
    s32 prevIndex;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleComputeRelativeMatrix(&g_BattleWorldView.m, D_800FA6E0[effect->u.Pos.vy], &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    headSlot = D_801B15A0;
    D_801BE9D4[headSlot].head.vx = (u16)matrix.t[0];
    D_801BE9D4[headSlot].head.vy = (u16)matrix.t[1];
    D_801BE9D4[headSlot].head.vz = (u16)matrix.t[2];
    RotTrans(&D_801BE9B0, &tail, &flag);
    slot = D_801B15A0;
    D_801BE9D4[slot].tail.vx = (u16)tail.vx;
    D_801BE9D4[slot].tail.vy = (u16)tail.vy;
    D_801BE9D4[slot].tail.vz = (u16)tail.vz;
    if (effect->AnimationFrame < 0x14) {
        if (effect->AnimationFrame > 0) {
            prim = D_801DEAD4;
            slotIndex = slot & 0xF;
            prevIndex = (slot - 1) & 0xF;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            depth = RotAverage4(&D_801BE9D4[slotIndex].head, &D_801BE9D4[slotIndex].tail, &D_801BE9D4[prevIndex].head,
                                &D_801BE9D4[prevIndex].tail, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2,
                                (long*)&prim->x3, &p, &flag);
            if (!(flag & 0x60000)) {
                prim->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
                *(u16*)&prim->u0 = 0x5080;
                *(u16*)&prim->u1 = 0x50C0;
                *(u16*)&prim->u2 = 0x80;
                *(u16*)&prim->u3 = 0xC0;
                prim->clut = 0x7888;
                *(u32*)&prim->r0 = 0x2E808080;
                prim->tpage = 0x2D;
                AddPrim(&g_cDb->unk70[depth >> 2], prim);
                D_801DEAD4 = (u8*)(prim + 1);
            }
        }
    } else {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        D_801B15A0 = (D_801B15A0 + 1) & 0xF;
        effect->AnimationFrame = nextFrame;
    }
}

extern s32 D_801BE8C8;
extern SpriteRenderDesc D_801BE9C8;

void func_801B03F4(void) {
    ThunderData* data;
    s32 frame;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = (s8)((u16)data->AnimationFrame >> 8);
    if (frame < D_801BE8C8) {
        D_801BE9C8.frameIndex = frame;
    } else {
        data->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix((SVECTOR*)&data->u.Pos.vz, 0x1000, data->unk0C.vz);
    D_801DEAD4 = func_800D4D90(&D_801BE9C8, (u32**)g_cDb->unk70, 0xC, D_801DEAD4);
    if (D_80062D98 == 0) {
        data->AnimationFrame += 0x100;
    }
}

void func_801B0028(void);
void func_801B014C(void);
void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);

void func_801B04C0(void) {
    ThunderData* data;
    ThunderData* effect;
    SVECTOR* pos;
    s16 frame;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (data->AnimationFrame == 0xA) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            effect->u.Pos.vy = (u16)data->u.Pos.vy;
        }
        if (data->AnimationFrame == 0x11) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B014C)];
            effect->u.Pos.vy = (u16)data->u.Pos.vy;
        }
        if (data->AnimationFrame == 0x1A) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03F4)];
            pos = (SVECTOR*)&effect->u.Pos.vz;
            BattleGetPartPosition(data->u.Pos.vx, g_BattleModels[data->u.Pos.vx].boneIndices[0], pos);
            effect->unk0C.vz = -(u16)g_BattleModels[data->u.Pos.vx].collisionRadius;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(pos), 0x1B);
            func_800D5774(data->u.Pos.vx);
            func_800D5138(1);
        }
        frame = data->AnimationFrame;
        if (frame == 0x1B) {
            BattleFixedPointRampReconfigure(1);
            if (data->AnimationFrame == frame) {
                data->StartFrame = -1;
            }
        }
        data->AnimationFrame = (u16)data->AnimationFrame + 1;
    }
}

void func_801B067C(s32 target, s32 callbackArg) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C0)];
    effect->u.director.TargetIndex = target;
    effect->u.director.CallbackArg = callbackArg;
}

static void func_801B06D0(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DEAD4 = D_801BEAD4[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B0730(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B15A8, 0, 0, 0);
    BattleEffectRegister(func_801B06D0);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B067C);
}
