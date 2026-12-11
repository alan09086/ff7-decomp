//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern ModelRenderDesc D_801C48FC;
extern MATRIX D_801C490C;
extern MATRIX* D_801C492C;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 unkC; // inferred
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10; // inferred
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16; // inferred
    /* 0x18 */ s16 unk18; // inferred
    /* 0x1A */ char pad1A[2];
} AlexParticle; // size = 0x1C
typedef void (*AlexParticleCallback)(AlexParticle* particle);
extern AlexParticle D_801E4B98[];
extern AlexParticleCallback D_801E6178[];

extern u8 D_801C4994[2][0x10000];
extern void* D_801E4994;
extern BattleSpriteDesc D_801C4930;
extern BattleSpriteDesc D_801C4940;
typedef struct {
    SVECTOR pos;
    MATRIX matrix;
} FullcareWork;
extern FullcareWork* D_801C4950;

extern s32 D_801E6494[];
extern ModelRenderDesc D_801C4954;
extern MATRIX D_801C4964;
extern RECT D_801C4984;
extern s32 D_801C498C;
extern MATRIX* D_801C4990;
extern u16 D_801E4998[16][16];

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
    u8 bytes[8];
} BarrierBlock;

extern BarrierData g_BattleEffectSlots[];

void func_801B0D04(void);
void func_801B1034(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1034(targetMask, callbackArg); }

static void func_801B0020(void) {
    s32 i;
    s32* slot;

    for (i = 199, slot = D_801E6494; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

static AlexParticle* func_801B0044(AlexParticleCallback callback) {
    s32 i;
    AlexParticle* particle;

    for (i = 0, particle = D_801E4B98; i < 200; particle++, i++) {
        if (D_801E6178[i] == 0) {
            D_801E6178[i] = callback;
            D_801E4B98[i].StartFrame = 0;
            D_801E4B98[i].AnimationFrame = 0;
            return particle;
        }
    }
    return NULL;
}

void func_801B00BC(void) {
    s32 activeCount;
    s32 i;
    BarrierData* effect;

    activeCount = 0;
    i = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (; i < 200; i++) {
        if (D_801E6178[i] != NULL) {
            D_801E6178[i](&D_801E4B98[i]);
            switch (D_801E4B98[i].StartFrame) {
            case -1:
                D_801E6178[i] = NULL;
                break;
            default:
                activeCount++;
                break;
            }
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B01B4(void) {
    BarrierData* effect;
    s16 frame;
    s32 scale;
    s16 offset;
    VECTOR* pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        scale = (frame << 0xC) / 15;
        offset = ((s32)(scale * 0x780) >> 0xC) + 0x80;
        D_801C490C.m[2][1] = offset;
        D_801C490C.m[1][2] = offset;
        D_801C490C.m[0][0] = offset;
        D_801C48FC.color = scale;
    } else {
        effect->StartFrame = -1;
        return;
    }
    pos = (VECTOR*)D_801C490C.t;
    pos->vx = effect->TargetIndex;
    pos->vy = 0;
    pos->vz = effect->Pos.vx;
    CompMatrix(&g_BattleWorldView.m, &D_801C490C, D_801C492C);
    SetRotMatrix(D_801C492C);
    SetTransMatrix(D_801C492C);
    SetFarColor(0, 0, 0);
    D_801E4994 = func_800D29D4(&D_801C48FC, g_cDb->unk70, 0xC, D_801E4994);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0324(void) {
    BarrierData* effect;
    BarrierData* spawn;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame % 5 == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B01B4)];
            *(BarrierBlock*)&spawn->TargetIndex = *(BarrierBlock*)&effect->TargetIndex;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0410(AlexParticle* effect) {
    s32 frame;
    s32 value;

    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        value = 0x80;
        D_801C4930.r = D_801C4930.g = D_801C4930.b = value;
    } else if ((frame -= 0xA) < 5) {
        value = ((s32)-(((frame << 0xC) / 5) << 7) >> 0xC) - 0x80;
        D_801C4930.r = D_801C4930.g = D_801C4930.b = value;
    } else {
        effect->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&effect->Pos, effect->unk14, 0);
    D_801E4994 = BattleEffectSpriteAdd(&D_801C4930, (u32**)g_cDb->unk70, 0xC, D_801E4994);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (s16)((u16)effect->AnimationFrame + 1);
        effect->Pos.vy = (u16)(effect->Pos.vy + effect->unkE);
        effect->unkE = (u16)(((s16)effect->unkE * 0x1F) >> 5);
    }
}

void func_801B0528(void) {
    AlexParticle* particle;
    BarrierData* effect;
    s16 frame;
    s32 offsetY;
    s32 rnd;
    s32 speed;
    s32 angle;
    s32 radius;
    s32 color;
    s32 i;
    s32 base;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            particle = PS1_NULL_SLOT(func_801B0044(func_801B0410));
            rnd = rand();
            radius = rnd % 1000;
            angle = rand() & 0xFFF;
            offsetY = radius * rsin(angle);
            particle->Pos.vx = (u16)effect->TargetIndex + (offsetY >> 0xC);
            particle->Pos.vy = 0;
            particle->Pos.vz = (u16)effect->Pos.vx + ((s32)(radius * rcos(angle)) >> 0xC);
            speed = rand();
            particle->unkE = -((speed % 200) + 0xC8);
            base = rand();
            color = base;
            if (color < 0) {
                base = color + 0x3FF;
            }
            i += 1;
            particle->unk14 = (color - ((base >> 0xA) << 0xA)) + 0x400;
        } while (i < 3);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06C8(AlexParticle* effect) {
    s32 step;
    s32 shade;

    step = effect->AnimationFrame;
    if (step < 5) {
        shade = (u32)((step << 0xC) / 5) >> 5;
        D_801C4940.r = D_801C4940.g = D_801C4940.b = shade;
    } else {
        step -= 5;
        if (step < 0x19) {
            shade = 0x80;
            D_801C4940.r = D_801C4940.g = D_801C4940.b = shade;
        } else {
            step -= 0x19;
            if (step < 5) {
                shade = ((s32)-(((step << 0xC) / 5) << 7) >> 0xC) - 0x80;
                D_801C4940.r = D_801C4940.g = D_801C4940.b = shade;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    RotMatrixYXZ((SVECTOR*)&effect->unkC, &D_801C4950->matrix);
    D_801C4950->pos.vx = (s16)effect->unk16;
    D_801C4950->pos.vz = 0;
    D_801C4950->pos.vy = 0;
    ApplyMatrixSV(&D_801C4950->matrix, &D_801C4950->pos, &D_801C4950->pos);
    D_801C4950->pos.vx = (u16)D_801C4950->pos.vx + effect->Pos.vx;
    D_801C4950->pos.vy = (u16)D_801C4950->pos.vy + effect->Pos.vy;
    D_801C4950->pos.vz = (u16)D_801C4950->pos.vz + effect->Pos.vz;
    BattleSetBillboardMatrix(&D_801C4950->pos, effect->unk14, 0);
    D_801E4994 = BattleEffectSpriteAdd(&D_801C4940, (u32**)g_cDb->unk70, 0xC, D_801E4994);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->Pos.vy += effect->unk18;
        effect->unkC += 0x12;
        effect->unkE += 0x45;
        effect->unk10 += 0x78;
    }
}

void func_801B06C8(AlexParticle* effect);
s32 rand(void);

void func_801B089C(void) {
    AlexParticle* particle;
    BarrierData* effect;
    s16 frame;
    s32 offsetY;
    s32 radius;
    s32 angle;
    s32 color;
    s32 base;
    s32 i;
    u16 targetIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            particle = PS1_NULL_SLOT(func_801B0044(func_801B06C8));
            radius = (rand() % 2500) + 0x1F4;
            angle = rand() & 0xFFF;
            offsetY = radius * rsin(angle);
            targetIndex = (u16)effect->TargetIndex;
            particle->Pos.vy = -0xBB8;
            particle->Pos.vx = targetIndex + (offsetY >> 0xC);
            particle->Pos.vz = (u16)effect->Pos.vx + ((s32)(radius * rcos(angle)) >> 0xC);
            particle->unkC = rand() & 0xFFF;
            particle->unkE = rand() & 0xFFF;
            particle->unk10 = rand() & 0xFFF;
            base = rand();
            color = base;
            if (color < 0) {
                base = color + 0x3FF;
            }
            i += 1;
            particle->unk14 = (color - ((base >> 0xA) << 0xA)) + 0x400;
            particle->unk16 = (rand() % 190) + 0xA;
            particle->unk18 = (rand() % 50) + 0x23;
        } while (i < 3);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0AB4(void) {
    BarrierData* effect;
    s32 frame;
    s32 scale;
    s32 color;
    s16 nextFrame;
    long* translation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801C4964.m[2][2] = 0x1000;
        D_801C4964.m[0][0] = 0x1000;
        color = (frame << 0xC) / 10;
        D_801C4954.color = 0x1000 - color;
    } else {
        frame -= 0xA;
        if (frame < 0x28) {
            color = (frame << 0xC) / 40;
            scale = ((s32)-(color << 0xC) >> 0xC) + 0x1000;
            D_801C4964.m[2][2] = scale;
            D_801C4964.m[0][0] = scale;
            if (frame < 0x14) {
                D_801C4954.color = 0;
            } else {
                color = ((frame - 0x14) << 0xC) / 20;
                D_801C4954.color = color;
            }
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    translation = D_801C4964.t;
    *translation = effect->TargetIndex;
    D_801C4964.t[1] = 0;
    D_801C4964.t[2] = (s32)effect->Pos.vx;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)((u8*)translation - 0x14), D_801C4990);
    SetRotMatrix(D_801C4990);
    SetTransMatrix(D_801C4990);
    SetFarColor(0, 0, 0);
    D_801E4994 = func_800D29D4(&D_801C4954, g_cDb->unk70, 0xC, D_801E4994);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        BattleEnqueueLoadImage(&D_801C4984, D_801E4998[nextFrame & 0xF]);
    } else {
        BattleEnqueueLoadImage(&D_801C4984, D_801E4998[D_801C498C & 0xF]);
        D_801C498C += 1;
    }
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_801B089C();
void func_801B0AB4();
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;

void func_801B0D04(void) {
    BarrierData* next;
    BarrierData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_800F5B70 = 0;
            D_800F5B71 = 0;
            D_800F5B72 = 0;
            BattleFixedPointRampUpdateInit(0x800, 5);
        }
        if (effect->AnimationFrame == 5) {
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0324)];
            *(BarrierBlock*)&next->TargetIndex = *(BarrierBlock*)&effect->TargetIndex;
        }
        if (effect->AnimationFrame == 0xA) {
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0528)];
            *(BarrierBlock*)&next->TargetIndex = *(BarrierBlock*)&effect->TargetIndex;
        }
        if (effect->AnimationFrame == 0xF) {
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B089C)];
            *(BarrierBlock*)&next->TargetIndex = *(BarrierBlock*)&effect->TargetIndex;
        }
        if (effect->AnimationFrame == 0x19) {
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AB4)];
            *(BarrierBlock*)&next->TargetIndex = *(BarrierBlock*)&effect->TargetIndex;
        }
        if (effect->AnimationFrame == 0x23) {
            func_800D5774((u32)effect->StartFrame);
        }
        frame = effect->AnimationFrame;
        if (frame == 0x4B) {
            BattleFixedPointRampUpdateInit(0, 5);
            if (effect->AnimationFrame == frame) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0EF8(s32 target, s32 callbackArg) {
    TearsData* effect;

    effect = (TearsData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0D04)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

static void func_801B0F78(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E4994 = D_801C4994[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 3) {
        effect->StartFrame = -1;
    }
}

extern u16 D_801B10F0[16];

void func_801B0FD8(void) {
    s32 row;
    s32 col;
    u16* table;

    table = D_801B10F0;
    for (row = 0; row < 16; row++) {
        for (col = 0; col < 16; col++) {
            D_801E4998[row][col] = table[(col + row) & 0xF];
        }
    }
}

void func_801B00BC(void);
extern u_long D_801B10DC[];

void func_801B1034(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B10DC, 0, 0, 0);
    func_801B0FD8();
    BattleEffectRegister(func_801B0F78);
    func_801B0020();
    BattleEffectRegister(func_801B00BC);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0EF8);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x1FE);
}
