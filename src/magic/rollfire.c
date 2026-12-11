//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

extern u_long D_801B093C[];
extern s32 D_801DCE64;
extern s32 D_801DCE68;
void func_801B0610(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ s16 unk1E;
} ThunderData; // size:0x20

extern ThunderData D_801DCE6C[200];
extern ThunderData g_BattleEffectSlots[];
extern void* D_801DCE60;
extern u8 D_801BCE60[2][MAGIC_PAGE_SIZE];
void func_801B0020(ThunderData* particle);

void func_801B08C4(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B08C4(targetMask, callbackArg); }

s32 rand();
extern s16 D_801BCE34;
extern SVECTOR* D_801BCE38;

void func_801B0020(ThunderData* particle) {
    s16 nextFrame;
    s16 posY;
    s32 sinValue;
    s16* frameSlot;

    sinValue = rsin(((s16)particle->Flags * particle->AnimationFrame) / 20);
    posY = (u16)particle->Pos.vy + ((s32)(particle->unk0C.vy * sinValue) >> 0xC) + (u16)particle->TargetIndex;
    D_801BCE38->vy = posY;
    if ((posY << 0x10) > 0) {
        D_801BCE38->vy = -rand(D_801BCE38) % 100;
    }
    D_801BCE38->vx = (u16)particle->Pos.vx + ((s32)(particle->unk0C.vx * sinValue) >> 0xC);
    D_801BCE38->vz = (u16)particle->Pos.vz + ((s32)(particle->unk0C.vz * sinValue) >> 0xC);
    frameSlot = &D_801BCE34;
    *frameSlot = (s16)((s32)(particle->AnimationFrame * 0xA) / (s16)particle->unk1E);
    BattleSetBillboardMatrix(D_801BCE38, 0x1800, -0x180);
    D_801DCE60 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801DCE60);
    if (D_80062D98 == 0) {
        nextFrame = (u16)particle->AnimationFrame + 1;
        particle->AnimationFrame = nextFrame;
        if (nextFrame >= particle->unk1E) {
            particle->StartFrame = -1;
            return;
        }
        particle->TargetIndex = (u16)particle->TargetIndex + (u16)particle->Scale;
        particle->Scale = (u16)particle->Scale + particle->ScaleStep;
    }
}

static void func_801B0230(void) {
    s32 activeCount;
    s32 freeFrame;
    ThunderData* particle;
    s32 i;
    ThunderData* effect;

    activeCount = 0;
    freeFrame = -1;
    particle = D_801DCE6C;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 0x1900; particle++, i += 0x20) {
        if (*(s16*)((u8*)D_801DCE6C + i) != freeFrame) {
            func_801B0020(particle);
            activeCount++;
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 3) {
        effect->StartFrame = -1;
    }
}

static void func_801B02F4(void) {
    s32 fill;
    s32 i;

    fill = -1;
    for (i = 0x18E0; i >= 0; i -= 0x20) {
        *(s16*)((u8*)D_801DCE6C + i) = fill;
    }
}

static ThunderData* func_801B0320(void) {
    s32 freeFrame = -1;
    ThunderData* particle;
    s32 i;

    for (particle = D_801DCE6C, i = 0; i < 200; particle++, i++) {
        if (D_801DCE6C[i].StartFrame == freeFrame) {
            D_801DCE6C[i].StartFrame = 0;
            D_801DCE6C[i].AnimationFrame = 0;
            return particle;
        }
    }
    return NULL;
}

void func_801B0384(SVECTOR* position, SVECTOR* velocity, s32 phase, s32 count) {
    ThunderData* particle;
    s32 i;
    s32 sine;
    s32 speed;
    s32 randomSpeed;
    s16 coordinate;
    s32 jitterX;
    s32 jitterY;
    s32 jitterZ;
    s32 zSpeed;
    s32 offset;
    s32 jitter;

    for (i = 0; i < count; i++) {
        particle = PS1_NULL_SLOT(func_801B0320());
        particle->unk1E = rand() % 15 + 10;
        jitterX = rand();
        coordinate = position->vx - 50;
        particle->Pos.vx = coordinate + jitterX % 100;
        jitterY = rand();
        coordinate = position->vy - 50;
        particle->Pos.vy = coordinate + jitterY % 100;
        jitterZ = rand();
        coordinate = position->vz - 50;
        particle->Pos.vz = coordinate + jitterZ % 100;
        sine = rsin((phase << 12) / 6);
        randomSpeed = rand();
        offset = (sine << 10) >> 12;
        jitter = randomSpeed % 1024 + 0xE00;
        speed = offset + jitter;
        particle->unk0C.vx = (velocity->vx * speed) >> 12;
        particle->unk0C.vy = (velocity->vy * speed) >> 12;
        zSpeed = velocity->vz * speed;
        particle->TargetIndex = 0;
        particle->Scale = 75;
        particle->unk0C.vz = zSpeed >> 12;
        particle->ScaleStep = -(rand() % 5 + 5);
        particle->Flags = rand() % 128 + 0x400;
    }
}

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 pad06;
    /* 0x08 */ SVECTOR unk8;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 pad12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 pad16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 pad1A[3];
    /* 0x20 */ MATRIX unk20;
    /* 0x40 */ s32 unk40;
} RollfireBuffer; // size:0x44

void BattleComputeRelativeMatrix(BattleWorldView* view, void* arg1, MATRIX* arg2);
extern s32 D_80151AC0;
extern SVECTOR D_801BCE3C[4];
extern RollfireBuffer* D_801BCE5C;

void func_801B0610(void) {
    ThunderData* effect;
    s32 offset;
    u32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_801B02F4();
            BattleEffectRegister(func_801B0230);
            if (effect->AnimationFrame == 0) {
                BattleAkaoCommand(0x20, 0x40, 0x88);
            }
        }
        if ((u16)effect->AnimationFrame < 0x3AU) {
            BattleComputeRelativeMatrix(&g_BattleWorldView, (u8*)&D_80151AC0 + D_801DCE68 * 0xB9C, &D_801BCE5C->unk20);
            SetRotMatrix(&D_801BCE5C->unk20);
            offset = 0;
            SetTransMatrix(&D_801BCE5C->unk20);
            do {
                RotTrans((SVECTOR*)((u8*)D_801BCE3C + offset), (VECTOR*)&D_801BCE5C->unk10, &D_801BCE5C->unk40);
                D_801BCE5C->unk0 = D_801BCE5C->unk10;
                D_801BCE5C->unk2 = D_801BCE5C->unk14;
                D_801BCE5C->unk4 = D_801BCE5C->unk18;
                D_801BCE5C->unk8.vx = *(u16*)((u8*)D_801BCE3C + offset) * 8;
                D_801BCE5C->unk8.vy = *(u16*)((u8*)D_801BCE3C + 2 + offset) * 8;
                D_801BCE5C->unk8.vz = 0x960;
                ApplyRotMatrix(&D_801BCE5C->unk8, (VECTOR*)&D_801BCE5C->unk10);
                offset += 8;
                D_801BCE5C->unk8.vx = D_801BCE5C->unk10;
                D_801BCE5C->unk8.vy = D_801BCE5C->unk14;
                D_801BCE5C->unk8.vz = D_801BCE5C->unk18;
                func_801B0384(D_801BCE5C, &D_801BCE5C->unk8, effect->AnimationFrame, 2);
            } while (offset < 0x20);
        }
        if (effect->AnimationFrame == 0x32) {
            i = 0;
            do {
                if (((s32)D_801DCE64 >> i) & 1) {
                    func_800D5774(i);
                }
                i += 1;
            } while ((s32)i < 0xA);
        }
        if (effect->AnimationFrame == 0x4E) {
            BattleAkaoCommand(0x20, 0x40, 0);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0864(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DCE60 = D_801BCE60[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B08C4(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(D_801B093C, 0, 0, 0);
    D_801DCE64 = targetMask;
    D_801DCE68 = callbackArg;
    BattleEffectRegister(func_801B0864);
    BattleEffectRegister(func_801B0610);
}
