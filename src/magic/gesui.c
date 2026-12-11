//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/inline_c.h>

extern s16 D_801C1104;
extern u16 D_801C1106;
s16 func_801B01FC(s16 angle, s16 column);
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[0x1C];
} ScopeData;
extern s16 D_801DB10C;
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B0290(void);
extern u8 D_801C1108[2][0xC000];

extern u_long D_801B0E9C[];
extern s16 D_801D910C[0x1000];
extern s16 D_801C10EC;
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0BE8();

void func_801B0D44(s32 targetMask, s32 actor);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Center;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 Kind; // index into D_801C10FC
    /* 0x1C */ char pad1C[4];
} GesuiData; // size:0x20

extern GesuiData g_BattleEffectSlots[];
// The frame fields of a sprite descriptor. Its first 8 bytes end D_801C10EC.
extern u16 D_801C10F8[2];
extern SpriteAnim* D_801C10FC[2];
extern void* D_801D9108;

static void func_801B0000(s32 targetMask, s32 partIndex) { func_801B0BE8(targetMask, partIndex); }

static void func_801B0020(s32 targetMask, s32 actor) { func_801B0D44(targetMask, actor); }

static void func_801B0040(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D9108 = D_801C1108[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B00AC(void) {
    GesuiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Kind == 0 ? 0x1800 : 0x2800, 0);
    D_801C10F8[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C10F8 - 8);
    desc->frames = D_801C10FC[effect->Kind];
    D_801D9108 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D9108);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801C10FC[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B01AC(u8* first, u8* second) {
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

s16 func_801B01FC(s16 angle, s16 column) {
    s32 height;
    s32 wave;

    if ((u16)angle > 0x800) {
        angle = 0;
    }
    height = -D_801D910C[angle] * 625;
    wave = D_801D910C[column * 96 + 256];
    return ((wave * ((height << 6) >> 16)) << 4) >> 16;
}

void func_801B0290(void) {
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
    scroll = (u16)effect->AnimationFrame * D_801C1106 - 1000;
    tpage = GetTPage(0, 1, 0x300, 0);
    clut = GetClut(0x80, 0x1E0);
    poly = D_801D9108;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (row = -4; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            textureRow = row - scroll / 1000;
            vertices[0].vx = (column - 8) * 1000;
            vertices[1].vx = (column - 8) * 1000 + 1000;
            vertices[2].vx = (column - 8) * 1000;
            vertices[3].vx = (column - 8) * 1000 + 1000;
            vertices[0].vz = (scroll + (textureRow - 8) * 1000) * D_801C10EC;
            vertices[1].vz = (scroll + (textureRow - 8) * 1000) * D_801C10EC;
            vertices[2].vz = (scroll + (textureRow - 8) * 1000 + 1000) * D_801C10EC;
            vertices[3].vz = (scroll + (textureRow - 8) * 1000 + 1000) * D_801C10EC;
            vertices[0].vy = func_801B01FC(effect->AnimationFrame * 160 - textureRow * 400, column) - 200;
            vertices[2].vy = func_801B01FC(effect->AnimationFrame * 160 - (textureRow + 1) * 400, column) - 200;
            vertices[1].vy = func_801B01FC(effect->AnimationFrame * 160 - textureRow * 400, column + 1) - 200;
            vertices[3].vy = func_801B01FC(effect->AnimationFrame * 160 - (textureRow + 1) * 400, column + 1) - 200;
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
                *(s32*)&poly->r0 = D_801C1104 * 0x10101 + (D_801C1104 == 0x80 ? 0x2C000000 : 0x2E000000);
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
                    func_801B01AC(&poly->u0, &poly->u1);
                    func_801B01AC(&poly->u2, &poly->u3);
                }
                if ((textureRow & 7) >= 4) {
                    func_801B01AC(&poly->v0, &poly->v2);
                    func_801B01AC(&poly->v1, &poly->v3);
                }
                poly->tpage = tpage;
                poly->clut = clut;
                addPrim(&g_cDb->unk70[depth >> 2], poly);
                poly++;
            }
        }
    }
    D_801D9108 = poly;
    if (D_80062D98 == 0) {
        D_801C1106 -= 3;
        if (effect->AnimationFrame < 4) {
            D_801C1104 += 0x20;
        }
        if (effect->AnimationFrame >= 43) {
            D_801C1104 -= 0x10;
        }
        if (++effect->AnimationFrame == 50) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B07EC(void) {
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
            BattleEffectRegister(func_801B0290);
        }
        if ((u32)((u16)effect->AnimationFrame - 37) < 7) {
            for (i = 0; i < 10; i++) {
                if ((D_801DB10C >> i) & 1) {
                    next = &g_BattleEffectSlots[BattleEffectRegister(func_801B00AC)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &next->Pos);
                    next->Pos.vx += -300 + rand() % 600;
                    next->Pos.vy += -300 + rand() % 600;
                    next->Pos.vz += -300 + rand() % 600;
                    next->Kind = 1;
                    next = &g_BattleEffectSlots[BattleEffectRegister(func_801B00AC)];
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
                if ((D_801DB10C >> i) & 1) {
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

void func_801B0BE8(s32 targetMask, s32 partIndex) {
    GesuiData* effect;
    s16 i;
    s32 mirror;

    BattleSetLoadTimToVram(D_801B0E9C, 0, 0, 0);
    D_801DB10C = targetMask;
    for (i = 0; i < 0x1000; i++) {
        D_801D910C[i] = rsin(i);
    }
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B07EC)];
    BattleGetPartPosition(partIndex, g_BattleModels[partIndex].boneIndices[9], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Center);
    if (effect->Pos.vz > effect->Center.vz) {
        mirror = D_801C10EC;
        D_801C10EC = -mirror;
    }
    func_800BBA84(0x132, partIndex, 0x40);
    BattleEffectRegister(func_801B0040);
}

void func_801B0D44(s32 targetMask, s32 actor) {
    GesuiData* next;
    s16 i;
    s32 mirror;

    BattleEffectRegister(func_801B0040);
    BattleSetLoadTimToVram(D_801B0E9C, 0, 0, 0);
    D_801DB10C = targetMask;
    for (i = 0; i < 0x1000; i++) {
        D_801D910C[i] = rsin(i);
    }
    next = &g_BattleEffectSlots[BattleEffectRegister(func_801B07EC)];
    BattleGetPartPosition(actor, g_BattleModels[actor].boneIndices[9], &next->Pos);
    BattleEntityGetCenter(targetMask, &next->Center);
    if (next->Pos.vz < next->Center.vz) {
        mirror = D_801C10EC;
        D_801C10EC = -mirror;
    }
    func_800BBA84(0x132, actor, 0x40);
}
