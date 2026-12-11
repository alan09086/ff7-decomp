//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"
#include <psxsdk/inline_c.h>

typedef struct {
    SVECTOR Pos;
    SVECTOR Velocity;
    u32 uvLeft;
    u32 uvRight;
} NanntokaParticle;

typedef struct {
    s32 pad00[3];
    s32 flags;
    SVECTOR corners[4];
    MATRIX matrix;
    MATRIX rotations[15];
} NanntokaScratch;

extern NanntokaParticle D_801DBEF8[21][40];
extern SVECTOR D_801E0DB8[15];
extern SVECTOR D_801E0E30[15];

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Lv5DeathData; // size:0x20

typedef struct {
    s32 left;
    s32 right;
} NanntokaUV; // size:0x8

typedef struct {
    union {
        u32 word;
        u8 bytes[4];
    } head;
    u8 pad04[3];
    u8 code;
    u32 command;
    u16 sourceX, sourceY;
    u16 destX, destY;
    u16 width, height;
} NanntokaImageMove;

extern NanntokaUV D_801C3E94[];
extern s32* D_801C3EE4[];
extern void* D_801DBEF0;
extern s32 D_801C3470;
extern s32 D_801E2DEC;
extern s32 D_801E2DF0;
extern u8 D_800F8380;
extern char D_801C3EF0[];
extern char D_801CFEF0[];
extern Lv5DeathData* D_801DBEF4;
extern Lv5DeathData g_BattleEffectSlots[];

typedef struct {
    /* 0x00 */ s16 PosX;
    /* 0x02 */ s16 PosY;
    /* 0x04 */ s16 PosZ;
    /* 0x06 */ s16 Active;
    /* 0x08 */ s16 VelocityX;
    /* 0x0A */ s16 VelocityY;
    /* 0x0C */ s16 VelocityZ;
    /* 0x0E */ s16 Size;
    /* 0x10 */ CVECTOR Color;
} ParticleData; // size:0x14
extern ParticleData D_801E0EA8[];

void func_801B0240(void);
void func_801B14B8(void);
void func_801B1D48(void);
void func_801B079C(NanntokaScratch* scratch);
void func_801B2190(s32 targetMask);
void func_801B008C(s32 arg0);

static void func_801B0018(void) {
    D_801DBEF0 = g_dbIndex == 0 ? D_801C3EF0 : D_801CFEF0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DBEF4 = -1;
    }
}

static void func_801B006C(s32 targetMask) { func_801B2190(targetMask); }

void func_801B008C(s32 arg0) {
    NanntokaImageMove* prim;
    s16 xRight;
    u16 x;
    u16 y;
    u16 primY;

    prim = D_801DBEF0;
    prim[0].head.bytes[3] = 5;
    prim[0].code = 1;
    prim[1].head.bytes[3] = 5;
    prim[1].code = 1;
    prim[2].head.bytes[3] = 5;
    prim[2].code = 1;
    prim[3].head.bytes[3] = 5;
    prim[3].code = 1;
    prim[0].command = 0x80000000;
    prim[1].command = 0x80000000;
    prim[2].command = 0x80000000;
    prim[3].command = 0x80000000;
    x = (u16)g_cDb->disp.disp.x;
    xRight = x + 0xF0;
    prim[0].sourceX = x;
    prim[3].sourceX = xRight;
    prim[2].sourceX = xRight;
    prim[1].sourceX = xRight;
    y = (u16)g_cDb->disp.disp.y;
    prim[0].width = 0xF0;
    prim[3].width = 0x50;
    prim[2].width = 0x50;
    prim[1].width = 0x50;
    prim[0].sourceY = prim[1].sourceY = y;
    primY = prim[1].sourceY;
    prim[0].height = 0xA8;
    prim[3].height = 0x38;
    prim[2].height = 0x38;
    prim[1].height = 0x38;
    prim[2].sourceY = (s16)(primY + 0x38);
    prim[3].sourceY = (s16)(primY + 0x70);
    prim[1].destX = 0x300;
    prim[0].destX = 0x300;
    prim[2].destX = 0x350;
    prim[3].destY = 0xA8;
    prim[2].destY = 0xA8;
    prim[1].destY = 0xA8;
    prim[3].destX = 0x3A0;
    prim[0].destY = 0;
    addPrim(&g_cDb->unk70[arg0], &prim[0]);
    addPrim(&g_cDb->unk70[arg0], &prim[1]);
    addPrim(&g_cDb->unk70[arg0], &prim[2]);
    addPrim(&g_cDb->unk70[arg0], &prim[3]);
    D_801DBEF0 = prim + 4;
}

void func_801B0240(void) {
    s32 screenX;
    s32 screenY;
    s32 depth;
    s32 row;
    s32 column;
    s32 x;
    s32 y;
    s32 rowVelocity;
    s32 velocityY;
    s16 velocityZ;
    s32 u;
    s32 uv;
    s32 velocityX;
    s32 pixelX;
    s32 range;
    s32 speed;
    s16 mask;
    s16 posX;
    s16 pad;

    u = (u32)GetTPage(2, 0, 0x300, 0) << 16;
    depth = ReadGeomScreen() * 4;
    ReadGeomOffset(&screenX, &screenY);
    for (row = 0, y = -48; row < 21; y += 2, row++) {
        column = 0;
        rowVelocity = y;
        x = -40;
        for (; column < 40; column++) {
            D_801DBEF8[row][column].Pos.vz = depth;
            pixelX = column << 3;
            posX = pixelX - (s16)(screenX - 4);
            D_801DBEF8[row][column].Pos.vx = posX;
            D_801DBEF8[row][column].Pos.vy = (row << 3) - (s16)(screenY - 4);
            pad = rand() % 15;
            D_801DBEF8[row][column].Pos.pad = pad;
            speed = rand();
            mask = speed & 3;
            velocityY = rowVelocity - mask;
            D_801DBEF8[row][column].Velocity.vy = velocityY;
            speed %= 5;
            velocityZ = -(((32 - row) << 1) * speed);
            velocityX = x - ((column - 20) >> 1);
            D_801DBEF8[row][column].Velocity.vx = velocityX;
            uv = (row << 11) | pixelX;
            D_801DBEF8[row][column].uvLeft = uv;
            D_801DBEF8[row][column].uvRight = (uv + 8) | u;
            D_801DBEF8[row][column].Velocity.vz = velocityZ;
            x += 2;
        }
    }
    for (row = 0, speed = 21; row < 7; row++, speed++) {
        for (column = 30, u = 0; column < 40; column++, u++) {
            D_801DBEF8[row][column].uvLeft = (speed << 11) | (u << 3);
            D_801DBEF8[row][column].uvRight &= 0xFFFF0000;
            D_801DBEF8[row][column].uvRight |= D_801DBEF8[row][column].uvLeft + 8;
        }
    }
    for (row = 7, speed = 21; row < 14; row++, speed++) {
        for (column = 30, u = 10; column < 40; column++, u++) {
            D_801DBEF8[row][column].uvLeft = (speed << 11) | (u << 3);
            D_801DBEF8[row][column].uvRight &= 0xFFFF0000;
            D_801DBEF8[row][column].uvRight |= D_801DBEF8[row][column].uvLeft + 8;
        }
    }
    for (row = 14, speed = 21; row < 21; row++, speed++) {
        for (column = 30, u = 20; column < 40; column++, u++) {
            D_801DBEF8[row][column].uvLeft = (speed << 11) | (u << 3);
            D_801DBEF8[row][column].uvRight &= 0xFFFF0000;
            D_801DBEF8[row][column].uvRight |= D_801DBEF8[row][column].uvLeft + 8;
        }
    }
    for (row = 0; row < 15; row++) {
        D_801E0DB8[row].vx = D_801E0DB8[row].vy = D_801E0DB8[row].vz = 0;
        range = row * 48 + 72;
        D_801E0E30[row].vx = rand() % (range * 2) - range;
        D_801E0E30[row].vy = rand() % (range * 2) - range;
        D_801E0E30[row].vz = rand() % (range * 2) - range;
    }
}

void func_801B079C(NanntokaScratch* scratch) {
    s32 i;
    s32 j;
    POLY_FT4* quad;
    s16* rotationZ;
    s16* rotationY;
    s16* rotationX;
    SVECTOR* corners;
    s32 value;
    u16 nextX, nextY, nextZ;
    s32 uvRight;
    s32 uvBottomLeft, uvBottomRight;

    i = 0;
    rotationZ = &D_801E0DB8[0].vz;
    rotationY = rotationZ - 1;
    rotationX = rotationZ - 2;
    scratch->corners[0].vx = -16;
    scratch->corners[0].vy = -16;
    scratch->corners[0].vz = 0;
    scratch->corners[1].vx = 16;
    scratch->corners[1].vy = -16;
    scratch->corners[1].vz = 0;
    scratch->corners[2].vx = -16;
    scratch->corners[2].vy = 16;
    scratch->corners[2].vz = 0;
    scratch->corners[3].vx = 16;
    scratch->corners[3].vy = 16;
    scratch->corners[3].vz = 0;
    for (; i < 15; i++) {
        RotMatrix(&D_801E0DB8[i], &scratch->rotations[i]);
        if (D_80062D98 == 0) {
            *rotationX += D_801E0E30[i].vx;
            *rotationY += D_801E0E30[i].vy;
            *rotationZ += D_801E0E30[i].vz;
        }
        rotationZ += 4;
        rotationY += 4;
        rotationX += 4;
    }
    quad = D_801DBEF0;
    i = 0;
    corners = scratch->corners;
    for (; i < 21; i++) {
        for (j = 0; j < 40; j++) {
            scratch->matrix.t[0] = D_801DBEF8[i][j].Pos.vx << 2;
            scratch->matrix.t[1] = D_801DBEF8[i][j].Pos.vy << 2;
            scratch->matrix.t[2] = D_801DBEF8[i][j].Pos.vz;
            gte_SetRotMatrix(&scratch->rotations[D_801DBEF8[i][j].Pos.pad]);
            gte_SetTransMatrix(&scratch->matrix);
            gte_ldv3(corners, &scratch->corners[1], &scratch->corners[2]);
            gte_rtpt();
            if (D_80062D98 == 0) {
                value = D_801DBEF8[i][j].Velocity.vz;
                nextZ = D_801DBEF8[i][j].Pos.vz + value;
                value -= value >> 4;
                nextX = D_801DBEF8[i][j].Pos.vx + D_801DBEF8[i][j].Velocity.vx;
                nextY = D_801DBEF8[i][j].Pos.vy + D_801DBEF8[i][j].Velocity.vy;
                D_801DBEF8[i][j].Pos.vx = nextX;
                D_801DBEF8[i][j].Pos.vz = nextZ;
                D_801DBEF8[i][j].Velocity.vz = value;
                D_801DBEF8[i][j].Pos.vy = nextY;
                D_801DBEF8[i][j].Velocity.vy += 5;
            }
            gte_stflg(&scratch->flags);
            if (!(scratch->flags & 0x60000)) {
                gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
                gte_ldv0(&scratch->corners[3]);
                gte_rtps();
                value = D_801DBEF8[i][j].uvLeft;
                *(s32*)&quad->r0 = 0x808080;
                *(s32*)&quad->u0 = value;
                uvRight = D_801DBEF8[i][j].uvRight;
                uvBottomLeft = value + 0x800;
                uvBottomRight = value + 0x808;
                *(s32*)&quad->u2 = uvBottomLeft;
                *(s32*)&quad->u3 = uvBottomRight;
                *(s32*)&quad->u1 = uvRight;
                gte_stsxy(&quad->x3);
                setlen(quad, 9);
                setcode(quad, 0x2C);
                addPrim(&g_cDb->unk70[4], quad);
                quad++;
            }
        }
    }
    D_801DBEF0 = quad;
}

void func_801B0BF8(void) {
    Lv5DeathData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B079C((void*)0x1F800000);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0C74(void) {
    Lv5DeathData* effect;
    POLY_FT4* poly;
    s32 uBase;
    s32 vBase;
    s32 leftXY;
    s32 rightXY;
    s32 texOffset;
    s32 count;

    leftXY = 0;
    rightXY = 0x140;
    count = 0;
    poly = D_801DBEF0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    uBase = D_801C3E94[effect->AnimationFrame].left;
    vBase = D_801C3E94[effect->AnimationFrame].right;
    do {
        texOffset = ((count * 7) / 10) << 8;
        *(s32*)&poly->x0 = leftXY;
        *(s32*)&poly->x1 = rightXY;
        *(s32*)&poly->x3 = rightXY + 0x20000;
        setlen(poly, 9);
        *(s32*)&poly->x2 = leftXY + 0x20000;
        *(s32*)&poly->r0 = 0x606060;
        *(s32*)&poly->u0 = uBase + texOffset;
        *(s32*)&poly->u1 = vBase + texOffset;
        *(s32*)&poly->u2 = uBase + texOffset + 0x10000;
        *(s32*)&poly->u3 = vBase + texOffset + 0x10000;
        setcode(poly, 0x2E);
        leftXY += 0x10000;
        rightXY += 0x10000;
        count++;
        addPrim(&g_cDb->unk70[4], poly);
        poly++;
    } while (count < 0xAA);
    D_801DBEF0 = poly;
    if (effect->AnimationFrame >= 9) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801C2294;

void func_801B0E10(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 scaleFactor;
    s16 vx;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0x400;
    rot.vy = effect->unk14;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scaleFactor = effect->unk1C;
    scale.vz = scaleFactor;
    scale.vy = scaleFactor;
    scale.vx = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C2294;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801DBEF0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBEF0);
    if (effect->AnimationFrame >= 0x87) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        vx = effect->Pos.vx;
        if (vx < 0) {
            effect->Pos.vx = vx + 2;
        }
        effect->Pos.vy = (u16)effect->Pos.vy - 3;
        effect->Pos.vz = (u16)effect->Pos.vz + 0x50;
        if (effect->AnimationFrame < 0x3C) {
            effect->unk14 += effect->unk16;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0FAC(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 scaleFactor;
    s32* model;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = effect->unk14;
    rot.vy = effect->unk18;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scaleFactor = effect->unk1C;
    scale.vz = scaleFactor;
    scale.vy = scaleFactor;
    scale.vx = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    model = D_801C3EE4[effect->unk1E];
    desc->flags = 0;
    desc->uvOffset = 0;
    desc->color = 0x80;
    desc->tpage = 0;
    desc->clut = 0;
    desc->model = model;
    D_801DBEF0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBEF0);
    if (effect->AnimationFrame >= 0x41) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + effect->Scale;
        effect->Pos.vy += effect->u.TargetIndex;
        effect->Pos.vz += effect->unk10;
        effect->AnimationFrame++;
        effect->unk14 += effect->unk16;
        effect->unk18 += effect->unk1A;
    }
}

void func_801B1154(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 scaleFactor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->unk10;
    rot.vz = effect->Scale;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scaleFactor = effect->unk14;
    scale.vz = scaleFactor;
    scale.vy = scaleFactor;
    scale.vx = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C3470;
    desc->flags = 8;
    desc->color = 0x30;
    desc->uvOffset = 0;
    desc->tpage = 0x20;
    desc->clut = 0;
    D_801DBEF0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBEF0);
    if (effect->AnimationFrame >= 0xC9) {
        effect->StartFrame = -1;
        if (D_801E2DEC != 0) {
            BattleEffectRegister(func_801B0BF8);
            D_801E2DEC = 0;
            func_801B008C(6);
        }
    }
    if (D_80062D98 == 0) {
        u16 nextFrame = (u16)effect->AnimationFrame + 1;

        effect->Scale += (u16)effect->u.TargetIndex;
        effect->unk10 += effect->unk12;
        effect->AnimationFrame = nextFrame;
    }
}

extern /*?*/ s32 D_801C3244;

void func_801B12F4(void) {
    SVECTOR angle;
    MATRIX matrix;
    VECTOR scale;
    s32 unused; // 4 bytes of frame that the function never uses
    Lv5DeathData* effect;
    s16 scaleFactor;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&angle, &matrix);
    matrix.t[0] = -0xAA;
    matrix.t[1] = -0x82;
    matrix.t[2] = 0x200;
    scaleFactor = (s16)effect->unk14;
    scale.vx = scale.vy = scale.vz = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    *(s32**)0x1F800000 = &D_801C3244;
    *(s32*)0x1F800004 = 0x88;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000A = 0;
    *(s16*)0x1F80000C = 0;
    *(s16*)0x1F80000E = 0;
    D_801DBEF0 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u32**)g_cDb->unk70, 0xC, D_801DBEF0);
    if (effect->AnimationFrame >= 0x32) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            effect->unk14 += effect->unk16;
        }
        if (effect->AnimationFrame == 0x1E) {
            effect->unk16 = (s16)effect->unk14 / 20;
        }
        if (effect->AnimationFrame >= 0x1F) {
            effect->unk14 -= effect->unk16;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B14B8(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        switch (effect->unk1C) {
        case 0:
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B12F4)];
            child->unk14 = 0;
            child->unk16 = 0xA3;
            effect->unk1C++;
            break;
        case 1:
            if (effect->AnimationFrame == 0x17) {
                D_800F8380 |= 7;
                for (i = 0; i < 10; i++) {
                    g_BattleModels[i].specialFlags |= 2;
                }
            }
            if (effect->AnimationFrame == 0x18) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1154)];
                child->Pos.vx = 0;
                child->Pos.vy = -0x474;
                child->Pos.vz = 0x4BC8;
                child->Scale = 0x100;
                child->u.TargetIndex = 4;
                child->unk10 = 0;
                child->unk12 = 6;
                child->unk14 = 0xE66;
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1154)];
                child->Pos.vy = -0x460;
                child->Pos.vz = 0x4A9C;
                child->u.TargetIndex = 3;
                child->Pos.vx = 0;
                child->Scale = 0;
                child->unk10 = 0;
                child->unk12 = 4;
                child->unk14 = 0xD99;
                effect->unk1C++;
            }
            break;
        case 2:
            if (effect->AnimationFrame == 0x22) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FAC)];
                child->Pos.vx = -0x514;
                child->Pos.vy = 0x64;
                child->Pos.vz = 0x7D0;
                child->Scale = 0x3F;
                child->u.TargetIndex = -0xB;
                child->unk10 = -0x22;
                child->unk16 = 0x20;
                child->unk1A = 0x18;
                child->unk14 = 0;
                child->unk18 = 0;
                child->unk1C = 0x200;
                child->unk1E = 0;
            }
            if (effect->AnimationFrame == 0x23) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FAC)];
                child->Pos.vx = -0x514;
                child->Pos.vy = -0x64;
                child->Pos.vz = 0x898;
                child->Scale = 0x34;
                child->u.TargetIndex = 3;
                child->unk10 = -0x40;
                child->unk16 = 0x14;
                child->unk1A = 0x26;
                child->unk1C = 0x1F4;
                child->unk14 = 0;
                child->unk18 = 0;
                child->unk1E = 1;
            }
            if (effect->AnimationFrame == 0x25) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FAC)];
                child->Pos.vx = 0x514;
                child->Pos.vy = 0x50;
                child->Pos.vz = 0x708;
                child->Scale = -0x27;
                child->u.TargetIndex = -4;
                child->unk10 = -0x16;
                child->unk16 = 0x1C;
                child->unk1A = 0x24;
                child->unk1C = 0x199;
                child->unk14 = 0;
                child->unk18 = 0;
                child->unk1E = 2;
                effect->unk1C++;
            }
            break;
        case 3:
            if (effect->AnimationFrame == 0x5A) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E10)];
                child->Pos.vx = -0xC8;
                child->Pos.vy = -0x28;
                child->Pos.vz = 0x200;
                child->unk14 = -0x400;
                child->unk16 = 0x11;
                child->unk1C = 0xB60;
                effect->unk1C++;
            }
            break;
        case 4:
            if (effect->AnimationFrame == 0xE1) {
                D_800F8380 &= 0xF8;
                for (i = 0; i < 10; i++) {
                    g_BattleModels[i].specialFlags &= 0xFD;
                }
                effect->unk1C++;
            }
            break;
        case 5:
            break;
        }
        if (effect->AnimationFrame == 0xFA) {
            for (i = 0; i < 10; i++) {
                if ((1 << i) & D_801E2DF0) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 0xFF) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

typedef struct {
    char pad00[0xC];
    s32 Flags;
    SVECTOR Start;
    SVECTOR End;
    char pad20[8];
    SVECTOR Target;
    MATRIX Matrix;
    char pad50[0x1F0];
    VECTOR Delta;
} NanntokaRenderContext;

extern u16 D_800D3544;
extern u16 D_800D3546;

void func_801B192C(NanntokaRenderContext* context, s32 acceleration) {
    s32 i;
    LINE_G2* line;
    s32 weight;
    s32 shiftedWeight;
    s32 color;
    u16 velocityZ;

    context->Matrix.m[0][0] = context->Matrix.m[1][1] = context->Matrix.m[2][2] = 0x1000;
    context->Target.vy = -1100;
    context->Matrix.m[0][1] = context->Matrix.m[0][2] = context->Matrix.m[1][0] = context->Matrix.m[1][2] =
        context->Matrix.m[2][0] = context->Matrix.m[2][1] = 0;
    context->Matrix.t[0] = context->Matrix.t[1] = context->Matrix.t[2] = 0;
    context->Target.vx = 0;
    context->Target.vz = 20000;
    SetRotMatrix(&context->Matrix);
    SetTransMatrix(&context->Matrix);
    line = D_801DBEF0;
    for (i = 0; i < 300; i++) {
        if ((s16)D_801E0EA8[i].Active != 0) {
            D_800D3544++;
            if ((s16)D_801E0EA8[i].Active < 10) {
                if (D_80062D98 == 0) {
                    D_801E0EA8[i].PosX += (u16)D_801E0EA8[i].VelocityX;
                    D_801E0EA8[i].PosY += (u16)D_801E0EA8[i].VelocityY;
                    D_801E0EA8[i].PosZ += (u16)D_801E0EA8[i].VelocityZ;
                    D_801E0EA8[i].Active++;
                }
            } else {
                context->Start = *(SVECTOR*)&D_801E0EA8[i];
                context->Delta.vx = context->Target.vx - context->Start.vx;
                context->Delta.vy = context->Target.vy - context->Start.vy;
                context->Delta.vz = context->Target.vz - context->Start.vz;
                gte_ldv0(&context->Start);
                gte_rtps();
                shiftedWeight = (u16)D_801E0EA8[i].Size << 16;
                weight = shiftedWeight >> 16;
                context->End.vx = (u16)context->Start.vx + ((weight * context->Delta.vx) >> 12);
                context->End.vy = (u16)context->Start.vy + ((weight * context->Delta.vy) >> 12);
                context->End.vz = (u16)context->Start.vz + ((weight * context->Delta.vz) >> 12);
                gte_stsxy(&line->x0);
                gte_stflg(&context->Flags);
                if ((u16)(line->x0 + 40) >= 401 || (u16)(line->y0 + 40) >= 241 || (context->Flags & 0x60000)) {
                    D_801E0EA8[i].Active = 0;
                } else {
                    gte_ldv0(&context->End);
                    gte_rtps();
                    color = *(s32*)&D_801E0EA8[i].Color;
                    *(s32*)&line->r1 = 0x10304;
                    *(s32*)&line->r0 = color;
                    if (D_80062D98 == 0) {
                        D_801E0EA8[i].PosX += (u16)D_801E0EA8[i].VelocityX;
                        D_801E0EA8[i].PosY += (u16)D_801E0EA8[i].VelocityY;
                        D_801E0EA8[i].PosZ += (u16)D_801E0EA8[i].VelocityZ;
                        velocityZ = D_801E0EA8[i].VelocityZ;
                        D_801E0EA8[i].VelocityZ = velocityZ + ((s16)velocityZ >> 2) - (acceleration >> 1);
                        weight += (shiftedWeight >> 21) + (acceleration >> 1);
                    }
                    D_801E0EA8[i].Size = weight;
                    gte_stsxy(&line->x1);
                    setlen(line, 4);
                    setcode(line, 0x52);
                    addPrim(&g_cDb->unk70[0xFFC], line);
                    D_800D3546++;
                    line++;
                }
            }
        }
    }
    D_801DBEF0 = line;
}

typedef struct {
    u8 pad00[0x240];
    VECTOR Direction;
} NanntokaSpawnScratch;

void func_801B1D48(void) {
    Lv5DeathData* effect;
    NanntokaSpawnScratch* scratch;
    s32 count;
    s32 size;
    s16 spread;
    s32 spawned;
    s32 i;
    s32 slot;
    s32 speed;
    s32 randomSpeed;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B192C((NanntokaRenderContext*)0x1F800000, effect->AnimationFrame);
    scratch = (NanntokaSpawnScratch*)0x1F800000;
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if ((u32)(frame - 30) < 186) {
            if ((s16)frame < 100) {
                count = 7;
                size = (s16)frame;
            } else if ((s16)frame < 140) {
                count = 10;
                size = (s16)frame * 4;
            } else if ((s16)frame < 160) {
                count = 14;
                size = (s16)frame * 8;
            } else {
                count = 18;
                size = (s16)frame * 17;
            }
            spread = 5460;
            for (spawned = 0; spawned < count; spawned++) {
                i = 0;
                slot = -1;
                for (; i < 300; i++) {
                    if (D_801E0EA8[i].Active == 0) {
                        slot = i;
                        break;
                    }
                }
                if (slot < 0) {
                    break;
                }
                D_801E0EA8[slot].PosY = -1100;
                D_801E0EA8[slot].PosZ = 20000;
                D_801E0EA8[slot].PosX = 0;
                D_801E0EA8[slot].Active = 1;
                scratch->Direction.vx = rand() % spread - 2730;
                scratch->Direction.vy = rand() % spread - 2730;
                scratch->Direction.vz = -(rand() % 4096);
                VectorNormal(&scratch->Direction, &scratch->Direction);
                randomSpeed = rand() % 170 + 100;
                frame = effect->AnimationFrame;
                speed = (s16)frame + ((s16)frame >> 1);
                speed += randomSpeed;
                D_801E0EA8[slot].VelocityX = (speed * scratch->Direction.vx) >> 12;
                D_801E0EA8[slot].VelocityY = (speed * scratch->Direction.vy) >> 12;
                D_801E0EA8[slot].VelocityZ = (speed * scratch->Direction.vz) >> 12;
                D_801E0EA8[slot].Size = size;
                D_801E0EA8[slot].Color.r = ((u8)scratch->Direction.vx & 0x3F) + 0x48;
                D_801E0EA8[slot].Color.g = ((u8)scratch->Direction.vy & 0x3F) + 0x4A;
                D_801E0EA8[slot].Color.b = ((u8)scratch->Direction.vz & 0x3F) + 0x44;
            }
        }
        if (effect->AnimationFrame >= 225) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B20EC(void) {
    s32 i;

    for (i = 399 * sizeof(ParticleData); i >= 0; i -= sizeof(ParticleData)) {
        *(s16*)((u8*)&D_801E0EA8->Active + i) = 0;
    }
}

void func_801B2114(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    g_BattleEffectSlots[BattleEffectRegister(func_801B14B8)].unk1C = 0;
    BattleEffectRegister(func_801B1D48);
    func_801B0240();
    func_801B20EC();
}

extern u_long D_801B2234[];
extern s32 D_801E2DE8;

void func_801B2190(s32 targetMask) {
    D_801DBEF4 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0018)];
    BattleSetLoadTimToVram(D_801B2234, 0, 0, 0);
    BattleEffectRegister(func_801B2114);
    D_801E2DF0 = targetMask;
    D_801E2DEC = 1;
    D_801E2DE8 = 1;
    BattleAkaoCommand(0x21, 0x40, 0x127, 0x128);
}
