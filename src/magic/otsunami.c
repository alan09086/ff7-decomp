//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData;
extern u_long D_801B0D20[];
extern u8 D_801C0F8C[2][0xC000];
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Center;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 Kind; // index into D_801C10FC
    /* 0x1C */ char pad1C[4];
} GesuiData;
extern u16 D_801C0F7C[2];
extern SpriteAnim* D_801C0F80[2];
extern void* D_801D8F8C;
extern GesuiData g_BattleEffectSlots[];
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern s16 D_801D8F90[];
extern s16 D_801D9190[];
extern s16 D_801DAF90;
extern s16 D_801C0F70;
extern s16 D_801C0F88;
extern u16 D_801C0F8A;
s16 func_801B01DC(s16 angle, s16 column);
void func_801B0270(void);

void func_801B0BC8(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0BC8(targetMask, callbackArg); }

static void func_801B0020(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D8F8C = D_801C0F8C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    GesuiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Kind == 0 ? 0x1800 : 0x2800, 0);
    D_801C0F7C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C0F7C - 8);
    desc->frames = D_801C0F80[effect->Kind];
    D_801D8F8C = func_800D4D90(desc, g_cDb->unk70, 12, D_801D8F8C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C0F80[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B018C(u8* first, u8* second) {
    if (*first == 0) {
        *first = 0xFF;
    } else {
        *first = -*first;
    }
    if (*second == 0xFF) {
        *second = 0;
    } else {
        *second = -*second;
    }
}

s16 func_801B01DC(s16 angle, s16 column) {
    s32 unused[2];
    s16 scale;

    if ((u16)angle >= 0x801) {
        angle = 0;
    }
    scale = (-D_801D8F90[angle] * 2500) >> 12;
    return (D_801D9190[column * 0x60] * scale) >> 12;
}

void func_801B0270(void) {
    SVECTOR vertices[4];
    s32 depth;
    u16 clut;
    u16 tpage;
    GesuiData* effect;
    POLY_FT4* poly;
    s16 scroll;
    s16 row;
    s16 column;
    s16 textureRow;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scroll = (u16)effect->AnimationFrame * D_801C0F8A - 1000;
    tpage = GetTPage(0, 1, 0x300, 0);
    clut = GetClut(0x80, 0x1E0);
    poly = D_801D8F8C;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (row = -4; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            textureRow = row - scroll / 1000;
            vertices[0].vx = (column - 8) * 1000;
            vertices[1].vx = (column - 8) * 1000 + 1000;
            vertices[2].vx = (column - 8) * 1000;
            vertices[3].vx = (column - 8) * 1000 + 1000;
            vertices[0].vz = (scroll + (textureRow - 8) * 1000) * D_801C0F70;
            vertices[1].vz = (scroll + (textureRow - 8) * 1000) * D_801C0F70;
            vertices[2].vz = (scroll + (textureRow - 8) * 1000 + 1000) * D_801C0F70;
            vertices[3].vz = (scroll + (textureRow - 8) * 1000 + 1000) * D_801C0F70;
            vertices[0].vy = func_801B01DC(effect->AnimationFrame * 160 - textureRow * 400, column) - 200;
            vertices[2].vy = func_801B01DC(effect->AnimationFrame * 160 - (textureRow + 1) * 400, column) - 200;
            vertices[1].vy = func_801B01DC(effect->AnimationFrame * 160 - textureRow * 400, column + 1) - 200;
            vertices[3].vy = func_801B01DC(effect->AnimationFrame * 160 - (textureRow + 1) * 400, column + 1) - 200;
            gte_ldv3(&vertices[0], &vertices[1], &vertices[2]);
            gte_rtpt();
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_ldv0(&vertices[3]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            gte_avsz4();
            gte_stotz(&depth);
            if (depth > 0) {
                poly->tag = 0x09000000;
                PSYZ_TAG_WORD(poly, 0x09000000);
                *(s32*)&poly->r0 = D_801C0F88 * 0x10101 + (D_801C0F88 == 0x80 ? 0x2C000000 : 0x2E000000);
                poly->u0 = column << 6;
                poly->v0 = textureRow << 6;
                poly->u1 = (column + 1) << 6;
                poly->v1 = textureRow << 6;
                poly->u2 = column << 6;
                poly->v2 = (textureRow + 1) << 6;
                poly->u3 = (column + 1) << 6;
                poly->v3 = (textureRow + 1) << 6;
                if (poly->u1 == 0) {
                    poly->u1 = poly->u3 = 0xFF;
                }
                if (poly->v2 == 0) {
                    poly->v2 = poly->v3 = 0xFF;
                }
                if ((column & 7) >= 4) {
                    func_801B018C(&poly->u0, &poly->u1);
                    func_801B018C(&poly->u2, &poly->u3);
                }
                if ((textureRow & 7) >= 4) {
                    func_801B018C(&poly->v0, &poly->v2);
                    func_801B018C(&poly->v1, &poly->v3);
                }
                poly->tpage = tpage;
                poly->clut = clut;
                addPrim(&g_cDb->unk70[depth >> 2], poly);
                poly++;
            }
        }
    }
    D_801D8F8C = poly;
    if (D_80062D98 == 0) {
        D_801C0F8A -= 3;
        if (effect->AnimationFrame < 4) {
            D_801C0F88 += 0x20;
        }
        if (effect->AnimationFrame >= 43) {
            D_801C0F88 -= 0x10;
        }
        if (++effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B07CC(void) {
    GesuiData* effect;
    GesuiData* next;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
            BattleFixedPointRampUpdateInit(0x1000, 4);
        }
        if (effect->AnimationFrame == 20) {
            BattleFixedPointRampUpdateInit(0, 8);
        }
        if (effect->AnimationFrame == 0) {
            BattleEffectRegister(func_801B0270);
        }
        if ((u32)((u16)effect->AnimationFrame - 37) < 7) {
            for (i = 0; i < 10; i++) {
                if ((D_801DAF90 >> i) & 1) {
                    next = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &next->Pos);
                    next->Pos.vx += -300 + rand() % 600;
                    next->Pos.vy += -300 + rand() % 600;
                    next->Pos.vz += -300 + rand() % 600;
                    next->Kind = 1;
                    next = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &next->Pos);
                    next->Pos.vx += -700 + rand() % 1400;
                    next->Pos.vy += -700 + rand() % 1400;
                    next->Pos.vz += -700 + rand() % 1400;
                    next->Kind = 0;
                }
            }
        }
        if (effect->AnimationFrame == 40) {
            for (i = 0; i < 10; i++) {
                if ((D_801DAF90 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 60) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0BC8(s32 targetMask, s32 callbackArg) {
    GesuiData* effect;
    s16 angle;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B0D20, 0, 0, 0);
    D_801DAF90 = (s16)targetMask;
    for (angle = 0; angle < 0x1000; angle++) {
        D_801D8F90[angle] = rsin(angle);
    }
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B07CC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Center);
    if (effect->Pos.vz > effect->Center.vz) {
        D_801C0F70 = -1 * D_801C0F70;
    }
    func_800BBA84(0x132, callbackArg, 0x40);
}
