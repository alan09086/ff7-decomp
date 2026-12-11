//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xC];
    /* 0x18 */ s16 Kind;
    /* 0x1A */ char pad1A[6];
} SunaData;
extern u16 D_801C20DC[2];
extern SpriteAnim* D_801C20BC[];

void func_801B055C(void);
s32 func_801B0308(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 CallbackArg;
    s16 Kind;
    s16 Angle;
    char pad1C[4];
} JinraiData;

extern u_long D_801B09C4[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B087C(s32 target, s32 callbackArg);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;
    /* 0x0C */ SVECTOR rotation;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16; // g_BattleModels index
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ char pad1C[4];
} ScopeData;
extern u8 D_801C2114[2][0xC000];
extern void* D_801DA114;
extern ScopeData g_BattleEffectSlots[];
extern s16 D_801C20E0;
extern ModelRenderDesc D_801C20E4;

static void func_801B0000(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DA114 = D_801C2114[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern MATRIX D_801C2090;
extern MATRIX D_801C20F4;

MATRIX* func_801B006C(SVECTOR* pos, SVECTOR rotation, s16 scale) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    s32 depth;
    MATRIX* scaled;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)D_801C2090.t, &depth);
    scaled = &D_801C2090;
    D_801C2090.m[2][2] = scale;
    D_801C2090.m[1][1] = scale;
    scaled->m[0][0] = scale;
    MulMatrix(scaled, &g_BattleWorldView.m);
    RotMatrixYXZ(&rotation, &D_801C20F4);
    MulMatrix(scaled, &D_801C20F4);
    SetRotMatrix(scaled);
    SetTransMatrix(scaled);
    return scaled;
}

extern s32 D_801C1FCC;
extern u16 D_801C20B8;

void func_801B013C(void) {
    ScopeData* effect;
    u16* frameSlot;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B006C(&effect->unk4, effect->rotation, 0x1600);
    frameSlot = &D_801C20B8;
    *frameSlot = (u16)effect->AnimationFrame;
    D_801DA114 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801DA114);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= D_801C1FCC) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0214(void) {
    SunaData* effect;
    SpriteRenderDesc* desc;

    effect = (SunaData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801C20DC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C20DC - 8);
    desc->frames = D_801C20BC[effect->Kind];
    D_801DA114 = func_800D4D90(desc, g_cDb->unk70, 12, D_801DA114);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C20BC[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_801B0308(void) {
    MATRIX matrix;
    SVECTOR angles;
    VECTOR scale;
    ScopeData* effect;
    s32 frame;
    s32 flags;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 0xD) {
        frame = 0xC;
    }
    angles.vx = ((frame << 0xA) / 12) + 0x400;
    angles.vy = effect->unk1A;
    angles.vz = -((u16)effect->AnimationFrame) << 9;
    RotMatrixYXZ(&angles, &matrix);
    frame <<= 8;
    frame += 0x800;
    scale.vx = scale.vy = scale.vz = (frame * g_BattleModels[effect->unk16].collisionRadius) / 600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy;
    matrix.t[2] = effect->unk4.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    flags = 0x80;
    D_801C20E4.color = D_801C20E0 * 600;
    if (D_801C20E0 != 0) {
        flags = 0x88;
    }
    D_801C20E4.flags = flags;
    D_801DA114 = func_800D29D4(&D_801C20E4, (u_long**)g_cDb->unk70, 0xC, D_801DA114);
    if (D_80062D98 != 0) {
        return;
    }
    effect->unk4.vx = (u16)effect->unk4.vx + (u16)effect->rotation.vx;
    effect->unk4.vy = (u16)effect->unk4.vy + (u16)effect->rotation.vy;
    effect->unk4.vz = (u16)effect->unk4.vz + (u16)effect->rotation.vz;
    if (effect->AnimationFrame >= 0xD) {
        D_801C20E0 = (u16)D_801C20E0 + 1;
    }
    effect->AnimationFrame++;
    if (effect->AnimationFrame == 0x12) {
        effect->StartFrame = -1;
    }
}

void func_801B055C(void) {
    MATRIX matrix;
    SVECTOR offset;
    s32 unused[2];
    s32 flag;
    JinraiData* effect;
    JinraiData* spawn;
    s16 i;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawn = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B013C)];
            spawn->Pos.vx = 0;
            spawn->Pos.vy = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            offset.vx = offset.vy = 0;
            offset.vz = 200;
            RotMatrixYXZ(&spawn->Pos, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &offset, &flag);
            spawn->SourcePos.vx = (u16)effect->SourcePos.vx + (u16)offset.vx;
            spawn->SourcePos.vy = (u16)effect->SourcePos.vy + (u16)offset.vy;
            spawn->SourcePos.vz = (u16)effect->SourcePos.vz + (u16)offset.vz;
        }
        if (effect->AnimationFrame == 2) {
            spawn = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister((void (*)(void))func_801B0308)];
            spawn->SourcePos.vx = effect->SourcePos.vx;
            spawn->SourcePos.vy = effect->SourcePos.vy;
            spawn->SourcePos.vz = effect->SourcePos.vz;
            spawn->Pos.vx = (effect->Pos.vx - effect->SourcePos.vx) / 12;
            spawn->Pos.vy = (effect->Pos.vy - effect->SourcePos.vy) / 12;
            spawn->Pos.vz = (effect->Pos.vz - effect->SourcePos.vz) / 12;
            spawn->Angle = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz) + 0x400;
            spawn->CallbackArg = effect->CallbackArg;
        }
        if (effect->AnimationFrame == 16) {
            BattleSpawnFloatingIconAtPart(effect->TargetIndex, 9, 0x1000);
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 11) < 5) {
            for (i = 0; i < 2; i++) {
                spawn = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0214)];
                BattleGetPartPosition(
                    effect->TargetIndex, g_BattleModels[effect->TargetIndex].boneIndices[0], &spawn->SourcePos);
                spawn->Kind = rand() % 6;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 40) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B087C(s32 target, s32 callbackArg) {
    SVECTOR padding; // The original stack frame reserves a vector.
    JinraiData* effect;

    effect = (JinraiData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B055C)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

void func_801B0948(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B09C4, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B087C);
    func_800BBA84(0x67, callbackArg, 0x40);
}
