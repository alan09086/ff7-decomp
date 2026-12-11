//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"

#include "../battle/battle.h"
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 SpriteIndex;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u8 D_801C7528[2][0x8000];
extern void* D_801D7528;
extern JinraiData g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[0xE];
    /* 0x1A */ s16 SpriteIndex;
    /* 0x1C */ char pad1C[4];
} SeijaSpriteData;
extern SpriteRenderDesc D_801C74A8;
extern SpriteRenderDesc D_801C7490;
extern SpriteAnim* D_801C749C[];
extern void* D_80163C74;
extern EffectModel D_801C3C28;
void BattleSpawnBlinkEffect(s32 part, s16 duration, u32 color, s32 mode, s32 frames);
void BattleSpawnFloatingIconAtPart(s16 actor, s32 icon, s32 scale);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void* func_800C4FC8(s32 r, s32 g, s32 b);
void func_801B0280(void);
extern u8 D_801517F0[0x4E];
extern s16 D_801C74CC[];
extern s16 D_801C74EC[];
extern s16 D_801C750A;
extern s16 D_801C750C;
extern SVECTOR D_801C7510;
extern SVECTOR D_801C7518;
extern s16 D_801C7520;
extern s16 D_801C7524;

void func_801B0D2C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0D2C(targetMask, callbackArg);
    return &D_801C3C28;
}

static void func_801B0028(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D7528 = D_801C7528[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern SpriteRenderDesc D_801C7474;
extern SpriteAnim* D_801C7480[];

void func_801B0088(void) {
    SeijaSpriteData* effect;
    s16 frame;
    s16 y;
    s8 shade;

    effect = (SeijaSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    D_801C7474.frames = D_801C7480[effect->SpriteIndex];
    shade = -0x80 - (effect->AnimationFrame * 0xC);
    D_801C7474.color.b = shade;
    D_801C7474.color.g = shade;
    D_801C7474.color.r = shade;
    D_80163C74 = func_800D4D90(&D_801C7474, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        y = effect->Pos.vy - 0x190;
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        effect->Pos.vy = y;
        if (frame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B018C(void) {
    SeijaSpriteData* effect;

    effect = (SeijaSpriteData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    D_801C7490.frames = D_801C749C[effect->SpriteIndex];
    D_801C7490.frameIndex = effect->AnimationFrame;
    D_80163C74 = func_800D4D90(&D_801C7490, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C749C[effect->SpriteIndex]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0280(void) {
    JinraiData* effect;
    u16* frameSlot;
    s8 shade;
    s16 frame;
    u_long** ot;
    void* prim;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    frameSlot = &D_801C74A8.frameIndex;
    ot = g_cDb->unk70;
    prim = D_80163C74;
    D_801C74A8.frameIndex = effect->SpriteIndex;
    shade = -0x80 - (effect->AnimationFrame * 0x10);
    D_801C74A8.color.b = shade;
    D_801C74A8.color.g = shade;
    D_801C74A8.color.r = shade;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), ot, 0xC, prim);
    if (D_80062D98 == 0) {
        effect->SourcePos.vx += effect->Pos.vx;
        effect->SourcePos.vy += effect->Pos.vy;
        effect->SourcePos.vz += effect->Pos.vz;
        frame = ++effect->AnimationFrame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801C2F08;
extern s32 D_801C34EC;
extern s16 D_801C74BE;
extern s16 D_801C74C6;

void func_801B038C(void) {
    MATRIX localMatrix;
    MATRIX viewMatrix;
    s32 scale[3];
    JinraiData* effect;
    ModelRenderDesc* desc;
    void* prim;
    s16 nextFrame;
    s32 frame;
    s16* yawSlot = &D_801C74C6;
    s16* colorSlot = &D_801C74BE;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    *yawSlot = frame << 9;
    RotMatrix((SVECTOR*)((u8*)yawSlot - 2), &localMatrix);
    scale[0] = scale[2] = (s32)(rsin(effect->AnimationFrame * 0x66) * 0x7F00) >> 0xC;
    scale[1] = 0x1800 - ((s32)(rsin(effect->AnimationFrame * 0x66) << 0xC) >> 0xC);
    ScaleMatrix(&localMatrix, (VECTOR*)scale);
    localMatrix.t[0] = effect->SourcePos.vx;
    localMatrix.t[1] = effect->SourcePos.vy;
    localMatrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &localMatrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    desc = (ModelRenderDesc*)((u8*)colorSlot - 0xA);
    *colorSlot = (s16)(effect->AnimationFrame * 0x199);
    desc->model = &D_801C34EC;
    prim = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801D7528);
    D_801D7528 = prim;
    desc->model = &D_801C2F08;
    D_801D7528 = func_800D29D4(desc, g_cDb->unk70, 0xC, prim);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B038C(void);

void func_801B0580(void) {
    JinraiData* effect;
    JinraiData* newEffect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B038C)];
            newEffect->SourcePos.vx = effect->SourcePos.vx;
            newEffect->SourcePos.vy = effect->SourcePos.vy;
            newEffect->SourcePos.vz = effect->SourcePos.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0638(void) {
    MATRIX matrix;
    SVECTOR rotation;
    s32 flags;
    JinraiData* effect;
    JinraiData* particle;
    s16 angle;
    s16 radius;
    s32 product;
    s16 i;
    s16 nextFrame;
    s16 target;
    u16 eventTarget;
    u16 eventIndex;
    s16* event;
    SVECTOR* modelPositions;
    SVECTOR* position;
    SVECTOR* rotations;
    SVECTOR* source;
    BattleModelSub* parts;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (D_801C750A < 15 && effect->AnimationFrame == D_801C74CC[D_801C750A]) {
            D_801C7524 = effect->CallbackArg;
            target = D_801517F0[D_801C750A];
            modelPositions = &g_BattleModels[0].rootTrans;
            position = (SVECTOR*)((u8*)modelPositions + target * (s32)sizeof(BattleModel));
            D_801C7510.vx = position->vx;
            D_801C7510.vy = position->vy;
            D_801C7520 = target;
            D_801C7510.vz = position->vz;
            angle = rand() % 4096;
            radius = g_BattleModels[D_801C7520].collisionRadius + 1500;
            product = rsin(angle) * radius;
            source = &D_801C7518;
            source->vy = 0;
            source->vx = (u16)D_801C7510.vx + (product >> 12);
            D_801C7518.vz = (u16)D_801C7510.vz + ((rcos(angle) * radius) >> 12);
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx = source->vx;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy = D_801C7518.vy;
            ((SVECTOR*)((u8*)modelPositions + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz = D_801C7518.vz;
            rotations = modelPositions - 1;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vx = 0;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vy = angle;
            ((SVECTOR*)((u8*)rotations + effect->CallbackArg * (s32)sizeof(BattleModel)))->vz = 0;
            D_801C750C = D_801C74EC[D_801C750A] - D_801C74CC[D_801C750A];
            parts = (BattleModelSub*)((u8*)modelPositions + 0xC);
            BattleSpawnBlinkEffect((s32)((BattleModelSub*)((u8*)parts + D_801C7524 * (s32)sizeof(BattleModel)) +
                                         g_BattleModels[D_801C7524].boneIndices[6]),
                                   200, 0x208020, 4, D_801C74CC[D_801C750A + 1] - D_801C74CC[D_801C750A]);
        }
        if (D_801C750C > 0) {
            D_801C750C--;
            if (D_801C750C == 0) {
                event = BattleEventQueuePush(10);
                eventTarget = D_801C7520;
                eventIndex = D_801C750A;
                event[0] = eventTarget;
                event[8] = eventIndex;
                BattleSpawnFloatingIconAtPart((s16)eventTarget, 0x23, 0xC00);
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B018C)];
                BattleGetPartPosition(D_801C7520, g_BattleModels[D_801C7520].boneIndices[0], &particle->SourcePos);
                particle->SpriteIndex = rand() % 3;
                for (i = 0; i < 30; i++) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0280)];
                    BattleGetPartPosition(D_801C7520, g_BattleModels[D_801C7520].boneIndices[0], &particle->SourcePos);
                    D_801C7510.vx = 0;
                    D_801C7510.vy = 0;
                    D_801C7510.vz = rand() % 200 + 200;
                    rotation.vx = rand() % 4096;
                    rotation.vy = rand() % 4096;
                    rotation.vz = 0;
                    RotMatrixZYX(&rotation, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&D_801C7510, &particle->Pos, &flags);
                    particle->SpriteIndex = rand() % 3;
                }
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0580)];
                BattleGetPartPosition(D_801C7520, g_BattleModels[D_801C7520].boneIndices[0], &particle->SourcePos);
                particle->SourcePos.vy = 0;
                g_AkaoCmd.opcode = 0x21;
                g_AkaoCmd.params[0] = BattlePositionToStereoPan(&D_801C7510);
                g_AkaoCmd.params[1] = 0x155;
                g_AkaoCmd.params[2] = 0x142;
                AkaoExec();
                D_80163C74 = func_800C4FC8(0x80, 0x80, 0x80);
                D_801C750A++;
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 170) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B0638(void);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u_long D_801B0DE8[];
extern s16 D_801D752C;
extern SVECTOR D_801D7530;

void func_801B0D2C(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0028);
    BattleSetLoadTimToVram(D_801B0DE8, 0, 0, 0);
    D_801D752C = targetMask;
    BattleEntityGetCenter(targetMask, &D_801D7530);
    g_BattleEffectSlots[BattleEffectRegister(func_801B0638)].CallbackArg = callbackArg;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    D_800F5B72 = 0x40;
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
}
