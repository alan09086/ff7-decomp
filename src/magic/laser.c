//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[0x10];
    s16 TargetIndex;
    s16 CallbackArg;
    char pad18[8];
} LaserDirectorData;
void func_801B048C(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 TargetIndex;
    /* 0x0E */ u16 Scale;
    /* 0x10 */ s16 ScaleStep;
    /* 0x12 */ u16 Flags; // two mirror bits and a sprite-set bit, seeded at random
    /* 0x14 */ s16 DepthBias;
    /* 0x16 */ char pad16[0xA];
} ThunderaData; // size:0x20

extern u_long laser_texture_tim[];
extern ThunderaData g_BattleEffectSlots[];
extern void* D_801E88F4;
extern u8 D_801C88F4[2][MAGIC_PAGE_SIZE];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR From;
    SVECTOR To;
    char pad14[12];
} LaserBeamData;

void func_801B0020(void);
void func_801B0640(s32 target, s32 callbackArg);
static void func_801B06F4(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B06F4(targetMask, callbackArg); }

void func_801B0020(void) {
    SVECTOR screen[2];
    VECTOR direction;
    long interp;
    long flag;
    LaserBeamData* effect;
    POLY_FT4* poly;
    s32 depth;
    s32 projection;
    s16 frame;

    effect = (LaserBeamData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    depth = RotTransPers(&effect->From, (long*)&screen[0], &interp, &flag);
    depth += RotTransPers(&effect->To, (long*)&screen[1], &interp, &flag);
    depth /= 2;
    if (depth > 0) {
        poly = D_801E88F4;
        D_801E88F4 = poly + 1;
        direction.vx = screen[1].vx - screen[0].vx;
        direction.vy = screen[1].vy - screen[0].vy;
        direction.vz = 0;
        VectorNormal(&direction, &direction);
        projection = ReadGeomScreen();
        direction.vx = (projection * direction.vx / depth) >> 6;
        direction.vy = (projection * direction.vy / depth) >> 6;
        *(u32*)&poly->tag = 0x09000000;
        PSYZ_TAG_WORD(poly, 0x09000000);
        *(u32*)&poly->r0 = 0x2E808080;
        poly->x0 = screen[0].vx + direction.vy;
        poly->y0 = screen[0].vy - direction.vx;
        poly->x1 = screen[0].vx - direction.vy;
        poly->y1 = screen[0].vy + direction.vx;
        poly->x2 = screen[1].vx + direction.vy;
        poly->y2 = screen[1].vy - direction.vx;
        poly->x3 = screen[1].vx - direction.vy;
        poly->y3 = screen[1].vy + direction.vx;
        poly->u0 = poly->u1 = 0;
        poly->u2 = poly->u3 = 0xFF;
        poly->v0 = poly->v2 = effect->AnimationFrame * 0x20;
        poly->v1 = poly->v3 = (effect->AnimationFrame * 0x20) | 0x1F;
        poly->tpage = 0x2E;
        poly->clut = 0x7808;
        AddPrim((void*)OT_LINK(g_cDb->unk70[depth >> 2]), poly);
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 D_801C88E4;

void func_801B02F8(void) {
    ThunderaData* effect;
    s16* frameOut;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameOut = &D_801C88E4;
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, -0xC8);
    *frameOut = effect->AnimationFrame % 3;
    D_801E88F4 = func_800D4D90((SpriteRenderDesc*)(frameOut - 4), (u32**)g_cDb->unk70, 0xC, D_801E88F4);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801C88F0;

void func_801B03D8(void) {
    ThunderaData* effect;
    u16* frameOut;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameOut = &D_801C88F0;
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, -0xC8);
    *frameOut = (u16)effect->AnimationFrame;
    D_801E88F4 = func_800D4D90((SpriteRenderDesc*)(frameOut - 4), (u32**)g_cDb->unk70, 0xC, D_801E88F4);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B048C(void) {
    s32 unused[10]; // 0x28 bytes of frame that the function never uses
    LaserDirectorData* director;
    ThunderaData* effect;
    VECTOR hitPos;

    director = (LaserDirectorData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (director->AnimationFrame == 3) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0020)];
            BattleGetPartPosition(
                director->CallbackArg, g_BattleModels[director->CallbackArg].boneIndices[9], &effect->Pos);
            BattleGetPartPosition(director->TargetIndex, g_BattleModels[director->TargetIndex].boneIndices[0],
                                  (SVECTOR*)&effect->TargetIndex);
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B02F8)];
            effect->Pos.vx = hitPos.vx;
            effect->Pos.vy = hitPos.vy;
            effect->Pos.vz = hitPos.vz;
            BattleAkaoCommand(0x20, &effect->TargetIndex, 0x3A);
        } else if (director->AnimationFrame == 7) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B03D8)];
            BattleGetPartPosition(
                director->TargetIndex, g_BattleModels[director->TargetIndex].boneIndices[0], &effect->Pos);
            func_800D5774(director->TargetIndex);
            director->StartFrame = -1;
        }
        director->AnimationFrame++;
    }
}
void func_801B0640(s32 target, s32 callbackArg) {
    LaserDirectorData* effect;

    effect = (LaserDirectorData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B048C)];
    effect->TargetIndex = target;
    effect->CallbackArg = callbackArg;
}

static void func_801B0694(void) {
    ThunderaData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E88F4 = D_801C88F4[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

static void func_801B06F4(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(laser_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B0694);
    MagicAnimationRegister(targetMask, callbackArg, 1, func_801B0640);
}
