//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern ModelRenderDesc D_801BA280;
extern s16 D_801BA25C;
extern s32* D_801BA290[14];
extern s32* D_801BA2C8[4];
extern s32* D_801BA2D8[3];
extern s16 D_801BA2E4;
extern s16 D_801BA2E8[14];

extern SpriteRenderDesc D_801BA260;
extern SpriteAnim* D_801BA26C[];
extern SVECTOR D_801BA330[];
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
void func_801B01A4(void);

extern SpriteRenderDesc D_801BA31C;
extern SpriteAnim* D_801BA328[];

extern u_long D_801B13BC[];
void func_801B126C(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Target;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16; // inferred
    /* 0x18 */ s16 unk18; // inferred
    /* 0x1A */ u16 unk1A; // inferred
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} ScopeData; // size:0x20

extern u8 D_801BA3B0[2][0xC000];
extern void* D_801D23B0;
extern ScopeData g_BattleEffectSlots[];

extern EffectModel D_801B8FA8;

void func_801B1350(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B1350(targetMask, callbackArg);
    return &D_801B8FA8;
}

static void func_801B0028(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D23B0 = D_801BA3B0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0094(void) {
    SpriteRenderDesc* desc;
    u16* frameSlot;
    ScopeData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    frameSlot = &D_801BA260.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_801BA260.frameIndex = effect->AnimationFrame;
    desc->frames = D_801BA26C[effect->unk16];
    D_801D23B0 = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801D23B0);
    if (D_80062D98 == 0) {
        if (effect->unk16 == 2) {
            effect->Pos.vy = (u16)effect->Pos.vy - 0x64;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801BA26C[effect->unk16]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01A4(void) {
    MATRIX matrix;
    MATRIX view;
    void* transformData;
    SVECTOR start;
    SVECTOR end;
    SVECTOR direction;
    VECTOR scale;
    ScopeData* effect;
    ScopeData* child;
    SVECTOR* point;
    SVECTOR* trail;
    SVECTOR* first;
    SVECTOR* second;
    ModelRenderDesc* desc;
    s16* color;
    s32** models;
    s16 i;
    s16 j;
    s16 choice;
    s16 frame;
    s32 segment;
    s32 index;
    s32 flags;
    s32 fade;
    void* buffer;
    u_long** orderingTable;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 15) {
        i = 0;
        trail = D_801BA330;
        color = &D_801BA280.color;
        desc = (ModelRenderDesc*)((u8*)color - 10);
        for (; i < 14; i++) {
            segment = i;
            index = D_801BA25C + segment;
            // Add the ring offset first, as in the original address calculation.
            first = (SVECTOR*)((((index + 1) & 15) * sizeof(SVECTOR)) + (u_long)trail);
            start.vx = first->vx;
            start.vy = first->vy;
            start.vz = first->vz;
            second = (SVECTOR*)((((index + 2) & 15) * sizeof(SVECTOR)) + (u_long)trail);
            end.vx = second->vx;
            end.vy = second->vy;
            end.vz = second->vz;
            direction.vx = end.vx - start.vx;
            direction.vy = end.vy - start.vy;
            direction.vz = end.vz - start.vz;
            transformData = &direction;
            BattleMatrixFromDirection(transformData, &matrix);
            scale.vx = scale.vy = scale.vz = D_801BA2E8[segment];
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = start.vx;
            matrix.t[1] = start.vy;
            matrix.t[2] = start.vz;
            transformData = &view;
            CompMatrix(&g_BattleWorldView.m, &matrix, transformData);
            SetRotMatrix(transformData);
            SetTransMatrix(transformData);
            SetFarColor(0, 0, 0);
            fade = D_801BA2E4;
            *color = 4096 - (fade << 8);
            flags = MODEL_DEPTH_CUE;
            if (fade != 16) {
                flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            }
            ((ModelRenderDesc*)((u8*)color - 10))->flags = flags;
            if (segment == 0) {
                j = 0;
                models = D_801BA2C8;
                for (; j < 4;) {
                    desc->model = models[j];
                    buffer = func_800D29D4(desc, g_cDb->unk70, 12, D_801D23B0);
                    j = (u16)j + 1;
                    D_801D23B0 = buffer;
                }
                orderingTable = g_cDb->unk70;
                desc->model = D_801BA2D8[(s16)(effect->AnimationFrame % 3)];
                D_801D23B0 = func_800D29D4(desc, orderingTable, 12, buffer);
            } else {
                ((ModelRenderDesc*)((u8*)color - 10))->model = D_801BA290[segment];
                D_801D23B0 = func_800D29D4((ModelRenderDesc*)((u8*)color - 10), g_cDb->unk70, 12, D_801D23B0);
            }
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < (s16)effect->unk1A) {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Target.vx;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Target.vz;
            effect->Pos.vy = (u16)effect->Pos.vy + ((rsin(effect->AnimationFrame * 400) * 120) >> 12);
        } else {
            if (effect->unk18 != 800) {
                effect->unk18 += 80;
            }
            effect->Pos.vy = (s16)(effect->Pos.vy - 100) + ((rsin(effect->AnimationFrame << 9) * 50) >> 12);
        }
        if ((s16)effect->unk1A + 5 < effect->AnimationFrame) {
            choice = rand() % 14 + 1;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0094)];
            point = &D_801BA330[(D_801BA25C + choice) & 15];
            child->Pos.vx = point->vx;
            child->Pos.vy = point->vy;
            child->Pos.vz = point->vz;
            child->Pos.vx = (s16)(child->Pos.vx - 500) + rand() % 1000;
            child->Pos.vy = (s16)(child->Pos.vy - 500) + rand() % 1000;
            child->Pos.vz = (s16)(child->Pos.vz - 500) + rand() % 1000;
            child->unk16 = 2;
        }
        D_801BA330[D_801BA25C].vx = effect->Pos.vx + ((rsin(effect->AnimationFrame << 8) * effect->unk18) >> 12);
        D_801BA330[D_801BA25C].vz = effect->Pos.vz + ((rcos(effect->AnimationFrame << 8) * effect->unk18) >> 12);
        D_801BA330[D_801BA25C].vy = effect->Pos.vy;
        D_801BA25C = (D_801BA25C - 1) & 15;
        if ((u32)((u16)effect->AnimationFrame - 24) < 16) {
            D_801BA2E4++;
        }
        if ((s16)effect->unk1A + 50 < effect->AnimationFrame) {
            frame = --D_801BA2E4;
            if (frame == 0) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

extern ModelRenderDesc D_801BA304;
extern SVECTOR D_801BA314;

void func_801B081C(void) {
    VECTOR scale;
    MATRIX rotMatrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    MATRIX transMatrix;
    ScopeData* effect;
    s32 scaleValue;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BA314, &rotMatrix);
    scaleValue = effect->unk18 * 0x50;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotMatrix, &scale);
    rotMatrix.t[0] = effect->Pos.vx;
    rotMatrix.t[1] = effect->Pos.vy;
    rotMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &transMatrix);
    SetRotMatrix(&transMatrix);
    SetTransMatrix(&transMatrix);
    SetFarColor(0, 0, 0);
    D_801D23B0 = func_800D29D4(&D_801BA304, g_cDb->unk70, 0xC, D_801D23B0);
    if (D_80062D98 == 0) {
        effect->unk1A += 1;
        if (effect->AnimationFrame < 0x10) {
            effect->unk18 = (u16)effect->unk18 + 8;
        }
        if (effect->AnimationFrame >= 0x2D) {
            effect->unk18 = (u16)effect->unk18 - 8;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0994(void) {
    SVECTOR pos;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    ScopeData* effect;
    s16 frame;
    s32 phase;
    u8 brightness;
    void* buffer;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    pos.vx = (u16)effect->Pos.vx + ((s32)(rsin((s32)effect->unk14) * effect->unk18 * 8) >> 12);
    pos.vz = (u16)effect->Pos.vz + ((s32)(rcos((s32)effect->unk14) * effect->unk18 * 8) >> 12);
    pos.vy = 0;
    BattleSetBillboardMatrix(&pos, 0x3000, 0);
    phase = (s16)effect->unk1A;
    frameSlot = &D_801BA31C.frameIndex;
    *frameSlot = phase % 4;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    buffer = D_801D23B0;
    desc->frames = D_801BA328[(s16)effect->unk16];
    brightness = (u8)effect->unk18;
    D_801BA31C.color.b = brightness;
    D_801BA31C.color.g = brightness;
    D_801BA31C.color.r = brightness;
    D_801D23B0 = func_800D4D90(desc, g_cDb->unk70, 0xC, buffer);
    if (D_80062D98 == 0) {
        effect->unk1A += 1;
        if (effect->AnimationFrame < 0x10) {
            effect->unk18 = (u16)effect->unk18 + 8;
        }
        if (effect->AnimationFrame >= 0x2D) {
            effect->unk18 = (u16)effect->unk18 - 8;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0094(); // extern
s32 rand();           // extern

void func_801B0B4C(void) {
    ScopeData* spawn;
    ScopeData* effect;
    s16 angle;
    s16 next;
    s16 frame;
    s16 i;
    s32 rnd;
    s32 rndAdj;
    s32 randomOffset;
    s32 unk6Offset;
    s16 animFrame;
    u16 unk6;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            rnd = rand();
            rndAdj = rnd;
            if (rnd < 0) {
                rndAdj = rnd + 0xFFF;
            }
            angle = rnd - ((rndAdj >> 0xC) << 0xC);
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0094)];
            spawn->Pos.vx = (u16)effect->Pos.vx + ((s32)(rsin((s32)angle) * 0x190) >> 0xC);
            randomOffset = rand();
            animFrame = effect->AnimationFrame;
            unk6 = effect->Pos.vy;
            unk6Offset = (u16)unk6 + (animFrame * 0x1E);
            spawn->Pos.vy = ((randomOffset % 600) + unk6Offset) - 0x320;
            spawn->Pos.vz = (u16)effect->Pos.vz + ((s32)(rcos((s32)angle) * 0x190) >> 0xC);
            next = i + 1;
            i = next;
            spawn->unk16 = effect->unk16;
        } while (next < 2);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CE8(void) {
    SVECTOR delta;
    ScopeData* effect;
    ScopeData* spawn;
    s32 angle;
    s16 preservedAngle;
    u16 originZ;
    s32 cosine;
    SVECTOR* vertex;
    s16 distance;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            i = 0;
            angle = ratan2(effect->Target.vx - effect->Pos.vx, effect->Target.vz - effect->Pos.vz);
            preservedAngle = angle;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B01A4)];
            spawn->Pos.vx = (u16)effect->Pos.vx - ((rsin((s16)angle) * 4800) >> 12);
            cosine = rcos((s16)angle);
            originZ = effect->Pos.vz;
            spawn->Pos.vy = -1200;
            spawn->Pos.vz = originZ - ((cosine * 4800) >> 12);
            for (; i < 16; i++) {
                vertex = &D_801BA330[i];
                vertex->vx = spawn->Pos.vx;
                vertex->vy = spawn->Pos.vy;
                vertex->vz = spawn->Pos.vz;
            }
            delta.vx = (u16)effect->Target.vx - (u16)spawn->Pos.vx;
            delta.vz = (u16)effect->Target.vz - (u16)spawn->Pos.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            spawn->unk18 = 0;
            spawn->unk1A = distance / 200;
            spawn->Target.vx = (u32)(rsin(preservedAngle) * 25) >> 9;
            spawn->Target.vz = (u32)(rcos(preservedAngle) * 25) >> 9;
            spawn->Target.vy = 1000 / distance;
            effect->unk1A = spawn->unk1A + 10;
        }
        if (effect->AnimationFrame == 34) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&effect->Pos);
            g_AkaoCmd.params[1] = 0x69;
            AkaoExec();
        }
        if (effect->AnimationFrame == (s16)effect->unk1A) {
            i = 0;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B081C)];
            spawn->Pos.vx = effect->Target.vx;
            spawn->Pos.vy = effect->Target.vy;
            spawn->Pos.vz = effect->Target.vz;
            spawn->unk18 = 0;
            for (; i < 32; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0994)];
                spawn->Pos.vx = effect->Target.vx;
                spawn->Pos.vy = effect->Target.vy;
                spawn->Pos.vz = effect->Target.vz;
                spawn->unk16 = rand() % 2;
                spawn->unk1A = rand() % 4;
                spawn->unk18 = 0;
                spawn->unk14 = i * 128;
            }
            D_800F5B70 = D_800F5B71 = D_800F5B72 = 16;
            BattleFixedPointRampUpdateInit(0x1000, 10);
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&effect->Target);
            g_AkaoCmd.params[1] = 0x241;
            AkaoExec();
        }
        if (effect->AnimationFrame == (s16)effect->unk1A + 20) {
            func_800D5774(effect->unk1C);
        }
        if (effect->AnimationFrame == (s16)effect->unk1A + 40) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B4C)];
            BattleGetPartPosition(effect->unk1E, g_BattleModels[effect->unk1E].boneIndices[0], &spawn->Pos);
            spawn->unk16 = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&effect->Pos);
            g_AkaoCmd.params[1] = 0x1F;
            AkaoExec();
        }
        if (effect->AnimationFrame == (s16)effect->unk1A + 60) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B4C)];
            BattleGetPartPosition(effect->unk1E, g_BattleModels[effect->unk1E].boneIndices[0], &spawn->Pos);
            spawn->unk16 = 1;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&effect->Pos);
            g_AkaoCmd.params[1] = 8;
            AkaoExec();
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == (s16)effect->unk1A + 90) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B126C(s32 targetMask, s32 callbackArg) {
    ScopeData* effect;
    SVECTOR* pos;
    SVECTOR* modelPositions;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CE8)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[0], &effect->Pos);
    modelPositions = &g_BattleModels[0].rootTrans;
    pos = (SVECTOR*)((u8*)modelPositions + targetMask * sizeof(BattleModel));
    effect->Target.vx = pos->vx;
    effect->Target.vy = pos->vy;
    effect->Target.vz = pos->vz;
    effect->unk1E = (s16)callbackArg;
    effect->unk1C = (s16)targetMask;
    effect->unk1A = 0x12C;
}

void func_801B1350(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B13BC, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B126C);
}
