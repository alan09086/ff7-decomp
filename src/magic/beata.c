//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

extern CVECTOR D_800F5B70;
extern s16 D_801C2D2C;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Angle;
    /* 0x0E */ s16 AngleStep;
    /* 0x10 */ s16 Scale;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char pad14[0xC];
} BeataData;
extern s32 D_801C133C[];
extern void* D_801DAD30;
extern char D_801C2D30[];
extern char D_801CED30[];
extern Lv5DeathData* D_801DAD34;

void func_801B1184(s32 targetMask);

typedef struct {
    /* 0x00 */ s32 State;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s32 unk0C[4];
    /* 0x1C */ s32 unk1C;
} HeistScopeData; // size:0x20
extern u_long D_801B121C[];
extern s32 D_801DBC38;
void func_801B10DC(void);
extern HeistScopeData g_BattleEffectSlots[];
extern s32 D_801C2130[];

typedef struct {
    /* 0x00 */ OT_TYPE* orderingTable;
    /* 0x04 */ s32 depth;
    /* 0x08 */ void* buffer;
    /* 0x0C */ char pad0C[0x8];
    /* 0x14 */ s32 otz;
    /* 0x18 */ s32 flag;
    /* 0x1C */ MATRIX matrix;
    /* 0x3C */ SVECTOR pos;
    /* 0x44 */ char pad44[0x18];
    /* 0x5C */ s32 sxy;
    /* 0x60 */ s32 previousSxy;
    /* 0x64 */ s32 nearestDistance;
    /* 0x68 */ s32 secondDistance;
    /* 0x6C */ s32 nearestIndex;
    /* 0x70 */ s32 secondIndex;
} BeataRenderWork;

typedef struct {
    SVECTOR Pos;
    SVECTOR Velocity;
} BeataAttractor;
extern BeataAttractor D_801C2C2C[16];
void func_801B03FC(BeataRenderWork* work, SVECTOR* pos, SVECTOR* previous);

extern HeistScopeData D_801DAD38[];
extern SVECTOR D_801DBC3C;
void* func_801B0620(BeataRenderWork* work);

static void func_801B0000(void) {
    D_801DAD30 = g_dbIndex == 0 ? D_801C2D30 : D_801CED30;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DAD34 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B1184(targetMask); }

void func_801B0074(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    BeataData* effect;
    ModelRenderDesc* desc;
    s32 brightness;

    effect = (BeataData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->Angle;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vy = scale.vz = effect->Scale;
    scale.vz = scale.vx = (s16)(scale.vy / 3) + scale.vy;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C133C;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = brightness = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 42) {
        desc->color = brightness - (effect->AnimationFrame - 42) * 16;
    }
    D_801DAD30 = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, D_801DAD30);
    if (effect->AnimationFrame >= 50) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Angle += effect->AngleStep;
        effect->AnimationFrame++;
    }
}

void func_801B0238(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    BeataData* effect;
    ModelRenderDesc* desc;
    s32 brightness;

    effect = (BeataData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = effect->Angle;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vy = scale.vz = effect->Scale;
    scale.vz = scale.vx = (s16)(scale.vy / 3) + scale.vy;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C2130;
    desc->flags = 8;
    desc->uvOffset = 0;
    desc->color = brightness = 0x80;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 42) {
        desc->color = brightness - (effect->AnimationFrame - 42) * 16;
    }
    D_801DAD30 = func_800D29D4(desc, (u32**)g_cDb->unk70, 12, D_801DAD30);
    if (effect->AnimationFrame >= 50) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Angle += effect->AngleStep;
        effect->AnimationFrame++;
    }
}

void func_801B03FC(BeataRenderWork* work, SVECTOR* pos, SVECTOR* previous) {
    POLY_F4* quad;
    POLY_G3* tri;
    POLY_G3* next;
    s32 sxy;
    s32 previousSxy;

    gte_ldv0(pos);
    gte_rtps();
    gte_stflg(&work->flag);
    if (work->flag & 0x60000) {
        return;
    }
    gte_stsxy(&work->sxy);
    gte_stszotz(&work->otz);
    quad = work->buffer;
    tri = (POLY_G3*)(quad + 1);
    next = tri + 1;
    gte_ldv0(previous);
    gte_rtps();
    setPolyF4(quad);
    setPolyG3(tri);
    setRGB0(quad, 0x42, 0x32, 0x22);
    setRGB0(tri, 0x30, 0x14, 0x10);
    setRGB1(tri, 0x32, 0x16, 0x12);
    setRGB2(tri, 4, 4, 4);
    setSemiTrans(quad, 1);
    setSemiTrans(tri, 1);
    gte_stsxy(&work->previousSxy);
    sxy = work->sxy;
    previousSxy = work->previousSxy;
    *(s32*)&quad->x0 = sxy;
    *(s32*)&quad->x1 = sxy + 0x10001;
    *(s32*)&quad->x2 = sxy + 0xFFFF;
    *(s32*)&quad->x3 = sxy + 0x20000;
    *(s32*)&tri->x0 = sxy;
    *(s32*)&tri->x1 = sxy + 0x20000;
    *(s32*)&tri->x2 = previousSxy;
    addPrim(work->orderingTable + (work->otz >> work->depth), quad);
    addPrim(work->orderingTable + (work->otz >> work->depth), tri);
    work->buffer = next;
}

void* func_801B0620(BeataRenderWork* work) {
    s16* posZ;
    s16* posY;
    s16* posX;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 nearest;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    posZ = &D_801DAD38[0].Pos.vz;
    posY = posZ - 1;
    posX = posZ - 2;
    i = 0;
    do {
        if (D_801DAD38[i].State != 0) {
            x = *posX;
            y = *posY;
            z = *posZ;
            work->nearestDistance = work->secondDistance = 0x7FFFFFFF;
            for (j = 0; j < 16; j++) {
                nearest = work->nearestDistance;
                dx = x - D_801C2C2C[j].Pos.vx;
                dx = abs(dx);
                dy = y - D_801C2C2C[j].Pos.vy;
                dy = abs(dy);
                dz = z - D_801C2C2C[j].Pos.vz;
                dz = abs(dz);
                dx = dx + dy + dz;
                if (dx < nearest) {
                    if (nearest < work->secondDistance) {
                        work->secondDistance = nearest;
                        work->secondIndex = work->nearestIndex;
                    }
                    work->nearestDistance = dx;
                    work->nearestIndex = j;
                }
            }
            j = D_801DAD38[i].unk1C;
            if (D_80062D98 != 0) {
                dx = dy = dz = 0;
            } else {
                dx = D_801C2C2C[work->nearestIndex].Velocity.vx / j +
                     (D_801C2C2C[work->secondIndex].Velocity.vx >> 1) / j;
                dy = D_801C2C2C[work->nearestIndex].Velocity.vy / j +
                     (D_801C2C2C[work->secondIndex].Velocity.vy >> 1) / j;
                dz = D_801C2C2C[work->nearestIndex].Velocity.vz / j +
                     (D_801C2C2C[work->secondIndex].Velocity.vz >> 1) / j;
                D_801DAD38[i].State--;
            }
            work->pos.vx = x + dx;
            work->pos.vy = y + dy;
            work->pos.vz = z + dz;
            func_801B03FC(work, &work->pos, &D_801DAD38[i].Pos);
            *posX = work->pos.vx;
            *posY = work->pos.vy;
            *posZ = work->pos.vz;
        }
        posZ += 16;
        posY += 16;
        posX += 16;
        i++;
    } while ((s32)posZ < (s32)&D_801DAD38[120].Pos.vz);
    return work->buffer;
}

void func_801B0A04(void) {
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 k;
    u16* rowX;
    u16* rowY;
    u16* rowZ;
    SVECTOR* center;
    s32 xRange = 0x1F40;
    s32 yRange = 0xBB8;
    s32 zRange = 0x1F40;

    for (i = 0; i < 0x78; i++) {
        D_801DAD38[i].State = 0;
        x = (D_801DBC3C.vx + (rand() % xRange)) - (xRange >> 1);
        z = (D_801DBC3C.vz + (rand() % zRange)) - (zRange >> 1);
        y = -(rand() % yRange);
        if (x > 0) {
            if (x < 0x320) {
                x += 0x320;
            }
        } else if (x >= -0x31F) {
            x -= 0x320;
        }
        if (z > 0) {
            if (z < 0x320) {
                z += 0x320;
            }
        } else if (z >= -0x31F) {
            z -= 0x320;
        }
        D_801DAD38[i].Pos.vx = x;
        D_801DAD38[i].Pos.vy = y;
        D_801DAD38[i].Pos.vz = z;
        for (k = 3; k >= 0; k--) {
            D_801DAD38[i].unk0C[k] = 0;
        }
        D_801DAD38[i].unk1C = ((x & 0xF) + 0x56) + (z & 0xF) + ((y & 3) * 0x10);
    }

    i = 0;
    center = &D_801DBC3C;
    rowZ = &D_801C2C2C[0].Pos.vz;
    rowY = rowZ - 1;
    rowX = rowZ - 2;
    for (; i < 16; i++) {
        *rowX += center->vx;
        *rowY += center->vy;
        *rowZ += center->vz;
        rowX += 8;
        rowY += 8;
        rowZ += 8;
    }
}

void func_801B0C90(void) {
    BeataRenderWork* work;
    BeataData* effect;
    s16 first;
    s32 end;

    work = (BeataRenderWork*)0x1F800000;
    work->depth = 2;
    work->orderingTable = g_cDb->unk70;
    work->buffer = D_801DAD30;
    work->matrix = g_BattleWorldView.m;
    effect = (BeataData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DAD30 = func_801B0620(work);
    if (effect->AnimationFrame >= 0x36) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xC) {
            first = effect->unk12;
            end = first + 10;
            if (first < end) {
                s32 i = first;
                do {
                    D_801DAD38[i].State = rand() % 8 + 0x22;
                    i++;
                } while (i < end);
            }
            effect->unk12 = end;
        }
        effect->AnimationFrame = (s16)((u16)effect->AnimationFrame + 1);
    }
}

void func_801B0E28(void) {
    BeataData* effect;
    BeataData* spawned;
    s32 step;
    s32 frame;
    s16* intensity = &D_800F5B74;
    u16 frameIndex;
    u32 i;

    effect = (BeataData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_800D5138(0xA);
        }
        if (effect->AnimationFrame == 0xE) {
            BattleFixedPointRampReconfigure(0x24);
            spawned = (BeataData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            spawned->Pos = effect->Pos;
            spawned->Angle = 0;
            spawned->AngleStep = -0x10;
            spawned->Scale = (effect->Scale << 0xC) / 2200;
            spawned = (BeataData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0238)];
            spawned->Pos = effect->Pos;
            spawned->Pos.vy = -0x9C4;
            spawned->Angle = 0;
            spawned->AngleStep = -0xC;
            spawned->Scale = (effect->Scale << 0xC) / 2400;
            spawned = (BeataData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0C90)];
            spawned->unk12 = 0;
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
        }
        frameIndex = (u16)effect->AnimationFrame;
        if ((u32)(frameIndex - 0xE) < 0x14U) {
            step = (s16)frameIndex - 0xE;
            D_801C2D2C = step * 0xCC;
            if ((s16)(step * 0xCC) >= 0x1001) {
                D_801C2D2C = 0x1000;
            }
        }
        frame = effect->AnimationFrame;
        if (frame >= 0x40) {
            D_801C2D2C = 0x1000 - ((frame - 0x40) << 9);
            if (D_801C2D2C < 0) {
                D_801C2D2C = 0;
            }
        }
        if (effect->AnimationFrame == 0x3C) {
            for (i = 0; (s32)i < 10; i++) {
                if ((1 << i) & D_801DBC38) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 0x48) {
            D_801C2D2C = 0;
            effect->StartFrame = -1;
        }
        *intensity = D_801C2D2C;
        effect->AnimationFrame++;
    }
}

void func_801B10DC(void) {
    BeataData* effect;

    effect = (BeataData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = (BeataData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0E28)];
    BattleEntityGetCenter(D_801DBC38, &effect->Pos);
    effect->Scale = 0xF00;
    D_801DBC3C = effect->Pos;
    func_801B0A04();
}

void func_801B1184(s32 targetMask) {
    D_801DAD34 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)].State;
    BattleSetLoadTimToVram(D_801B121C, 0, 0, 0);
    BattleEffectRegister(func_801B10DC);
    D_801DBC38 = targetMask;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x8C);
}
