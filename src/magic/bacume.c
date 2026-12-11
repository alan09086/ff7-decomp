//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 padA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 pad12;
} BacumeParticle; // size:0x14

extern s16 D_801B6ECC;
extern VECTOR D_801B6ED4;
extern ModelRenderDesc D_801B6EE4;
extern s16 D_801B6ED0;
extern u16 D_801031EA;

extern SVECTOR D_801B6EF4;
extern SVECTOR D_801B6EFC;
extern MATRIX D_801B6F0C;
extern s16 D_801B6F2C;
void func_801B04F8(void);
void func_801B06AC(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B08C4(void);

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

extern u8 D_801B7ED0[2][0xC000];
extern void* D_801CFED0;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0D5C(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D5C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CFED0 = D_801B7ED0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B008C(BacumeParticle* particle) {
    SVECTOR quad[4];
    long p;
    long flag;
    POLY_G4* prim;
    s32 spanNow;
    s32 spanNext;
    s32 colorDark;
    s32 colorLight;
    s32 otz;
    s16 nextFrame;

    spanNext = ((particle->unk2 + 1) * 0x1E) + 0x1E;
    spanNow = (particle->unk2 * 0x1E) + 0x1E;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    colorLight = 0x3A000000;
    quad[0].vx = particle->unk4;
    quad[0].vy = particle->unk6 - spanNext;
    quad[0].vz = particle->unk8;
    quad[1].vx = particle->unkC;
    quad[1].vy = particle->unkE - spanNow;
    quad[1].vz = particle->unk10;
    quad[2].vx = particle->unk4;
    quad[2].vy = spanNext + particle->unk6;
    quad[2].vz = particle->unk8;
    quad[3].vx = particle->unkC;
    quad[3].vy = spanNow + particle->unkE;
    quad[3].vz = particle->unk10;
    prim = D_801CFED0;
    otz = RotAverage4(&quad[0], &quad[1], &quad[2], &quad[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2,
                      (long*)&prim->x3, &p, &flag);
    if (otz > 0) {
        colorLight += (8 - particle->unk2) * 0x101010;
        colorDark = colorLight - 0x101010;
        prim->tag = 0x08000000;
        PSYZ_TAG_WORD(prim, 0x08000000);
        *(u32*)&prim->r2 = colorDark;
        *(u32*)&prim->r0 = colorDark;
        *(u32*)&prim->r3 = colorLight;
        *(u32*)&prim->r1 = colorLight;
        AddPrim(&g_cDb->unk70[otz >> 2], prim);
        D_801CFED0 = prim + 1;
    }
    if (D_80062D98 == 0) {
        nextFrame = particle->unk2 + 1;
        particle->unk2 = nextFrame;
        if (nextFrame == 8) {
            particle->Active = 0;
        }
    }
}

extern BacumeParticle D_801B6F30[];
void func_801B008C(BacumeParticle* particle);

s32 func_801B0294(void) {
    BacumeParticle* particle;
    s32 activeCount;
    s32 i;

    activeCount = 0;
    i = 0;
    particle = D_801B6F30;
    for (; i < 200; particle++, i++) {
        if (D_801B6F30[i].Active != 0) {
            func_801B008C(particle);
            activeCount++;
        }
    }
    return activeCount;
}

static BacumeParticle* func_801B031C(void) {
    s32 i;
    s16 active;

    i = 0;
    active = 1;
    for (; i < 200; i++) {
        if (D_801B6F30[i].Active == 0) {
            D_801B6F30[i].Active = active;
            return &D_801B6F30[i];
        }
    }
    return NULL;
}

void func_801B0368(void) {
    Hari1000Data* effect;
    SVECTOR velocity;
    MATRIX matrix;
    s32 flag;
    s16* frameSlot;
    u16 frame;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    velocity.vx = effect->Velocity.vx;
    velocity.vy = effect->Velocity.vy;
    velocity.vz = effect->Velocity.vz;
    RotMatrixYXZ((SVECTOR*)&effect->Scale, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&velocity, &velocity, &flag);
    BattleSetBillboardMatrix(&velocity, 0x2000, 0);
    frame = effect->AnimationFrame;
    frameSlot = &D_801B6ECC;
    *frameSlot = (s16)frame % 2;
    D_801CFED0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_801CFED0);
    if (D_80062D98 == 0) {
        effect->Velocity.vx += -effect->Velocity.vx / 4;
        effect->Velocity.vy += -effect->Velocity.vy / 4;
        effect->Velocity.vz -= 300;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B04F8(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    SVECTOR oldVelocity;
    SVECTOR newVelocity;
    MATRIX rotation;
    s32 flag;
    BacumeParticle* particle;
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        oldVelocity.vx = (u16)effect->Velocity.vx;
        oldVelocity.vy = (u16)effect->Velocity.vy;
        oldVelocity.vz = (u16)effect->Velocity.vz;

        effect->Velocity.vx += -effect->Velocity.vx / 4;
        newVelocity.vx = effect->Velocity.vx;
        newVelocity.vy = effect->Velocity.vy += -effect->Velocity.vy / 4;
        effect->Velocity.vz -= 300;
        newVelocity.vz = effect->Velocity.vz;

        RotMatrixYXZ((SVECTOR*)&effect->Scale, &rotation);
        rotation.t[0] = (s32)effect->Pos.vx;
        rotation.t[1] = (s32)effect->Pos.vy;
        rotation.t[2] = (s32)effect->Pos.vz;
        SetRotMatrix(&rotation);
        SetTransMatrix(&rotation);
        RotTransSV(&oldVelocity, &oldVelocity, &flag);
        RotTransSV(&newVelocity, &newVelocity, &flag);

        particle = func_801B031C();
        if (particle != NULL) {
            particle->unk4 = oldVelocity.vx;
            particle->unk6 = oldVelocity.vy;
            particle->unk8 = oldVelocity.vz;
            particle->unkC = (u16)newVelocity.vx;
            particle->unkE = (u16)newVelocity.vy;
            particle->unk10 = (u16)newVelocity.vz;
            particle->unk2 = 0;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06AC(void) {
    MATRIX matrix;
    MATRIX view;
    Hari1000Data* slot;
    s16* frameSlot;
    u16* offsetSlot;
    s32 offset;
    s16 nextFrame;
    u16 frame;
    s16 clut;
    s32 brightness;
    void* prim;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ((SVECTOR*)&slot->Scale, &matrix);
    ScaleMatrix(&matrix, &D_801B6ED4);
    matrix.t[0] = (s32)slot->Pos.vx;
    matrix.t[1] = (s32)slot->Pos.vy;
    matrix.t[2] = (s32)slot->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    frameSlot = (s16*)&D_801B6EE4.clut;
    frame = slot->AnimationFrame;
    prim = D_801CFED0;
    clut = (s16)((s16)frame % 5) * 192;
    brightness = D_801B6ED0 * 112;
    D_801B6EE4.clut = clut;
    D_801B6EE4.color = brightness / 6;
    D_801CFED0 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xE), (u32**)g_cDb->unk70, 0xC, prim);
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame < 6) {
            D_801B6ED0 = (u16)D_801B6ED0 + 1;
        }
        if (slot->AnimationFrame >= 0x1F) {
            D_801B6ED0 = (u16)D_801B6ED0 - 1;
        }
        offsetSlot = &D_801031EA;
        offset = *offsetSlot - 0x20;
        *offsetSlot = offset + ((((s16)slot->AnimationFrame % 2) << 0x10) >> 0xA);
        nextFrame = (u16)slot->AnimationFrame + 1;
        slot->AnimationFrame = nextFrame;
        if (nextFrame == 0x24) {
            slot->StartFrame = -1;
        }
    }
}

void func_801B08C4(void) {
    Hari1000TargetData* effect;
    Hari1000Data* particle;
    s32 flag;
    s16 activeCount;
    s16 i;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    activeCount = func_801B0294();
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801B6EF4.vy = ratan2(effect->Pos.vx - effect->SourcePos.vx, effect->Pos.vz - effect->SourcePos.vz);
            D_801B6EF4.vx = D_801B6EF4.vz = 0;
            RotMatrixYXZ(&D_801B6EF4, &D_801B6F0C);
            D_801B6F0C.t[0] = D_801B6F0C.t[1] = D_801B6F0C.t[2] = 0;
            SetRotMatrix(&D_801B6F0C);
            SetTransMatrix(&D_801B6F0C);
            D_801B6EFC.vx = 0;
            D_801B6EFC.vy = 0;
            D_801B6EFC.vz = 2400;
            RotTransSV(&D_801B6EFC, &D_801B6EFC, &flag);
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B06AC)];
            particle->Pos.vx = effect->SourcePos.vx + D_801B6EFC.vx;
            particle->Pos.vy = effect->SourcePos.vy + D_801B6EFC.vy;
            particle->Pos.vz = effect->SourcePos.vz + D_801B6EFC.vz;
            particle->DepthBias = D_801B6EF4.vy + 2048;
            particle->unk18 = 0;
            particle->Scale = 0;
        }
        if ((u32)((u16)effect->AnimationFrame - 1) < 23) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B04F8)];
            D_801B6F2C = rand() % 4096;
            particle->Velocity.vx = (u32)(rcos(D_801B6F2C) * 375) >> 9;
            particle->Velocity.vy = (u32)(rsin(D_801B6F2C) * 375) >> 9;
            particle->Velocity.vz = 5000;
            particle->Pos.vx = effect->SourcePos.vx;
            particle->Pos.vy = effect->SourcePos.vy;
            particle->Pos.vz = effect->SourcePos.vz;
            particle->DepthBias = D_801B6EF4.vy;
            particle->unk18 = 0;
            particle->Scale = 0;
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0368)];
                D_801B6F2C = rand() % 4096;
                particle->Velocity.vx = (u32)(rcos(D_801B6F2C) * 375) >> 9;
                particle->Velocity.vy = (u32)(rsin(D_801B6F2C) * 375) >> 9;
                particle->Velocity.vz = 5000;
                particle->Pos.vx = effect->SourcePos.vx;
                particle->Pos.vy = effect->SourcePos.vy;
                particle->Pos.vz = effect->SourcePos.vz;
                particle->DepthBias = D_801B6EF4.vy;
                particle->unk18 = 0;
                particle->Scale = 0;
            }
        }
        if (effect->AnimationFrame == 20) {
            BattleSpawnFloatingIconAtPart(effect->TargetIndex, 0x31, 0x4000);
            func_800D5774(effect->TargetIndex);
        }
        if (++effect->AnimationFrame >= 30 && activeCount == 0) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B0C9C(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08C4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u_long D_801B0E40[];

void func_801B0D5C(s32 targetMask, s32 callbackArg) {
    s16 i;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0E40, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0C9C);
    i = 0;
    do {
        D_801B6F30[i].Active = 0;
        i++;
    } while (i < 200);
    func_800BBA84(0x61, callbackArg, 0x40);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0xC00, 8);
}
