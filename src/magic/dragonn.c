//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

#define SCRATCH_MODEL ((ModelRenderDesc*)0x1F800000)

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

extern SpriteRenderDesc D_801C2918;
extern s32* D_801C2924[];
extern s32* D_801C2934[];
MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* m);
extern void* D_801DA954;
extern char D_801C2954[];
extern char D_801CE954[];
extern Lv5DeathData* D_801DA958;

void func_801B0A54(s32 targetMask);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} DethfoData; // size:0x20
extern u_long D_801B0B20[];
extern s32 D_801DA95C;
void func_801B08E0(void);
extern DethfoData g_BattleEffectSlots[];

static void func_801B0000(void) {
    D_801DA954 = g_dbIndex == 0 ? D_801C2954 : D_801CE954;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DA958 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B0A54(targetMask); }

void func_801B0074(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    s32 animFrame;

    rot.vx = 0;
    rot.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = effect->unkC;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = (s16)effect->unk14;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->Pos, -((s32)((u16)effect->unk14 << 0x10) >> 0x12), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801DA954 = func_800D4D90(&D_801C2918, (u32**)g_cDb->unk70, 0xC, D_801DA954);
    if (effect->AnimationFrame >= 0x34) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unkC += effect->unkE;
        animFrame = effect->AnimationFrame;
        if (animFrame < 0xC) {
            effect->unk14 = effect->unk14 + effect->unk12;
        } else if (animFrame >= 0x28) {
            effect->unk14 = effect->unk14 - effect->unk16;
        } else {
            effect->unk14 = effect->unk10;
        }
        effect->AnimationFrame++;
    }
}

extern s32 D_801C26FC;

void func_801B01D8(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    ModelRenderDesc* desc;
    s16 frame;

    rot.vx = 0;
    rot.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vz = effect->unkC;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->Pos, -((s32)((u16)effect->unk14 << 16) >> 18), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C26FC;
    desc->flags = MODEL_SEMI_TRANS;
    desc->color = 0x80;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801DA954 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801DA954);
    if (effect->AnimationFrame >= 0x34) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unkC += effect->unkE;
        frame = effect->AnimationFrame;
        if (frame < 0xC) {
            effect->unk14 = effect->unk14 + effect->unk12;
        } else if (frame >= 0x28) {
            effect->unk14 = effect->unk14 - effect->unk16;
        } else {
            effect->unk14 = effect->unk10;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B037C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    s32* model;
    s32 frame;
    s32 color;

    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = effect->unkC;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    model = D_801C2924[effect->unk18];
    SCRATCH_MODEL->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    SCRATCH_MODEL->uvOffset = 0;
    SCRATCH_MODEL->color = 0;
    SCRATCH_MODEL->tpage = 0;
    SCRATCH_MODEL->clut = 0;
    SCRATCH_MODEL->model = model;
    frame = effect->AnimationFrame;
    if (frame < 8) {
        color = 0x1000 - (frame << 9);
        SCRATCH_MODEL->color = color;
    }
    SetFarColor(0, 0, 0);
    D_801DA954 = func_800D29D4(SCRATCH_MODEL, g_cDb->unk70, 0xC, D_801DA954);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unkC += effect->unkE;
        effect->unk10 -= effect->unk12;
        if ((s16)effect->unk10 < 0) {
            effect->unk10 = 0;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B054C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    s16 frame;
    s32 frameDelta;
    ModelRenderDesc* spad;

    rot.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vy = effect->unkC;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = (s32)effect->Pos.vx;
    matrix.t[1] = (s32)effect->Pos.vy;
    matrix.t[2] = (s32)effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s32)(s16)effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    spad = (ModelRenderDesc*)0x1F800000;
    spad->model = D_801C2934[effect->unk18];
    spad->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    spad->uvOffset = 0;
    spad->color = 0;
    spad->tpage = 0;
    spad->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 4) {
        frameDelta = frame - 4;
        spad->color = frameDelta << 9;
        if ((s16)(frameDelta << 9) > 0x1000) {
            spad->color = 0x1000;
        }
    }
    SetFarColor(0, 0, 0);
    D_801DA954 = func_800D29D4(spad, (u32**)g_cDb->unk70, 0xC, D_801DA954);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        u16 nextFrame = effect->AnimationFrame;
        u16 nextRot = effect->unkC;
        u16 rotStep = effect->unkE;
        u16 nextScale = effect->unk10;
        u16 scaleStep = effect->unk12;
        nextFrame += 1;
        nextRot += rotStep;
        nextScale += scaleStep;
        effect->unkC = nextRot;
        effect->unk10 = nextScale;
        effect->AnimationFrame = nextFrame;
    }
}

typedef struct {
    /* 0x00 */ u8 bytes[8];
} Block;

void func_801B037C(void);
void func_801B054C();
extern s16 D_801C2944[];

void func_801B0720(void) {
    DethfoData* effect;
    DethfoData* spawn;
    s16 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        step = effect->unk18;
        if (effect->AnimationFrame == D_801C2944[step]) {
            if (step < 8) {
                if (step < 4) {
                    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B037C)];
                    *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
                    spawn->unkC = 0;
                    spawn->unkE = effect->unkE;
                    spawn->unk10 = effect->unk10;
                    spawn->unk12 = effect->unk12;
                    spawn->unk18 = effect->unk18;
                } else {
                    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B054C)];
                    *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
                    spawn->unkC = 0x200;
                    spawn->unkE = effect->unkE;
                    spawn->unk10 = effect->unk14;
                    spawn->unk12 = effect->unk16;
                    spawn->unk18 = effect->unk18 - 4;
                }
                effect->unk18 = (u16)effect->unk18 + 1;
            }
        }
        if (effect->AnimationFrame == 0x37) {
            func_800D5774((u32)D_801DA95C);
        }
        if (effect->AnimationFrame >= 0x3C) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B08E0(void) {
    DethfoData* mainEffect;
    DethfoData* subEffect;
    DethfoData* slots;

    mainEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    mainEffect->StartFrame = -1;
    mainEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0720)];
    slots = g_BattleEffectSlots;
    BattleGetPartPosition(D_801DA95C, g_BattleModels[D_801DA95C].boneIndices[0], &mainEffect->Pos);
    mainEffect->unk10 = 0x1000;
    mainEffect->unkC = 0;
    mainEffect->unk14 = 0;
    mainEffect->unk18 = 0;
    mainEffect->unkE = -0x120;
    mainEffect->unk12 = 0x155;
    mainEffect->unk16 = (s16)mainEffect->unk10 / 12;
    subEffect = &slots[BattleEffectRegister(func_801B01D8)];
    subEffect->Pos = mainEffect->Pos;
    subEffect->unk10 = 0x1333;
    subEffect->unkC = 0;
    subEffect->unk14 = 0;
    subEffect->unkE = 0x20;
    subEffect->unk12 = 0x199;
    subEffect->unk16 = (s16)subEffect->unk10 / 12;
}

void func_801B0A54(s32 targetMask) {
    s32 i;
    s32 count;

    D_801DA958 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0B20, 0, 0, 0);
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801DA95C = i;
            }
        }
    }
    BattleEffectRegister(func_801B08E0);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x130);
}
