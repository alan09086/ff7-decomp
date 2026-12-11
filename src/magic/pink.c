//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

extern CVECTOR D_801C9B60;
extern SpriteRenderDesc D_801C9B8C[];
extern SpriteAnim* D_801C9B98[];

extern SVECTOR D_801C9BB0;
extern s16 D_801C9BAA;
static s16 func_801B1164(void);

void func_801B09DC(void);
extern void* D_80163C74;
extern s16 D_801C9BB8;
extern s16 D_801E1BD4;

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 AnimationFrame;
} SunaSprite;
extern SunaSprite D_801E1BD8[];

extern s16 D_801C9B4C;
extern s16 D_801C9B68;
extern VECTOR D_801C9B6C;
extern ModelRenderDesc D_801C9B7C;
extern s16 D_801E34D8;
void func_801B0884(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801C9A28;
extern u16 D_801C9B58[2];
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
extern u8 D_801C9BD0[2][0xC000];
extern void* D_801E1BD0;
extern Hari1000Data g_BattleEffectSlots[];
extern Hari1000Data D_801E2218[150];
static void func_801B1030(void);
void func_800BBA84(u16 soundId, s32 actor, s32 pan);

void func_801B11D4(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B11D4(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E1BD0 = D_801C9BD0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801C9B58[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C9B58 - 8);
    D_801E1BD0 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E1BD0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C9A28) {
            effect->StartFrame = -1;
        }
    }
}

static SunaSprite* func_801B0148(void) {
    s16 i;

    for (i = 0; i < 200; i++) {
        if (D_801E1BD8[i].Active == 0) {
            D_801E1BD8[i].Active = 1;
            D_801E1BD8[i].AnimationFrame = 0;
            return &D_801E1BD8[i];
        }
    }
    return NULL;
}

void func_801B01C8(Hari1000Data* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag[2]; // The stack reserves unused bytes after the GTE flag.
    s16 i;
    s16 brightness;
    s16 scale;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->Scale;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    i = 0;
    do {
        if (D_801E1BD8[i].Active) {
            pos.vx = (((rcos(D_801E1BD8[i].unk04) * D_801E1BD8[i].unk02 * D_801E1BD8[i].AnimationFrame) / 20) *
                      (effect->Rotation + 256)) >>
                     20;
            pos.vy = (((rsin(D_801E1BD8[i].unk04) * D_801E1BD8[i].unk02 * D_801E1BD8[i].AnimationFrame) / 20) *
                      (effect->Rotation + 256)) >>
                     20;
            pos.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, flag);
            pos.vx += (u16)effect->Pos.vx + (u16)effect->Velocity.vx * (u16)D_801E1BD8[i].AnimationFrame;
            pos.vy += (u16)effect->Pos.vy + (u16)effect->Velocity.vy * (u16)D_801E1BD8[i].AnimationFrame;
            pos.vz += (u16)effect->Pos.vz + (u16)effect->Velocity.vz * (u16)D_801E1BD8[i].AnimationFrame;
            brightness = D_801E1BD8[i].AnimationFrame < 17 ? 8 : 25 - D_801E1BD8[i].AnimationFrame;
            scale = D_801E1BD8[i].AnimationFrame * 64 + 0x800;
            BattleSetBillboardMatrix(&pos, scale, 0);
            D_801C9B60.r = D_801C9B60.g = D_801C9B60.b = brightness << 4;
            D_801E1BD0 = func_800D4D90((SpriteRenderDesc*)((u8*)&D_801C9B60 - 4), g_cDb->unk70, 12, D_801E1BD0);
        }
    } while (++i < 200);
}

void func_801B01C8(Hari1000Data* effect);

void func_801B04EC(void) {
    Hari1000Data* effect;
    SunaSprite* sprite;
    s32 randValue;
    s16 activeCount;
    u16 animFrame;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B01C8(effect);
    if (D_80062D98 == 0) {
        effect->Rotation += 0xA;
        if ((u32)((u16)effect->AnimationFrame - 1) < 0x18U) {
            for (i = 0; i < 4; i++) {
                sprite = func_801B0148();
                if (sprite != NULL) {
                    randValue = rand();
                    sprite->unk02 = randValue % 800;
                    sprite->unk04 = rand() & 0xFFF;
                }
            }
        }
        i = 0;
        activeCount = 0;
        for (; i < 0xC8; i++) {
            if (D_801E1BD8[i].Active != 0) {
                D_801E1BD8[i].unk04 -= 0x80;
                activeCount++;
                if (++D_801E1BD8[i].AnimationFrame == 0x19) {
                    D_801E1BD8[i].Active = 0;
                }
            }
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if ((s16)animFrame >= 0x1A && activeCount == 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06D4(void) {
    MATRIX matrix;
    MATRIX view;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->Velocity.vx = -(u16)effect->AnimationFrame * 128;
    RotMatrixYXZ(&effect->Velocity, &matrix);
    D_801C9B6C.vy = effect->unk18;
    D_801C9B6C.vx = D_801C9B6C.vz = (effect->Rotation + 256) * 26;
    ScaleMatrix(&matrix, &D_801C9B6C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801C9B7C.color = D_801C9B68 << 4;
    D_801E1BD0 = func_800D29D4(&D_801C9B7C, (u_long**)g_cDb->unk70, 12, D_801E1BD0);
    if (D_80062D98 == 0) {
        effect->Rotation += 10;
        if (effect->AnimationFrame < 8) {
            D_801C9B68++;
        }
        if (effect->AnimationFrame >= 38) {
            D_801C9B68--;
        }
        if (++effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

// Near match: same instruction count; position-update registers and scheduling differ.
// Saved C body: .broker/near/pink-func_801B0884.c.
void func_801B0884(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &D_801E2218[D_801E34D8];
    BattleSetBillboardMatrix(&effect->Pos, (s16)((s32)effect->DepthBias * 0x800 + 0x800), 0);
    D_801C9B8C[0].frames = D_801C9B98[effect->DepthBias];
    D_801C9B8C[0].color.r = D_801C9B8C[0].color.g = D_801C9B8C[0].color.b =
        effect->AnimationFrame >= 0x16 ? (0x1E - (u8)effect->AnimationFrame) << 4 : 0x80;
    D_801E1BD0 = func_800D4D90(D_801C9B8C, g_cDb->unk70, 0xC, D_801E1BD0);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 0xA;
        frame = ++effect->AnimationFrame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B09DC(void) {
    MATRIX matrix;
    MATRIX rotMatrix;
    s32 depth;
    s16 scale;
    s16 i;
    s16 angle;
    u16 posX;
    u16 posZ;
    s32 heightSeed;
    s32 angleSeed;
    s32 speedSeed;
    Hari1000Data* effect;
    Hari1000Data* particle;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &depth);
    scale = (effect->AnimationFrame * 0xF0) + 0x800;
    matrix.m[2][2] = scale;
    matrix.m[1][1] = scale;
    matrix.m[0][0] = scale;
    RotMatrixYXZ(&D_801C9BB0, &rotMatrix);
    MulMatrix(&matrix, &rotMatrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801C9BAA;
    *frameSlot = effect->AnimationFrame * 0x64;
    D_801E1BD0 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801E1BD0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            particle = &D_801E2218[func_801B1164()];
            posX = effect->Pos.vx;
            particle->Pos.vx = posX;
            heightSeed = rand();
            particle->Pos.vy = -heightSeed % 100;
            posZ = effect->Pos.vz;
            particle->Pos.vz = posZ;
            angleSeed = rand();
            angle = angleSeed % 0x1000;
            particle->Velocity.vx = (u32)(rsin(angle) * 0xF) >> 0xA;
            particle->Velocity.vz = (u32)(rcos(angle) * 0xF) >> 0xA;
            speedSeed = rand();
            particle->Velocity.vy = -0x96 - (speedSeed % 50);
            particle->DepthBias = rand() % 2;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0C94(void) {
    SVECTOR delta;
    Hari1000Data* effect;
    Hari1000Data* next;
    s16 angle;
    s16 distance;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801C9BB8, 0, D_801C9BB8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 16) {
            D_801C9BB8 += 4;
        }
        if (effect->AnimationFrame >= 95) {
            D_801C9BB8 -= 4;
        }
        if (effect->AnimationFrame == 0) {
            angle = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B04EC)];
            next->Pos.vx = effect->Pos.vx;
            next->Pos.vy = effect->Pos.vy;
            next->Pos.vz = effect->Pos.vz;
            next->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 20;
            next->Velocity.vy = 0;
            next->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 20;
            next->Scale = angle;
            next->Rotation = 0;
            next = &g_BattleEffectSlots[BattleEffectRegister(func_801B06D4)];
            next->Pos.vx = effect->Pos.vx;
            next->Pos.vy = effect->Pos.vy;
            next->Pos.vz = effect->Pos.vz;
            next->Velocity.vz = 0x400;
            next->Velocity.vy = angle - 0x400;
            delta.vx = (u16)effect->Velocity.vx - (u16)effect->Pos.vx;
            delta.vz = (u16)effect->Velocity.vz - (u16)effect->Pos.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            next->Rotation = 0;
            next->unk18 = distance * 0x1500 / 2800;
        }
        if (effect->AnimationFrame == 48) {
            for (i = 0; i < 10; i++) {
                if ((D_801E1BD4 >> i) & 1) {
                    next = &g_BattleEffectSlots[BattleEffectRegister(func_801B09DC)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &next->Pos);
                }
            }
            func_800BBA84(0x19B, -1, 0x40);
        }
        if (effect->AnimationFrame == 80) {
            for (i = 0; i < 10; i++) {
                if ((D_801E1BD4 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if (++effect->AnimationFrame == 110) {
            D_801C9B4C = 1;
            effect->StartFrame = -1;
        }
    }
}

static void func_801B1030(void) {
    Hari1000Data* particle;
    Hari1000Data* effect;

    particle = D_801E2218;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (D_801E34D8 = 0; D_801E34D8 < 150; D_801E34D8++) {
        if (particle->StartFrame == 1) {
            func_801B0884();
            if (particle->StartFrame == -1) {
                particle->StartFrame = particle->AnimationFrame = 0;
            }
        }
        particle++;
    }
    if (D_801C9B4C == 1) {
        effect->StartFrame = -1;
    }
}

static void func_801B110C(void) {
    Hari1000Data* particle;
    s16 i;

    particle = D_801E2218;
    for (i = 0; i < 150; i++) {
        particle->AnimationFrame = 0;
        particle->StartFrame = 0;
        particle++;
    }
    BattleEffectRegister(func_801B1030);
}

static s16 func_801B1164(void) {
    Hari1000Data* particle;
    s16 i;

    particle = D_801E2218;
    for (i = 0; i < 150; i++, particle++) {
        if (particle->StartFrame == 0) {
            particle->StartFrame = 1;
            return i;
        }
    }
    func_800BBA84(6, -1, 0x40);
}

void func_801B0C94(void);
extern u32 D_801B12EC;

void func_801B11D4(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;
    s16 i;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(&D_801B12EC, 0, 0, 0);
    D_801E1BD4 = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C94)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Velocity);
    for (i = 0; i < 0xC8; i++) {
        D_801E1BD8[i].Active = 0;
    }
    func_801B110C();
    func_800BBA84(0x11F, callbackArg, 0x40);
}
