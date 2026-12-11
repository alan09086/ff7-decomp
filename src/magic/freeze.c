//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;

typedef struct {
    u8 bytes[8];
} FreezeBlock; // size:0x8

extern CVECTOR D_800F5B70;
extern s32 D_801E5F34;
void func_801B10B0(void);
void func_801B0FC4(void);

extern SpriteRenderDesc D_801D5E28;
extern ModelRenderDesc D_801D5E34;
extern MATRIX D_801D5E44;
extern ModelRenderDesc D_801D5E94;
extern MATRIX D_801D5EA4;
extern ModelRenderDesc D_801D5E64;
extern MATRIX D_801D5E74;
extern ModelRenderDesc D_801D5EC4;
extern MATRIX D_801D5ED4;
extern ModelRenderDesc D_801D5EF4;
extern MATRIX D_801D5F04;
extern u8 D_801D5F30[2][0x8000];
extern void* D_801E5F30;
extern JinraiData g_BattleEffectSlots[];
extern u_long D_801B1840[];
extern SVECTOR D_801E5F38;
void func_801B16BC(s32 target, s32 callbackArg);
static void func_801B1770(void);

void func_801B17D0(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B17D0(targetMask, callbackArg); }

void func_801B0020(void) {
    JinraiData* effect;
    s16 animFrame;
    s16 frame;
    s32 elapsed;
    s32 phaseFrame;
    s32 shade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = effect->AnimationFrame;
    if (animFrame < 5) {
        shade = (animFrame << 7) / 5;
    } else {
        shade = 0x80;
    }
    D_801D5E28.color.b = shade;
    D_801D5E28.color.g = shade;
    D_801D5E28.color.r = shade;
    frame = effect->AnimationFrame;
    elapsed = frame + effect->StartFrame;
    if (elapsed < 0x19) {
        if (D_80062D98 == 0) {
            effect->SourcePos.vy = (u16)effect->SourcePos.vy + ((s32)(rsin((frame << 0xC) / 40) * 0x46) >> 0xC);
        }
    } else {
        phaseFrame = elapsed - 0x19;
        if (phaseFrame < 5) {
            if (phaseFrame == 0) {
                effect->Pos.vx = (D_801E5F38.vx - effect->SourcePos.vx) / 5;
                effect->Pos.vy = (D_801E5F38.vy - effect->SourcePos.vy) / 5;
                effect->Pos.vz = (D_801E5F38.vz - effect->SourcePos.vz) / 5;
            }
            if (D_80062D98 == 0) {
                effect->SourcePos.vx = (u16)effect->SourcePos.vx + (u16)effect->Pos.vx;
                effect->SourcePos.vy = (u16)effect->SourcePos.vy + (u16)effect->Pos.vy;
                effect->SourcePos.vz = (u16)effect->SourcePos.vz + (u16)effect->Pos.vz;
            }
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->SourcePos, (s32)effect->unk14, 0);
    D_801E5F30 = func_800D4D90(&D_801D5E28, (u32**)g_cDb->unk70, 0xC, D_801E5F30);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0020();
s32 rand();

void func_801B026C(void) {
    JinraiData* effect;
    JinraiData* spawn;
    SVECTOR* rot;
    VECTOR* trans;
    MATRIX* matrix;
    s32* transFlag;
    s32 i;
    s32 rnd;
    s32 rotX;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        matrix = (MATRIX*)0x1F800000;
        rot = (SVECTOR*)0x1F800020;
        trans = (VECTOR*)0x1F800028;
        transFlag = (s32*)0x1F800038;
        i = 0;
        do {
            i += 1;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            spawn->StartFrame = (u16)effect->AnimationFrame;
            rnd = rand();
            rot->vx = 0;
            rotX = (rnd % 3000) + 0x7D0;
            rot->vy = rand() & 0xFFF;
            rot->vz = 0x100 - (rand() % 2560);
            RotMatrixYXZ(rot, matrix);
            matrix->t[0] = D_801E5F38.vx;
            matrix->t[1] = D_801E5F38.vy;
            matrix->t[2] = D_801E5F38.vz;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            rot->vx = rotX;
            rot->vy = 0;
            rot->vz = 0;
            RotTrans(rot, trans, transFlag);
            spawn->SourcePos.vx = (u16)trans->vx;
            spawn->SourcePos.vy = (u16)trans->vy;
            spawn->SourcePos.vz = (u16)trans->vz;
            spawn->unk14 = (rand() % 3328) + 0x500;
        } while (i < 3);
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame >= 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04B8(void) {
    JinraiData* effect;
    MATRIX* scratch;
    s32* sourceSlot;
    s32 phase;

    scratch = (MATRIX*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    phase = effect->AnimationFrame;
    if (phase < 5) {
        D_801D5E34.flags = 0x88;
        D_801D5E34.color = (-(phase << 0xC) / 5) + 0x1000;
    } else {
        phase -= 5;
        if (phase < 0x28) {
            D_801D5E34.flags = 0x80;
            D_801D5E34.color = 0;
        } else {
            phase -= 0x28;
            if (phase < 0xF) {
                D_801D5E34.flags = 0x88;
                D_801D5E34.color = (phase << 0xC) / 15;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    sourceSlot = &D_801D5E44.t[0];
    *sourceSlot = (s32)effect->SourcePos.vx;
    D_801D5E44.t[1] = (s32)effect->SourcePos.vy;
    D_801D5E44.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)(sourceSlot - 5), scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    D_801E5F30 = func_800D29D4(&D_801D5E34, (u32**)g_cDb->unk70, 0xC, D_801E5F30);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B067C(void) {
    SVECTOR sxy;
    s32 p;
    s32 flag;
    s32 offsetX;
    s32 offsetY;
    s32 scale;
    JinraiData* effect;
    s32* translate;
    MATRIX* matrix;
    s16 animFrame;
    s32 subFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = effect->AnimationFrame;
    if (animFrame < 4) {
        D_801D5E64.color = 0;
        scale = (animFrame * 0x440) + 0x400;
    } else {
        subFrame = animFrame - 4;
        if (subFrame < 4) {
            D_801D5E64.color = subFrame << 10;
            scale = 0x1500;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&effect->SourcePos, (long*)&sxy, &p, &flag);
    ReadGeomOffset(&offsetX, &offsetY);
    translate = &D_801D5E74.t[0];
    *translate = (sxy.vx - offsetX) << 5;
    D_801D5E74.t[1] = (sxy.vy - offsetY) << 5;
    matrix = (MATRIX*)(translate - 5);
    D_801D5E74.t[2] = ReadGeomScreen() << 5;
    matrix->m[0][0] = D_801D5E74.m[1][1] = D_801D5E74.m[2][2] = scale;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    D_801E5F30 = func_800D29D4(&D_801D5E64, (u32**)&g_cDb->unk4080[1], 0, D_801E5F30);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0828(void) {
    JinraiData* effect;
    s32 scale;
    s16 frame;
    s32 subFrame;
    MATRIX* scratch = (MATRIX*)0x1F800000;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801D5E94.color = 0;
    } else {
        subFrame = frame - 0xA;
        if (subFrame < 5) {
            D_801D5E94.color = (subFrame << 0xC) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = (effect->AnimationFrame << 8) + 0x100;
    D_801D5EA4.m[0][0] = D_801D5EA4.m[2][2] = scale;
    D_801D5EA4.m[1][1] = ((effect->AnimationFrame * 0x700) / 15) + 0x100;
    D_801D5EA4.t[0] = (s32)effect->SourcePos.vx;
    D_801D5EA4.t[1] = (s32)effect->SourcePos.vy;
    D_801D5EA4.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801D5EA4, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    D_801E5F30 = func_800D29D4(&D_801D5E94, (u32**)g_cDb->unk70, 0xC, D_801E5F30);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0828(void);
extern SVECTOR D_801E5F38;

void func_801B09D4(void) {
    JinraiData* effect;
    JinraiData* spawn;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame % 5 == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0828)];
            spawn->SourcePos.vx = (u16)D_801E5F38.vx;
            spawn->SourcePos.vy = 0;
            spawn->SourcePos.vz = (u16)D_801E5F38.vz;
        }
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame >= 5) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0AC0(void) {
    JinraiData* effect;
    MATRIX* scratch;
    s32* translation;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scratch = (MATRIX*)0x1F800000;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801D5EC4.flags = MODEL_DEPTH_CUE;
        D_801D5EC4.color = 0;
        D_801D5ED4.m[0][0] = D_801D5ED4.m[1][1] = D_801D5ED4.m[2][2] = effect->AnimationFrame * 0x90 + 0x80;
    } else {
        frame -= 5;
        if (frame < 30) {
            D_801D5EC4.flags = MODEL_DEPTH_CUE;
            D_801D5EC4.color = 0;
            D_801D5ED4.m[0][0] = D_801D5ED4.m[1][1] = D_801D5ED4.m[2][2] = 0x350;
        } else {
            frame -= 30;
            if (frame < 15) {
                D_801D5EC4.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
                D_801D5ED4.m[0][0] = D_801D5ED4.m[1][1] = D_801D5ED4.m[2][2] = 0x350;
                D_801D5EC4.color = (frame << 12) / 15;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    translation = &D_801D5ED4.t[0];
    *translation = effect->SourcePos.vx;
    D_801D5ED4.t[1] = effect->SourcePos.vy;
    D_801D5ED4.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)(translation - 5), scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    SetFarColor(0, 0, 0);
    D_801E5F30 = func_800D29D4(&D_801D5EC4, g_cDb->unk70, 12, D_801E5F30);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0CA8(void) {
    JinraiData* effect;
    MATRIX* spad;
    s16 animFrame;
    s32 frame;
    s32 position;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    spad = (MATRIX*)0x1F800000;
    animFrame = effect->AnimationFrame;
    if (animFrame < 3) {
        D_801D5EF4.color = 0;
    } else {
        frame = animFrame - 3;
        if (frame < 10) {
            D_801D5EF4.color = (frame << 12) / 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801D5F04.m[0][0] = D_801D5F04.m[2][2] = effect->unk14;
    position = effect->SourcePos.vx;
    D_801D5F04.t[0] = position;
    position = effect->SourcePos.vy;
    D_801D5F04.t[1] = position;
    position = effect->SourcePos.vz;
    D_801D5F04.t[2] = position;
    CompMatrix(&g_BattleWorldView.m, &D_801D5F04, spad);
    SetRotMatrix(spad);
    SetTransMatrix(spad);
    SetFarColor(0, 0, 0);
    D_801E5F30 = func_800D29D4(&D_801D5EF4, (u_long**)g_cDb->unk70, 0xC, D_801E5F30);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->unk14 = (u16)effect->unk14 + (u16)effect->unk16;
        effect->unk16 = (s16)((s32)(effect->unk16 * 0x95) >> 8);
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B0CA8(void);

void func_801B0E44(void) {
    JinraiData* effect;
    JinraiData* spawn;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame % 3 == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CA8)];
            spawn->SourcePos.vx = (u16)effect->SourcePos.vx;
            spawn->SourcePos.vy = -((rand() % 2180) + 0x140);
            spawn->SourcePos.vz = (u16)effect->SourcePos.vz;
            spawn->unk14 = (rand() % 768) + 0x400;
            spawn->unk16 = (rand() % 256) + 0x300;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame >= 9) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801D5F2C;
extern u8 D_801D5114[];
void func_801B0FC4(void) {
    JinraiData* effect;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, effect->unk14, 0);
    frameSlot = &D_801D5F2C;
    *frameSlot = effect->AnimationFrame;
    D_801E5F30 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801E5F30);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->SourcePos.vx += effect->Pos.vx;
        effect->SourcePos.vy += effect->Pos.vy;
        effect->SourcePos.vz += effect->Pos.vz;
        if (effect->AnimationFrame >= D_801D5114[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B10B0(void) {
    JinraiData* effect;
    JinraiData* particle;
    s32 angle;
    s32 radius;
    s32 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FC4)];
            angle = rand() & 0xFFF;
            radius = rand() % 500 + 1000;
            particle->SourcePos.vx = (u16)effect->SourcePos.vx + ((rsin(angle) * radius) >> 12);
            particle->SourcePos.vy = -(rand() % 2500 + 500);
            particle->SourcePos.vz = (u16)effect->SourcePos.vz + ((rcos(angle) * radius) >> 12);
            particle->Pos.vx = 0;
            particle->Pos.vy = 50;
            particle->Pos.vz = 0;
            particle->unk14 = rand() % 10240 + 4096;
        }
        for (i = 0; i < 3; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FC4)];
            angle = rand() & 0xFFF;
            radius = rand() % 500 + 1000;
            particle->SourcePos.vx = (u16)effect->SourcePos.vx + ((rsin(angle) * radius) >> 12);
            particle->SourcePos.vy = 0;
            particle->SourcePos.vz = (u16)effect->SourcePos.vz + ((rcos(angle) * radius) >> 12);
            particle->Pos.vx = (u32)(rsin(angle) * 65) >> 11;
            particle->Pos.vy = 0;
            particle->Pos.vz = (u32)(rcos(angle) * 65) >> 11;
            particle->unk14 = rand() % 10240 + 4096;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B13A8(void) {
    JinraiData* effect;
    JinraiData* particle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleFixedPointRampUpdateInit(0x400, 4);
            D_800F5B70.r = 0;
            D_800F5B70.g = 0;
            D_800F5B70.b = 0x80;
        }
        if (effect->AnimationFrame == 4) {
            BattleAkaoCommand(0x21, BattlePositionToStereoPan(&D_801E5F38), 0x1C4, 0x1C5);
            BattleEffectRegister(func_801B026C);
        }
        if (effect->AnimationFrame == 0x22) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B04B8)];
            particle->SourcePos.vx = D_801E5F38.vx;
            particle->SourcePos.vy = -1400;
            particle->SourcePos.vz = D_801E5F38.vz;
            if (effect->AnimationFrame == 0x22) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B067C)];
                particle->SourcePos.vx = D_801E5F38.vx;
                particle->SourcePos.vy = -1400;
                particle->SourcePos.vz = D_801E5F38.vz;
            }
        }
        if (effect->AnimationFrame == 0x36) {
            BattleEffectRegister(func_801B09D4);
        }
        if (effect->AnimationFrame == 0x2C) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AC0)];
            particle->SourcePos.vx = D_801E5F38.vx;
            particle->SourcePos.vy = 0;
            particle->SourcePos.vz = D_801E5F38.vz;
        }
        if (effect->AnimationFrame == 0x4F) {
            *(FreezeBlock*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0E44)].SourcePos =
                *(FreezeBlock*)&effect->SourcePos;
        }
        if (effect->AnimationFrame == 0x27) {
            *(FreezeBlock*)&g_BattleEffectSlots[BattleEffectRegister(func_801B10B0)].SourcePos =
                *(FreezeBlock*)&effect->SourcePos;
        }
        if (effect->AnimationFrame == 0x4F) {
            func_800D5774(D_801E5F34);
        }
        if (effect->AnimationFrame == 0x5E) {
            BattleFixedPointRampUpdateInit(0, 4);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B13A8(void);
extern SVECTOR D_801E5F38;

void func_801B16BC(s32 target, s32 callbackArg) {
    JinraiData* effect;

    D_801E5F34 = target;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B13A8)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &D_801E5F38);
    *(FreezeBlock*)&effect->SourcePos = *(FreezeBlock*)&D_801E5F38;
}

static void func_801B1770(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E5F30 = D_801D5F30[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B17D0(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B1840, 0, 0, 0);
    BattleEffectRegister(func_801B1770);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B16BC);
}
