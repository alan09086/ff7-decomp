//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"

#include "../battle/battle.h"
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;   // inferred
    /* 0x0C */ char padC[0xC]; // maybe part of unk4[2]?
    /* 0x18 */ s16 unk18;      // inferred
    /* 0x1A */ char pad1A[6];  // maybe part of unk18[4]?
} ScopeData;                   // size = 0x20
extern u8 D_801C39D8[2][0xC000];
extern void* D_801DB9D8;
extern ScopeData g_BattleEffectSlots[];

extern SVECTOR D_801C39D0;
extern ModelRenderDesc D_801C39C0;
extern s32 D_801C0B88[];
extern s32 D_801C196C[];

extern EffectModel D_801C1EB0;

typedef struct {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ SVECTOR unk4;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ char pad12[2];
} MagicSlot;
extern MagicSlot D_801DB9DC[300];

void func_801B0A80(s32 targetMask);

EffectModel* func_801B0000(s32 targetMask) {
    func_801B0A80(targetMask);
    return &D_801C1EB0;
}

static void func_801B0028(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DB9D8 = D_801C39D8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s8 D_801C39B8;
extern s8 D_801C39B9;
extern s8 D_801C39BA;

void func_801B0094(MagicSlot* slot) {
    s16 frame;
    s8 level;
    s8* levels;

    BattleSetBillboardMatrix(&slot->unk4, 0x800, 0);
    levels = &D_801C39B8;
    level = -0x80 - (slot->unk02 * 8);
    D_801C39BA = level;
    D_801C39B9 = level;
    *levels = level;
    D_801DB9D8 = func_800D4D90((SpriteRenderDesc*)(levels - 4), (u_long**)g_cDb->unk70, 0xC, D_801DB9D8);
    if (D_80062D98 == 0) {
        slot->unk4.vx = (u16)slot->unk4.vx + slot->unkC;
        slot->unk4.vy = (u16)slot->unk4.vy + slot->unkE;
        slot->unk4.vz = (u16)slot->unk4.vz + slot->unk10;
        frame = (u16)slot->unk02 + 1;
        slot->unk02 = frame;
        if (frame == 0x10) {
            slot->active = 0;
        }
    }
}

void func_801B0180(MagicSlot* slot) {
    MATRIX matrix;
    SVECTOR lineStart;
    SVECTOR lineEnd;
    LINE_G2* line;
    long depth;
    long flag;
    s32 otz;
    s16 frame;

    RotMatrixYXZ((SVECTOR*)&slot->unkC, &matrix);
    matrix.t[0] = (s32)slot->unk4.vx;
    matrix.t[1] = (s32)slot->unk4.vy;
    matrix.t[2] = (s32)slot->unk4.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    lineStart.vz = (0xA - slot->unk02) * 0x258;
    lineStart.vy = 0;
    lineStart.vx = 0;
    RotTransSV(&lineStart, &lineStart, &flag);
    lineEnd.vz = (0xA - slot->unk02) * 0xC8;
    lineEnd.vy = 0;
    lineEnd.vx = 0;
    RotTransSV(&lineEnd, &lineEnd, &flag);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801DB9D8;
    SetLineG2(line);
    SetSemiTrans(line, 1);
    otz = RotTransPers(&lineStart, (long*)&line->x0, &depth, &flag);
    if (otz > 0) {
        line->b0 = 0;
        line->g0 = 0;
        line->r0 = 0;
        line->r1 = 0;
        line->b1 = 0x80;
        line->g1 = 0x80;
        RotTransPers(&lineEnd, (long*)&line->x1, &depth, &flag);
        AddPrim(&g_cDb->unk70[otz >> 2], line);
        D_801DB9D8 = (u8*)(line + 1);
    }
    if (D_80062D98 == 0) {
        frame = (u16)slot->unk02 + 1;
        slot->unk02 = frame;
        if (frame == 0xA) {
            slot->active = 0;
        }
    }
}

void func_801B0094(MagicSlot* slot);
void func_801B0180(MagicSlot* slot);

void func_801B0378(void) {
    MagicSlot* slot;
    s16 index;

    index = 0;
    slot = D_801DB9DC;
    do {
        switch (slot->active) {
        case 1:
            func_801B0180(slot);
            break;
        case 2:
            func_801B0094(slot);
            break;
        }
        index++;
        slot++;
    } while (index < 300);
}

void* func_801B0418(s16 arg0) {
    s16 i;

    for (i = 0; i < 300; i++) {
        if (D_801DB9DC[i].active == 0) {
            D_801DB9DC[i].active = arg0;
            D_801DB9DC[i].unk02 = 0;
            return &D_801DB9DC[i];
        }
    }
    return NULL;
}

void func_801B04A0(void) {
    MATRIX matrix;
    MATRIX composed;
    VECTOR scale;
    SVECTOR velocity;
    SVECTOR rotation;
    long flag;
    ModelRenderDesc* desc;
    s16* color;
    ScopeData* effect;
    MagicSlot* slot;
    s16 i;
    s16 j;
    s16 frame;
    s32 intensity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801C39D0, &matrix);
    scale.vx = scale.vy = scale.vz = effect->unk18 * effect->AnimationFrame;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->unk4.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    SetFarColor(0, 0, 0);
    color = &D_801C39C0.color;
    desc = &D_801C39C0;
    intensity = effect->AnimationFrame;
    desc->model = D_801C0B88;
    *color = intensity * 100;
    D_801DB9D8 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DB9D8);
    RotMatrix(&D_801C39D0, &matrix);
    scale.vx = scale.vy = scale.vz = effect->unk18 * effect->AnimationFrame;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->unk4.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    desc->model = D_801C196C;
    D_801DB9D8 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DB9D8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 20) {
            for (i = 0; i < (20 - effect->AnimationFrame) / 4 + 1; i++) {
                slot = PS1_NULL_SLOT(func_801B0418(1));
                slot->unk4.vx = effect->unk4.vx;
                slot->unk4.vy = effect->unk4.vy;
                slot->unk4.vz = effect->unk4.vz;
                slot->unkC = rand() % 4096;
                slot->unkE = rand() % 4096;
                slot->unk10 = 0;
            }
        }
        if (effect->AnimationFrame == 35) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 16; j++) {
                    slot = func_801B0418(2);
                    if (slot) {
                        slot->unk4.vx = effect->unk4.vx;
                        slot->unk4.vy = effect->unk4.vy;
                        slot->unk4.vz = effect->unk4.vz;
                        velocity.vx = (u32)(rsin(j * 256) * 25) >> 9;
                        velocity.vy = 0;
                        velocity.vz = (u32)(rcos(j * 256) * 25) >> 9;
                        rotation.vy = 0;
                        rotation.vx = 0;
                        rotation.vz = i * 1024 - 512;
                        RotMatrixZYX(&rotation, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&velocity, (SVECTOR*)&slot->unkC, &flag);
                    }
                }
            }
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B04A0();
extern s16 D_801DD14C;

void func_801B089C(void) {
    s32 unused[12]; // 48 bytes of frame that the function never uses
    ScopeData* effect;
    ScopeData* partEffect;
    s16 i;
    s16 nextFrame;
    s32 halfRadius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0378();
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x3C) {
            for (i = 0; i < 10; i++) {
                if (((s16)D_801DD14C >> i) & 1) {
                    partEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B04A0)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &partEffect->unk4);
                    halfRadius = (s16)(u16)g_BattleModels[i].collisionRadius / 2;
                    partEffect->unk18 = (s16)halfRadius;
                    if (halfRadius >= 0x321) {
                        partEffect->unk18 = 0x320;
                    }
                }
            }
            func_800BBA84(0x130, -1, 0x40);
        }
        if (effect->AnimationFrame == 0x64) {
            for (i = 0; i < 10; i++) {
                if (((s16)D_801DD14C >> i) & 1) {
                    func_800D5774((u32)i);
                }
            }
            func_800BBA84(0x6C, -1, 0x40);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x6E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B089C(void);
extern u_long D_801B0B28[];

void func_801B0A80(s32 targetMask) {
    s16 i;

    BattleEffectRegister(func_801B0028);
    D_801DD14C = (s16)targetMask;
    BattleSetLoadTimToVram(D_801B0B28, 0, 0, 0);
    BattleEffectRegister(func_801B089C);
    for (i = 0; i < 300; i++) {
        D_801DB9DC[i].active = 0;
    }
}
