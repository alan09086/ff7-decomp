//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801D1504;
extern s16 D_801D16A8;
extern u16 D_801D16B4[2];

extern u_long D_801B1460[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0E14(s32 target, s32 callbackArg);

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
} Hari1000Data;
extern u8 D_801D1D28[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 unk14; // rotation angle or drift speed
    /* 0x16 */ s16 unk16; // inferred
    /* 0x18 */ s16 Height;
    /* 0x1A */ s16 Width;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ char pad1E[2];
} AwaData;
extern u16 D_801D16C4;
extern s32 D_801D16CC[1];
extern s32 D_801D16D0;
extern s16 D_801D16E2[3];
extern void* D_801E9D28;
extern AwaData g_BattleEffectSlots[];

typedef struct {
    s16 Active;
    s16 Radius;
    s16 Angle;
    s16 Age;
} AwaParticle;
extern AwaParticle D_801D16E8[];

void func_801B06E4(void);

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E9D28 = D_801D1D28[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801D16B4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D16B4 - 8);
    D_801E9D28 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E9D28);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D1504) {
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_801D16BC;
extern s8 D_801D16BD;
extern s8 D_801D16BE;

void func_801B0148(void) {
    VECTOR scale;
    MATRIX matrix = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
    AwaData* effect;
    s8* spriteSlot;
    s16 nextFrame;
    s8 spriteValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale.vx = scale.vy = scale.vz = effect->Height;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    spriteValue = effect->unk16 * 0xC;
    spriteSlot = &D_801D16BC;
    D_801D16BE = spriteValue;
    D_801D16BD = spriteValue;
    *spriteSlot = spriteValue;
    D_801E9D28 = func_800D4D90((SpriteRenderDesc*)(spriteSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801E9D28);
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + effect->unk14;
        effect->Pos.vy = (u16)effect->Pos.vy + effect->unk14;
        if (effect->AnimationFrame < 8) {
            effect->unk16 = (u16)effect->unk16 + 1;
        }
        if (effect->AnimationFrame >= 0x26) {
            effect->unk16 = (u16)effect->unk16 - 1;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x2D) {
            effect->StartFrame = -1;
        }
    }
}

static AwaParticle* func_801B0308(void) {
    s16 i;

    for (i = 0; i < 200; i++) {
        if (D_801D16E8[i].Active == 0) {
            D_801D16E8[i].Active = 1;
            D_801D16E8[i].Age = 0;
            return &D_801D16E8[i];
        }
    }
    return NULL;
}

void func_801B0388(AwaData* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    long flag;
    long p;
    s16 i;
    s16 brightness;
    s32 depth;
    TILE_1* tile;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->unk14;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < 200; i++) {
        if (D_801D16E8[i].Active != 0) {
            pos.vx = ((rcos(D_801D16E8[i].Angle) * D_801D16E8[i].Radius * D_801D16E8[i].Age / 20) *
                      (effect->Width + 0x100)) >>
                     20;
            pos.vy = ((rsin(D_801D16E8[i].Angle) * D_801D16E8[i].Radius * D_801D16E8[i].Age / 20) *
                      (effect->Width + 0x100)) >>
                     20;
            pos.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, &flag);
            pos.vx += effect->Pos.vx + effect->Rot.vx * D_801D16E8[i].Age;
            pos.vy += effect->Pos.vy + effect->Rot.vy * D_801D16E8[i].Age;
            pos.vz += effect->Pos.vz + effect->Rot.vz * D_801D16E8[i].Age;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            tile = D_801E9D28;
            SetTile1(tile);
            tile->code = 0x6A;
            depth = RotTransPers(&pos, (long*)&tile->x0, &p, &flag);
            if (D_801D16E8[i].Age > 16) {
                brightness = 25 - D_801D16E8[i].Age;
            } else {
                brightness = 8;
            }
            tile->r0 = brightness * 13;
            tile->g0 = brightness * 13;
            tile->b0 = 0;
            AddPrim(&g_cDb->unk70[depth >> 2], tile);
            D_801E9D28 = tile + 1;
        }
    }
}

void func_801B06E4(void) {
    AwaData* effect;
    AwaParticle* particle;
    s16 i;
    s16 nextAge;
    s16 nextFrame;
    s16 activeCount;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0388(effect);
    if (D_80062D98 == 0) {
        effect->Width = (u16)effect->Width + 8;
        if ((u32)((u16)effect->AnimationFrame - 1) < 0x18U) {
            for (i = 0; i < 8; i++) {
                particle = func_801B0308();
                if (particle != NULL) {
                    particle->Radius = rand() % 0x200;
                    particle->Angle = rand() & 0xFFF;
                }
            }
        }

        i = 0;
        activeCount = 0;
        for (; i < 200; i++) {
            if (D_801D16E8[i].Active != 0) {
                D_801D16E8[i].Angle -= 0x80;
                nextAge = ++D_801D16E8[i].Age;
                activeCount += 1;
                if (nextAge == 0x19) {
                    D_801D16E8[i].Active = 0;
                }
            }
        }

        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x1A && activeCount == 0) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B08B4(void) {
    MATRIX matrix;
    MATRIX view;
    AwaData* effect;
    VECTOR* scale;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->Rot.vx = -effect->AnimationFrame << 7;
    RotMatrixYXZ(&effect->Rot, &matrix);
    D_801D16CC[0] = effect->Height;
    scale = (VECTOR*)((u8*)D_801D16CC - 4);
    scale->vx = D_801D16D0 = (effect->Width + 0x100) * 26;
    ScaleMatrix(&matrix, scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801D16E2[0] = D_801D16C4 << 4;
    desc = (ModelRenderDesc*)((u8*)D_801D16E2 - 10);
    D_801E9D28 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E9D28);
    if (D_80062D98 == 0) {
        effect->Width += 8;
        if (effect->AnimationFrame < 8) {
            D_801D16C4++;
        }
        if (effect->AnimationFrame >= 38) {
            D_801D16C4--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A64(void) {
    AwaData* effect;
    AwaData* child;
    SVECTOR delta;
    s16 angle;
    s16 distance;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            angle = ratan2(effect->Rot.vx - effect->Pos.vx, effect->Rot.vz - effect->Pos.vz);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06E4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Rot.vx = (effect->Rot.vx - effect->Pos.vx) / 20;
            child->Rot.vy = 0;
            child->Rot.vz = (effect->Rot.vz - effect->Pos.vz) / 20;
            child->Width = 0;
            child->unk14 = angle;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B08B4)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Rot.vz = 0x400;
            child->Rot.vy = angle - 0x400;
            delta.vx = effect->Rot.vx - effect->Pos.vx;
            delta.vz = effect->Rot.vz - effect->Pos.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            child->Height = (distance * 0x1500) / 2800;
            child->Width = 0;
            if (effect->AnimationFrame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0148)];
                child->Pos.vx = 0;
                child->Pos.vy = -100;
                child->Pos.vz = 2000;
                child->Height = 0xF00;
                child->unk14 = 6;
                child->unk16 = 0;
            }
        }
        if (effect->AnimationFrame == 40) {
            func_800D5774(effect->TargetIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 33) < 11) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                child->Pos.vx = effect->Rot.vx + rand() % 1400 - 700;
                child->Pos.vy = effect->Rot.vy + rand() % 1400 - 700;
                child->Pos.vz = effect->Rot.vz + rand() % 1400 - 700;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A64(void);

void func_801B0E14(s32 target, s32 callbackArg) {
    AwaData* effect;
    s16 i;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A64)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[D_801D16A8], &effect->Pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Rot);
    effect->TargetIndex = target;
    for (i = 0; i < 0xC8; i++) {
        D_801D16E8[i].Active = 0;
    }
}

void func_801B0F18(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1460, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0E14);
    func_800BBA84(0x69, callbackArg, 0x40);
}

void func_801B0F94(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1460, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0E14);
    func_800BBA84(0x69, callbackArg, 0x40);
    D_801D16A8 = 9;
}
