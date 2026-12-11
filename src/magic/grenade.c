//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"

#include "../battle/battle.h"

extern ModelRenderDesc D_801D4E30;
// The matrix is split at its diagonal entries in the original data symbols.
extern s16 D_801D4E40[4];
extern s16 D_801D4E48[4];
extern s16 D_801D4E50[2];
extern s32 D_801D4E54[];
extern s32 D_801D4E58[];
extern s32 D_801D4E5C[];

typedef struct {
    u8 bytes[8];
} JinraiBlock; // size:0x8
extern u8 D_801D4EB8[2][0x8000];
extern void* D_801E4EB8;
extern EffectModel D_801B0FDC;
extern u16 D_801D4E74;
extern u8 D_801D42B4[];

void func_801B0F60(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0F60(targetMask, callbackArg);
    return &D_801B0FDC;
}

extern ModelRenderDesc D_801D4DF0;
extern ModelRenderDesc D_801D4E00;
extern ModelRenderDesc D_801D4E10;
extern VECTOR D_801D4E20;
extern ModelRenderDesc D_801D4E78;
// The matrix is split at its diagonal entries in the original data symbols.
extern s16 D_801D4E88[4];
extern s16 D_801D4E90[4];
extern s16 D_801D4E98[2];
extern s32 D_801D4E9C[];
extern s32 D_801D4EA0[];
extern s32 D_801D4EA4[];
extern s32 D_801E4EBC;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s8 unk14; // inferred
    /* 0x15 */ s8 unk15; // inferred
    /* 0x16 */ s8 unk16; // inferred
    /* 0x17 */ char pad17[1];
    /* 0x18 */ s8 unk18; // inferred
    /* 0x19 */ s8 unk19; // inferred
    /* 0x1A */ s8 unk1A; // inferred
    /* 0x1B */ char pad1B[1];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData; // size = 0x20

extern JinraiData g_BattleEffectSlots[];

void func_801B0028(void) {
    JinraiData* effect;
    s16 animFrame;
    s32 phase;
    s16 fadeLevel;
    s32 scaleValue;
    VECTOR* scaleVec;
    MATRIX* matrix;

    scaleVec = (VECTOR*)0x1F800020;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = effect->AnimationFrame;
    matrix = (MATRIX*)0x1F800000;
    if (animFrame < 0xA) {
        D_801D4E10.color = 0;
        D_801D4E00.color = 0;
        D_801D4DF0.color = 0;
    } else {
        phase = animFrame - 0xA;
        if (phase < 0xA) {
            fadeLevel = (phase << 0xC) / 10;
            D_801D4E10.color = fadeLevel;
            D_801D4E00.color = fadeLevel;
            D_801D4DF0.color = fadeLevel;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrix(&effect->Pos, matrix);
    matrix->t[0] = effect->SourcePos.vx;
    matrix->t[1] = effect->SourcePos.vy;
    matrix->t[2] = effect->SourcePos.vz;
    scaleValue = (effect->AnimationFrame << 9) / 20;
    scaleVec->vz = scaleValue;
    scaleVec->vy = scaleValue;
    scaleVec->vx = scaleValue;
    D_801E4EBC = scaleValue;
    ScaleMatrix(matrix, scaleVec);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    D_801E4EB8 = func_800D29D4(&D_801D4DF0, g_cDb->unk70, 0xC, D_801E4EB8);
    D_801E4EB8 = func_800D29D4(&D_801D4E00, g_cDb->unk70, 0xC, D_801E4EB8);
    ScaleMatrix(matrix, &D_801D4E20);
    SetRotMatrix(matrix);
    D_801E4EB8 = func_800D29D4(&D_801D4E10, g_cDb->unk70, 0xC, D_801E4EB8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vy = (u16)effect->Pos.vy - 0x40;
    }
}

void func_801B0264(void) {
    JinraiData* slot;
    s16 frame;
    s32 frameRest;
    s16 scale;
    MATRIX* matrix;
    MATRIX* spadMatrix;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    spadMatrix = (MATRIX*)0x1F800000;
    if (frame < 0xA) {
        D_801D4E30.color = 0x800;
    } else {
        frameRest = frame - 0xA;
        if (frameRest < 0xA) {
            D_801D4E30.color = ((frameRest << 0xB) / 10) + 0x800;
        } else {
            slot->StartFrame = -1;
            return;
        }
    }
    scale = (slot->AnimationFrame << 0xA) / 20;
    D_801D4E50[0] = scale;
    D_801D4E48[0] = scale;
    matrix = (MATRIX*)D_801D4E40;
    matrix->m[0][0] = scale;
    D_801D4E54[0] = slot->SourcePos.vx;
    D_801D4E58[0] = slot->SourcePos.vy;
    D_801D4E5C[0] = slot->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, spadMatrix);
    SetRotMatrix(spadMatrix);
    SetTransMatrix(spadMatrix);
    D_801E4EB8 = func_800D29D4(&D_801D4E30, g_cDb->unk70, 0xC, D_801E4EB8);
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

extern u8 D_801D4E64;
extern u8 D_801D4E65;
extern u8 D_801D4E66;
extern u8 D_801D4E67;
extern u16 D_801D4E68;

void func_801B03EC(void) {
    JinraiData* effect;
    s16 animFrame;
    s32 phase;
    s8 fadeColor;
    s16* spad;
    MATRIX* matrix;
    VECTOR* scaleVec;
    s16 targetIndex;
    u16* frameSlot;

    spad = (s16*)0x1F800000;
    matrix = (MATRIX*)0x1F800008;
    scaleVec = (VECTOR*)0x1F800028;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = effect->AnimationFrame;
    if (animFrame < 0xA) {
        *(s32*)&D_801D4E64 = 0x2C808080;
    } else {
        phase = animFrame - 0xA;
        if (phase < 5) {
            D_801D4E67 = 0x2E;
            fadeColor = (-(phase << 7) / 5) - 0x80;
            D_801D4E66 = fadeColor;
            D_801D4E65 = fadeColor;
            D_801D4E64 = fadeColor;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    spad[0] = (u8)effect->unk14 << 4;
    spad[1] = (u8)effect->unk15 << 4;
    spad[2] = (u8)effect->unk16 << 4;
    RotMatrixYXZ((SVECTOR*)spad, matrix);
    matrix->t[0] = effect->SourcePos.vx;
    matrix->t[1] = effect->SourcePos.vy;
    matrix->t[2] = effect->SourcePos.vz;
    targetIndex = effect->TargetIndex;
    scaleVec->vz = targetIndex;
    scaleVec->vy = targetIndex;
    scaleVec->vx = targetIndex;
    ScaleMatrix(matrix, scaleVec);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    frameSlot = &D_801D4E68;
    *frameSlot = (u16)effect->StartFrame;
    D_801E4EB8 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801E4EB8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->SourcePos.vx = (u16)effect->SourcePos.vx + (u16)effect->Pos.vx;
        effect->SourcePos.vy = (u16)effect->SourcePos.vy + (u16)effect->Pos.vy;
        effect->SourcePos.vz = (u16)effect->SourcePos.vz + (u16)effect->Pos.vz;
        effect->Pos.vx = (effect->Pos.vx * 0xF) >> 4;
        effect->Pos.vy = ((effect->Pos.vy * 0xF) >> 4) + 0x32;
        effect->Pos.vz = (effect->Pos.vz * 0xF) >> 4;
        effect->unk14 = (u8)effect->unk14 + (u8)effect->unk18;
        effect->unk15 = (u8)effect->unk15 + (u8)effect->unk19;
        effect->unk16 = (u8)effect->unk16 + (u8)effect->unk1A;
    }
}

void func_801B03EC();

void func_801B0664(void) {
    JinraiData* effect;
    JinraiData* cursor;
    s16 animFrame;
    s32 randomValue;
    s32 targetRandom;
    s32 i;
    s32 adjusted;
    s16* spad;
    MATRIX* spadMatrix;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        spad = (s16*)0x1F800000;
        spadMatrix = (MATRIX*)0x1F800008;
        i = 0;
        do {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03EC)];
            *(JinraiBlock*)&effect->SourcePos = *(JinraiBlock*)&cursor->SourcePos;
            spad[0] = 0;
            spad[1] = rand() & 0xFFF;
            spad[2] = (rand() % 1536) - 0x300;
            RotMatrixYXZ((SVECTOR*)spad, spadMatrix);
            spad[0] = 0;
            randomValue = rand();
            spad[2] = 0;
            spad[1] = -((randomValue % 0x1F4) + 0x1F4);
            ApplyMatrixSV(spadMatrix, (SVECTOR*)spad, &effect->Pos);
            effect->unk16 = 0;
            effect->unk15 = 0;
            effect->unk14 = 0;
            effect->unk18 = rand() - 0x80;
            effect->unk19 = rand() - 0x80;
            effect->unk1A = rand() - 0x80;
            adjusted = rand();
            targetRandom = adjusted;
            if (targetRandom < 0) {
                adjusted = targetRandom + 0xFFF;
            }
            i += 1;
            effect->TargetIndex = (targetRandom - ((adjusted >> 0xC) << 0xC)) + 0x1000;
            effect->StartFrame = rand() % 3;
        } while (i < 7);
        animFrame = (u16)cursor->AnimationFrame + 1;
        cursor->AnimationFrame = animFrame;
        if (animFrame >= 6) {
            cursor->StartFrame = -1;
        }
    }
}

void func_801B0880(void) {
    JinraiData* effect;
    u16* frameSlot;
    SVECTOR* pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos = (SVECTOR*)0x1F800000;
    pos->vx = (u16)effect->SourcePos.vx + ((s32)(effect->Pos.vx * D_801E4EBC) >> 0xC);
    pos->vy = effect->SourcePos.vy;
    pos->vz = (u16)effect->SourcePos.vz + ((s32)(effect->Pos.vz * D_801E4EBC) >> 0xC);
    BattleSetBillboardMatrix(pos, effect->TargetIndex, 0);
    frameSlot = &D_801D4E74;
    *frameSlot = (u16)effect->AnimationFrame;
    D_801E4EB8 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801E4EB8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D42B4[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0880(void);
s32 rand();

void func_801B09A0(void) {
    JinraiData* cursor;
    JinraiData* effect;
    s16 animFrame;
    s32 angle;
    s32 cosValue;
    s32 i;
    s32 randomValue;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 4; i++) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0880)];
            *(JinraiBlock*)&effect->SourcePos = *(JinraiBlock*)&cursor->SourcePos;
            angle = rand() & 0xFFF;
            effect->Pos.vx = (s16)((u32)(rsin(angle) * 0x465) >> 8);
            effect->Pos.vy = 0;
            cosValue = rcos(angle);
            effect->Pos.vz = (s16)((u32)(cosValue * 0x465) >> 8);
            randomValue = rand(cosValue * 0x4B);
            effect->TargetIndex = randomValue % 0x800 + 0x1000;
        }
        animFrame = cursor->AnimationFrame + 1;
        cursor->AnimationFrame = animFrame;
        if (animFrame >= 0xF) {
            cursor->StartFrame = -1;
        }
    }
}

void func_801B0AFC(void) {
    JinraiData* cursor;
    s16* scale;
    s16 matrixScale;
    s16 animFrame;

    cursor = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = &D_801D4E78.color;
    *scale = (cursor->AnimationFrame << 0xC) / 10;
    matrixScale = (cursor->AnimationFrame << 0xD) / 10;
    D_801D4E98[0] = matrixScale;
    D_801D4E90[0] = matrixScale;
    D_801D4E88[0] = matrixScale;
    D_801D4E9C[0] = cursor->SourcePos.vx;
    D_801D4EA0[0] = cursor->SourcePos.vy;
    D_801D4EA4[0] = cursor->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)D_801D4E88, (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    SetFarColor(0, 0, 0);
    D_801E4EB8 = func_800D29D4((ModelRenderDesc*)((u8*)scale - 0xA), (u32**)&g_cDb->unk70, 0xC, D_801E4EB8);
    if (D_80062D98 == 0) {
        animFrame = (u16)cursor->AnimationFrame + 1;
        cursor->AnimationFrame = animFrame;
        if (animFrame >= 0xA) {
            cursor->StartFrame = -1;
        }
    }
}

void BattleFixedPointRampReconfigure(s16 divisor);
void func_800D5138(s16 divisor);
extern u8 D_80151233[];
extern s32 D_801D4EA8;

void func_801B0C64(void) {
    JinraiData* effect;
    JinraiData* spawn;
    u32 slotIndex;
    s32 flagOffset;
    u8 flagValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x28) {
            func_800D5138(1);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->SourcePos), 0xFA);
        }
        if (effect->AnimationFrame == 0x29) {
            BattleFixedPointRampReconfigure(3);
        }
        if (effect->AnimationFrame == 0x28) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AFC)];
            *(JinraiBlock*)&spawn->SourcePos = *(JinraiBlock*)&effect->SourcePos;
        }
        if (effect->AnimationFrame == 0x2B) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            *(JinraiBlock*)&spawn->SourcePos = *(JinraiBlock*)&effect->SourcePos;
            spawn->Pos.vx = 0;
            spawn->Pos.vy = 0;
            spawn->Pos.vz = 0;
            if (effect->AnimationFrame == 0x2B) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0264)];
                *(JinraiBlock*)&spawn->SourcePos = *(JinraiBlock*)&effect->SourcePos;
                if (effect->AnimationFrame == 0x2B) {
                    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0664)];
                    *(JinraiBlock*)&spawn->SourcePos = *(JinraiBlock*)&effect->SourcePos;
                    if (effect->AnimationFrame == 0x2B) {
                        spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B09A0)];
                        *(JinraiBlock*)&spawn->SourcePos = *(JinraiBlock*)&effect->SourcePos;
                    }
                }
            }
        }
        if (effect->AnimationFrame == 0x41) {
            slotIndex = 0;
            flagValue = 3;
            flagOffset = 0;
            do {
                if ((D_801D4EA8 >> slotIndex) & 1) {
                    func_800D5774(slotIndex);
                    D_80151233[flagOffset] = flagValue;
                }
                slotIndex += 1;
                flagOffset += 0x74;
            } while ((s32)slotIndex < 0xA);
            if (effect->AnimationFrame == 0x41) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0F00(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E4EB8 = D_801D4EB8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0C64(void);
extern u_long D_801B1E44[];

void func_801B0F60(s32 targetMask, s32 callbackArg) {
    s32 slotIndex;

    BattleSetLoadTimToVram(D_801B1E44, 0, 0, 0);
    BattleEffectRegister(func_801B0F00);
    slotIndex = BattleEffectRegister(func_801B0C64);
    D_801D4EA8 = targetMask;
    BattleEntityGetCenter(targetMask, &g_BattleEffectSlots[slotIndex].SourcePos);
}
