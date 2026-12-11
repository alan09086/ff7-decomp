//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s16 D_801B501C;
extern SpriteRenderDesc D_801B5020;
extern SpriteAnim* D_801B502C[];

extern u_long D_801B0C3C[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0964(s32 target, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data; // size:0x20

extern u8 D_801B5060[2][0xC000];
extern void* D_801CD060;
extern Hari1000Data g_BattleEffectSlots[];

static void func_801B0000(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CD060 = D_801B5060[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B006C(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;
    s16 frame;
    u_long** ot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s16)(effect->Scale * 0xC8), 0);
    frameSlot = &D_801B5020.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    ot = (u32**)g_cDb->unk70;
    desc->frameIndex = effect->AnimationFrame;
    desc->frames = D_801B502C[effect->DepthBias];
    D_801CD060 = func_800D4D90(desc, ot, 12, D_801CD060);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801B502C[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* v0, SVECTOR* v1, s32* flag);
#endif
s32 rand();
extern s16 D_801B5044;

void func_801B0174(void) {
    MATRIX matrix;
    SVECTOR offset;
    SVECTOR rot;
    s16* frameSlot;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* effect2;
    s16 frame;
    s16 newScale;
    s32 sinOffset;
    s32 angle;
    s32 scale;
    s32 depth;
    s32 rnd;
    s32 quotient;

    frameSlot = &D_801B5044;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    *frameSlot = 0;
    scale = (s32)(rsin(effect->AnimationFrame * 0x44) * 0x28) >> 0xC;
    effect->Scale = (s16)scale;
    depth = BattleSetBillboardMatrix(&effect->Pos, (s32)(s16)((s16)scale * 0x190), 0)->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u32*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20U);
        D_801CD060 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801CD060);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xA) {
            newScale = (u16)effect->Scale + 4;
        } else {
            newScale = (u16)effect->Scale - 1;
        }
        effect->Scale = newScale;
        effect2 = &g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
        angle = rand() & 0xFFF;
        offset.vx = (s16)((u32)(rcos(angle) * effect->Scale * 5) >> 0xB);
        sinOffset = rsin(angle) * effect->Scale;
        offset.vz = 0;
        rot.vz = 0;
        rot.vx = 0;
        offset.vy = (s16)((u32)(sinOffset * 5) >> 0xB);
        rot.vy = rand() & 0xFFF;
        RotMatrixYXZ(&rot, &matrix);
        matrix.t[0] = (s32)effect->Pos.vx;
        matrix.t[1] = (s32)effect->Pos.vy;
        matrix.t[2] = (s32)effect->Pos.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &effect2->Pos, &flag);
        rnd = rand();
        quotient = rnd / 4;
        effect2->DepthBias = rnd - (quotient * 4);
        effect2->Scale = (s16)(u16)effect->Scale;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern SpriteRenderDesc D_801B5048;
extern s16 D_801B5054[];

void func_801B03E8(void) {
    Hari1000Data* effect;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    depth = BattleSetBillboardMatrix(&effect->Pos, (D_801B5054[effect->Scale] * 0x18000) >> 0x10, 0)->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        D_801CD060 = func_800D4D90(&D_801B5048, (u32**)g_cDb->unk70, 0xC, D_801CD060);
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame == 0xC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0514(void) {
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        switch (D_801B501C) {
        case 0:
            if (effect->AnimationFrame < 12 && (s16)(effect->AnimationFrame % 4) != 3) {
                for (i = 0; i < 2; i++) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B03E8)];
                    particle->Pos.vx = (u16)effect->Pos.vx - i * ((s16)(u16)effect->Velocity.vx / 2);
                    particle->Pos.vy = (u16)effect->Pos.vy - i * ((s16)(u16)effect->Velocity.vy / 2);
                    particle->Pos.vz = (u16)effect->Pos.vz - i * ((s16)(u16)effect->Velocity.vz / 2);
                    particle->Velocity.vx = effect->Velocity.vx;
                    particle->Velocity.vy = effect->Velocity.vy;
                    particle->Velocity.vz = effect->Velocity.vz;
                    particle->Scale = i + (s16)(effect->AnimationFrame % 4) * 2;
                }
            }
            if (effect->AnimationFrame == 12) {
                func_800D5774(effect->unk18);
            }
            if (effect->AnimationFrame == 12) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0174)];
                BattleGetPartPosition(effect->unk18, g_BattleModels[effect->unk18].boneIndices[0], &particle->Pos);
                particle->Scale = 0;
            }
            break;
        case 1:
            if (effect->AnimationFrame < 3) {
                for (i = 0; i < 2; i++) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B03E8)];
                    particle->Pos.vx = (u16)effect->Pos.vx - i * ((s16)(u16)effect->Velocity.vx / 2);
                    particle->Pos.vy = (u16)effect->Pos.vy - i * ((s16)(u16)effect->Velocity.vy / 2);
                    particle->Pos.vz = (u16)effect->Pos.vz - i * ((s16)(u16)effect->Velocity.vz / 2);
                    particle->Velocity.vx = effect->Velocity.vx;
                    particle->Velocity.vy = effect->Velocity.vy;
                    particle->Velocity.vz = effect->Velocity.vz;
                    particle->Scale = i + (s16)(effect->AnimationFrame % 3) * 2;
                }
            }
            if (effect->AnimationFrame == 10) {
                func_800D5774(effect->unk18);
            }
            if (effect->AnimationFrame == 8) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0174)];
                BattleGetPartPosition(effect->unk18, g_BattleModels[effect->unk18].boneIndices[0], &particle->Pos);
            }
            break;
        default:
            return;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0514(void);

void func_801B0964(s32 target, s32 callbackArg) {
    SVECTOR targetPos;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0514)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &targetPos);
    switch (D_801B501C) {
    case 0:
        effect->Velocity.vx = (targetPos.vx - effect->Pos.vx) / 12;
        effect->Velocity.vy = (targetPos.vy - effect->Pos.vy) / 12;
        effect->Velocity.vz = (targetPos.vz - effect->Pos.vz) / 12;
        break;
    case 1:
        effect->Velocity.vx = (targetPos.vx - effect->Pos.vx) / 10;
        effect->Velocity.vy = (targetPos.vy - effect->Pos.vy) / 10;
        effect->Velocity.vz = (targetPos.vz - effect->Pos.vz) / 10;
        break;
    }
    effect->unk18 = (s16)target;
}

void func_801B0B38(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B0C3C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0964);
    func_800BBA84(0x8A, callbackArg, 0x40);
}

void func_801B0BB4(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B0C3C, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0964);
    func_800BBA84(0x8A, callbackArg, 0x40);
    D_801B501C = 1;
}
