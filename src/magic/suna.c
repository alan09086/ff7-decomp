//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4; // inferred
    /* 0x06 */ s16 unk6; // inferred
    /* 0x08 */ s16 unk8; // inferred
    /* 0x0A */ char padA[2];
    /* 0x0C */ SVECTOR unkC; // inferred
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;     // inferred
    /* 0x1A */ s16 unk1A;     // inferred
    /* 0x1C */ char pad1C[4]; // maybe part of unk1A[3]?
} ScopeData;                  // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Center;
    /* 0x14 */ char pad14[2];
    /* 0x16 */ s16 Kind; // index into D_801BA5F4
    /* 0x18 */ char pad18[8];
} SunaData; // size:0x20

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 AnimationFrame;
} SunaSprite; // size:0x08

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Rotation;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Scale;
    /* 0x1A */ s16 Radius;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} SunaParticleData;

void func_801B052C(void);
extern s16 D_801BAC68;
extern SunaSprite D_801BA628[];
extern u8 D_801BAC6C[2][0xC000];
extern void* D_801D2C6C;
extern ScopeData g_BattleEffectSlots[];
// The frame fields of a sprite descriptor. Its first 8 bytes end the object before it.
extern u16 D_801BA5F0[2];
extern SpriteAnim* D_801BA5F4[];

static void func_801B0000(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D2C6C = D_801BAC6C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B006C(void) {
    SunaData* effect;
    SpriteRenderDesc* desc;

    effect = (SunaData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    D_801BA5F0[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801BA5F0 - 8);
    desc->frames = D_801BA5F4[effect->Kind];
    D_801D2C6C = func_800D4D90(desc, g_cDb->unk70, 12, D_801D2C6C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801BA5F4[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static SunaSprite* func_801B0160(void) {
    s16 i;

    for (i = 0; i < 200; i++) {
        if (D_801BA628[i].Active == 0) {
            D_801BA628[i].Active = 1;
            D_801BA628[i].AnimationFrame = 0;
            return &D_801BA628[i];
        }
    }
    return NULL;
}

void func_801B01E0(ScopeData* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag;
    s32 interp;
    s32 depth;
    TILE_1* tile;
    s16 brightness;
    s16 i;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->unk14;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < 200; i++) {
        if (D_801BA628[i].Active != 0) {
            pos.vx = ((rcos(D_801BA628[i].unk04) * D_801BA628[i].unk02 * D_801BA628[i].AnimationFrame / 20) *
                      (effect->unk1A + 0x100)) >>
                     20;
            pos.vy = ((rsin(D_801BA628[i].unk04) * D_801BA628[i].unk02 * D_801BA628[i].AnimationFrame / 20) *
                      (effect->unk1A + 0x100)) >>
                     20;
            pos.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, &flag);
            pos.vx += effect->unk4 + effect->unkC.vx * D_801BA628[i].AnimationFrame;
            pos.vy += effect->unk6 + effect->unkC.vy * D_801BA628[i].AnimationFrame;
            pos.vz += effect->unk8 + effect->unkC.vz * D_801BA628[i].AnimationFrame;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            tile = D_801D2C6C;
            SetTile1(tile);
            tile->code = 0x6A;
            depth = RotTransPers(&pos, (long*)&tile->x0, &interp, &flag);
            if (D_801BA628[i].AnimationFrame >= 17) {
                brightness = 25 - D_801BA628[i].AnimationFrame;
            } else {
                brightness = 8;
            }
            tile->r0 = brightness * 16;
            tile->g0 = brightness * 16;
            tile->b0 = 0;
            AddPrim(&g_cDb->unk70[depth >> 2], tile);
            D_801D2C6C = tile + 1;
        }
    }
}

void func_801B052C(void) {
    ScopeData* effect;
    SunaSprite* sprite;
    s16 i;
    s16 activeCount;
    s16 nextFrame;
    s16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B01E0(effect);
    if (D_80062D98 == 0) {
        effect->unk1A = (u16)effect->unk1A + 8;
        if ((u32)((u16)effect->AnimationFrame - 1) < 0x27U) {
            for (i = 0; i < 8; i++) {
                sprite = func_801B0160();
                if (sprite != NULL) {
                    sprite->unk02 = rand() % 0x200;
                    sprite->unk04 = rand() & 0xFFF;
                }
            }
        }
        i = 0;
        activeCount = 0;
        for (; i < 200; i++) {
            if (D_801BA628[i].Active != 0) {
                D_801BA628[i].unk04 -= 0x80;
                animationFrame = ++D_801BA628[i].AnimationFrame;
                activeCount++;
                if (animationFrame == 0x19) {
                    D_801BA628[i].Active = 0;
                }
            }
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if ((nextFrame >= 0x29) && (activeCount == 0)) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801BA604;
extern /*?*/ s32 D_801BA60C;
extern s32 D_801BA610;
extern s16 D_801BA622;

void func_801B06FC(void) {
    MATRIX matrix;
    MATRIX matrix2;
    ScopeData* effect;
    s16 frame;
    s32 angle;
    s32* scaleWords;
    MATRIX* scaleMatrix;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->unkC.vx = -(s32)(u16)effect->AnimationFrame << 7;
    RotMatrixYXZ(&effect->unkC, &matrix);
    scaleWords = &D_801BA60C;
    *scaleWords = (s32)effect->unk18;
    scaleMatrix = (MATRIX*)(scaleWords - 1);
    angle = (effect->unk1A + 0x100) * 0x1A;
    D_801BA610 = angle;
    scaleWords[-1] = angle;
    ScaleMatrix(&matrix, scaleMatrix);
    matrix.t[0] = (s32)effect->unk4;
    matrix.t[1] = (s32)effect->unk6;
    matrix.t[2] = (s32)effect->unk8;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix2);
    SetRotMatrix(&matrix2);
    SetTransMatrix(&matrix2);
    frameSlot = &D_801BA622;
    *frameSlot = D_801BA604 * 0x10;
    D_801D2C6C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801D2C6C);
    if (D_80062D98 == 0) {
        effect->unk1A = (u16)effect->unk1A + 8;
        if (effect->AnimationFrame < 8) {
            D_801BA604 += 1;
        }
        if (effect->AnimationFrame >= 0x2E) {
            D_801BA604 -= 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x35) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08AC(void) {
    SunaData* effect;
    SunaParticleData* child;
    SVECTOR delta;
    s16 angle;
    s16 distance;
    s16 i;
    s16 j;

    effect = (SunaData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (!D_80062D98) {
        if (effect->AnimationFrame == 0) {
            angle = ratan2(effect->Center.vx - effect->Pos.vx, effect->Center.vz - effect->Pos.vz);
            child = (SunaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B052C)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vx = (effect->Center.vx - effect->Pos.vx) / 20;
            child->Velocity.vy = 0;
            child->Velocity.vz = (effect->Center.vz - effect->Pos.vz) / 20;
            child->Radius = 0;
            child->Rotation = angle;
            child = (SunaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B06FC)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Velocity.vz = 0x400;
            child->Velocity.vy = angle - 0x400;
            delta.vx = effect->Center.vx - effect->Pos.vx;
            delta.vz = effect->Center.vz - effect->Pos.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            child->Scale = distance * 0x1500 / 2800;
            child->Radius = 0;
        }
        if (effect->AnimationFrame == 35) {
            for (i = 0; i < 10; i++) {
                if ((D_801BAC68 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if ((u32)((u16)effect->AnimationFrame - 32) < 7) {
            for (i = 0; i < 10; i++) {
                if ((D_801BAC68 >> i) & 1) {
                    for (j = 0; j < 2; j++) {
                        child = (SunaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B006C)];
                        BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                        child->Pos.vx += rand() % 1000 - 500;
                        child->Pos.vy += rand() % 1000 - 500;
                        child->Pos.vz += rand() % 1000 - 500;
                        child->unk16 = rand() & 3;
                    }
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CD4(void) {}

void func_801B08AC(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
extern u_long D_801B1248[];
extern u_long D_801B9288[];

void func_801B0CDC(s32 arg0, s32 arg1) {
    SunaData* effect;
    s16 i;

    BattleEffectRegister(func_801B0000);
    BattleSetLoadTimToVram(D_801B1248, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B9288, 0, 0, 0);
    for (i = 0; i < 200; i++) {
        D_801BA628[i].Active = 0;
    }
    D_801BAC68 = arg0;
    effect = (SunaData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B08AC)];
    BattleGetPartPosition(arg1, g_BattleModels[arg1].boneIndices[8], &effect->Pos);
    BattleEntityGetCenter(arg0, &effect->Center);
    func_800BBA84(0x69, arg1, 0x40);
}
