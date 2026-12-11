//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"

#include "../battle/battle.h"
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 RotationY;
    /* 0x16 */ char pad16[4];
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u8 D_801BCFD8[2][0x8000];
extern void* D_801CCFD8;
extern JinraiData g_BattleEffectSlots[];

extern SVECTOR D_801BCFB0;
extern ModelRenderDesc D_801BCFB8;
extern SVECTOR D_801BA1E8[122];
extern SVECTOR D_801BA5B8[122];
extern SVECTOR D_801B8C68[122];

extern EffectModel D_801BAA50;
extern u_long D_801B0CA4[];
extern s16 D_801BCFC8;
extern s16 D_801BCFCC[];
extern u8 D_801517F0[0x4E];
void func_801B08E8(void);

void func_801B0BD4(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0BD4(targetMask, callbackArg);
    return &D_801BAA50;
}

static void func_801B0028(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CCFD8 = D_801BCFD8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void* func_800C4FC8(s16 arg0, s32 arg1, s16 arg2);
extern void* D_80163C74;
extern s16 D_801BCFA0;
extern s16 D_801BCFA2;

void func_801B0088(void) {
    JinraiData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801BCFA0, 0, D_801BCFA2);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 5) {
            D_801BCFA0 = (s16)((u16)D_801BCFA0 + 0x18);
            D_801BCFA2 = (s16)((u16)D_801BCFA2 + 0x18);
        }
        if ((u32)((u16)effect->AnimationFrame - 5) < 5U) {
            D_801BCFA0 = (s16)((u16)D_801BCFA0 - 0x18);
        }
        if (effect->AnimationFrame >= 0xA) {
            D_801BCFA2 = (s16)((u16)D_801BCFA2 - 0x18);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

extern void* D_80163C74;
extern s32 D_801BA98C;
extern u16 D_801BCFAC;

void func_801B01AC(void) {
    JinraiData* effect;
    u16* frameBuf;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x4000, 0);
    frameBuf = &D_801BCFAC;
    *frameBuf = (u16)effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameBuf - 8), (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->SourcePos.vy = (u16)effect->SourcePos.vy + (u16)effect->Pos.vy;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801BA98C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0274(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    JinraiData* effect;
    JinraiData* particle;
    SVECTOR* start;
    SVECTOR* end;
    SVECTOR* vertex;
    SVECTOR* startVertices;
    SVECTOR* endVertices;
    SVECTOR* vertices;
    s16 i;
    s16 angle;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801BCFB0, &matrix);
    scale.vx = effect->Pos.vx;
    scale.vy = effect->Pos.vy;
    scale.vz = effect->Pos.vz;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801CCFD8 = func_800D29D4(&D_801BCFB8, g_cDb->unk70, 12, D_801CCFD8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 10) {
            if (effect->AnimationFrame < 5) {
                startVertices = D_801BA1E8;
                endVertices = D_801BA5B8;
                vertices = D_801B8C68;
                for (i = 0; i < 122; i++) {
                    start = startVertices + i;
                    end = endVertices + i;
                    vertex = vertices + i;
                    vertex->vx = start->vx + ((end->vx - start->vx) * (effect->AnimationFrame + 1)) / 5;
                    vertex->vy = start->vy + ((end->vy - start->vy) * (effect->AnimationFrame + 1)) / 5;
                    vertex->vz = start->vz + ((end->vz - start->vz) * (effect->AnimationFrame + 1)) / 5;
                }
            } else {
                effect->Pos.vy += 400;
            }
        }
        if (effect->AnimationFrame >= 10) {
            effect->Pos.vx -= 400;
            effect->Pos.vz -= 400;
            effect->Pos.vy += 200;
        } else {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01AC)];
            angle = rand() % 4096;
            particle->SourcePos.vx = effect->SourcePos.vx + ((rsin(angle) * 1500) >> 12);
            particle->SourcePos.vz = effect->SourcePos.vz + ((rcos(angle) * 1500) >> 12);
            particle->SourcePos.vy = -rand() % 1000;
            particle->Pos.vy = -400;
        }
        frame = ++effect->AnimationFrame;
        if (frame == 15) {
            effect->StartFrame = -1;
            startVertices = D_801BA1E8;
            vertices = D_801B8C68;
            for (i = 0; i < 122; i++) {
                start = startVertices + i;
                vertex = vertices + i;
                vertex->vx = start->vx;
                vertex->vy = start->vy;
                vertex->vz = start->vz;
            }
        }
    }
}

void BattleSpawnFloatingIconAtPart(s16 arg0, s32 arg1, s32 arg2);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0274(void);
extern u16 D_80151A46;
extern u16 D_80151A4C;
extern u16 D_80151A4E;
extern u16 D_80151A50;

void func_801B0650(void) {
    s32 unused[8]; // 32 bytes of frame that the function never uses
    JinraiData* effect;
    JinraiData* slot;
    s16 frame;
    s16 sourceZ;
    s16* event;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0xA) {
            event = BattleEventQueuePush(0xA);
            event[0] = effect->TargetIndex;
            event[8] = effect->unk1A;
            effect->Pos.vy = -0xD2;
            BattleSpawnFloatingIconAtPart(effect->TargetIndex, 0x23, 0x1000);
            func_800BBA84(0x15A, effect->CallbackArg, 0);
        }
        if (effect->AnimationFrame == 0xF) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0274)];
            slot->SourcePos.vx = (s16)*(u16*)((u8*)&D_80151A4C + effect->TargetIndex * 0xB9C);
            slot->SourcePos.vy = (s16)*(u16*)((u8*)&D_80151A4E + effect->TargetIndex * 0xB9C);
            sourceZ = (s16)*(u16*)((u8*)&D_80151A50 + effect->TargetIndex * 0xB9C);
            slot->Pos.vx = 0x7D0;
            slot->Pos.vy = 0x7D0;
            slot->Pos.vz = 0x7D0;
            slot->SourcePos.vz = sourceZ;
            BattleEffectRegister(func_801B0088);
            func_800BBA84(0xFA, effect->CallbackArg, 0);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1C) {
            effect->StartFrame = -1;
        }
        *(u16*)((u8*)&D_80151A4C + effect->CallbackArg * 0xB9C) = effect->SourcePos.vx;
        *(u16*)((u8*)&D_80151A4E + effect->CallbackArg * 0xB9C) = effect->SourcePos.vy;
        *(u16*)((u8*)&D_80151A50 + effect->CallbackArg * 0xB9C) = effect->SourcePos.vz;
        *(u16*)((u8*)&D_80151A46 + effect->CallbackArg * 0xB9C) = effect->RotationY;
    }
}

void func_801B08E8(void) {
    SVECTOR targetPos;
    s32 unused[4]; // 16 bytes of unused stack space in the original
    JinraiData* effect;
    JinraiData* spawn;
    u16* position;
    s16 angle;
    s16 radius;
    s16 frame;
    s32 target;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 54) {
            func_800BBA84(0x30, effect->CallbackArg, 0);
        }
        if (D_801BCFC8 < 6 && effect->AnimationFrame == D_801BCFCC[D_801BCFC8]) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0650)];
            spawn->CallbackArg = effect->CallbackArg;
            target = D_801517F0[D_801BCFC8];
            // Do-while wrapper around the spawn metadata.
            do {
                position = (u16*)&g_BattleModels[0].rootTrans;
                spawn->unk1A = D_801BCFC8;
                spawn->TargetIndex = target;
            } while (0);
            position = (u16*)((u8*)position + target * (s32)sizeof(g_BattleModels[0]));
            targetPos.vx = position[0];
            targetPos.vy = position[1];
            targetPos.vz = position[2];
            angle = ratan2(targetPos.vx - effect->SourcePos.vx, targetPos.vz - effect->SourcePos.vz) + 0x800;
            spawn->RotationY = angle;
            radius = (u16)g_BattleModels[target].collisionRadius + 3500;
            targetPos.vx += (rsin(angle) * radius) >> 12;
            spawn->SourcePos.vx = targetPos.vx;
            spawn->SourcePos.vy = 0;
            targetPos.vz += (rcos(angle) * radius) >> 12;
            spawn->SourcePos.vz = targetPos.vz;
            D_801BCFC8++;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 240) {
            g_BattleModels[effect->CallbackArg].rootTrans.vx = effect->SourcePos.vx;
            g_BattleModels[effect->CallbackArg].rootTrans.vy = effect->SourcePos.vy;
            g_BattleModels[effect->CallbackArg].rootTrans.vz = effect->SourcePos.vz;
            g_BattleModels[effect->CallbackArg].rootRot.vy = effect->RotationY;
            effect->StartFrame = -1;
        }
    }
}

void func_801B0BD4(s32 targetMask, s32 callbackArg) {
    JinraiData* effect;
    SVECTOR* source;

    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B0CA4, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B08E8)];
    effect->CallbackArg = callbackArg;
    effect->RotationY = g_BattleModels[callbackArg].rootRot.vy;
    source = &g_BattleModels[callbackArg].rootTrans;
    effect->SourcePos.vx = source->vx;
    effect->SourcePos.vy = source->vy;
    effect->SourcePos.vz = source->vz;
}
