//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    DVECTOR* vertices[4];
    POLY_FT4 polys[2];
} TimedmgCell;

typedef union {
    DR_MOVE primitive;
    struct {
        PRIM_TAG(tag);
        u32 commands[2];
        s16 sourceX;
        s16 sourceY;
        s16 destX;
        s16 destY;
        s16 width;
        s16 height;
    } data;
} TimedmgMove;

extern TimedmgCell D_801B31E8[16][16];
extern POLY_F3 D_801B9A6C[2][16];
extern TimedmgMove D_801B9CEC[2];
extern MATRIX D_801B3168;
extern s32 D_801B9628[17][16];
extern DVECTOR D_801B91E8[17][16];
extern SpriteRenderDesc D_801B31BC;
extern VECTOR D_801B31C8;
extern VECTOR D_801B31D8;
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;

typedef struct {
    u8 bytes[8];
} PosBlock;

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

void BattleFixedPointRampUpdateInit(s32 rampIndex, s32 rampFrames);
void func_801B0020(SVECTOR* pos, s16* screenXY);
extern DVECTOR D_801B9A68;
extern SpriteRenderDesc D_801B3188;
extern MATRIX D_801B319C;
void func_801B06E0(s32 displacement, s32 phase, s32 strength);
void func_801B0124(s32 x, s32 y);
extern u8 D_801B9D1C[2][0x10000];
extern void* D_801D9D1C;
extern s16 g_BattleEffectCount;
extern s16 g_BattleEffectCursor;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B0DD0(void);
void func_801B0F74(void);
void func_801B128C(void);

void func_801B171C(s32 targetMask);

static void func_801B0000(s32 targetMask) { func_801B171C(targetMask); }

extern s32 D_801B3164;
extern u16 D_801B3160;

void func_801B0020(SVECTOR* pos, s16* screenXY) {
    s32 p;
    s32 flag;
    s16 x;
    s16 y;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(pos, (long*)screenXY, &p, &flag);
    x = screenXY[0];
    if (x < D_801B3164) {
        screenXY[0] = D_801B3164;
    } else if (0x13F - D_801B3164 < x) {
        screenXY[0] = 0x13F - D_801B3164;
    }
    y = screenXY[1];
    if (y < D_801B3164) {
        screenXY[1] = D_801B3164;
    } else if (0xA6 - D_801B3164 < y) {
        screenXY[1] = 0xA6 - D_801B3164;
    }
}

void func_801B0124(s32 x, s32 y) {
    s32 row;
    s32 col;

    for (row = 0; row < 16; row++) {
        for (col = 0; col < 16; col++) {
            D_801B31E8[row][col].polys[g_dbIndex].x0 = D_801B31E8[row][col].vertices[0]->vx + x;
            D_801B31E8[row][col].polys[g_dbIndex].y0 = D_801B31E8[row][col].vertices[0]->vy + y;
            D_801B31E8[row][col].polys[g_dbIndex].x1 = D_801B31E8[row][col].vertices[1]->vx + x;
            D_801B31E8[row][col].polys[g_dbIndex].y1 = D_801B31E8[row][col].vertices[1]->vy + y;
            D_801B31E8[row][col].polys[g_dbIndex].x2 = D_801B31E8[row][col].vertices[2]->vx + x;
            D_801B31E8[row][col].polys[g_dbIndex].y2 = D_801B31E8[row][col].vertices[2]->vy + y;
            D_801B31E8[row][col].polys[g_dbIndex].x3 = D_801B31E8[row][col].vertices[3]->vx + x;
            D_801B31E8[row][col].polys[g_dbIndex].y3 = D_801B31E8[row][col].vertices[3]->vy + y;
        }
    }
    for (row = 0; row < 16; row++) {
        D_801B9A6C[g_dbIndex][row].x0 = x;
        D_801B9A6C[g_dbIndex][row].y0 = y;
        D_801B9A6C[g_dbIndex][row].x1 = ((rsin(col << 8) * D_801B3164) >> 12) + x;
        D_801B9A6C[g_dbIndex][row].y1 = ((rcos(col << 8) * D_801B3164) >> 12) + y;
        D_801B9A6C[g_dbIndex][row].x2 = ((rsin((col + 1) << 8) * D_801B3164) >> 12) + x;
        D_801B9A6C[g_dbIndex][row].y2 = ((rcos((col + 1) << 8) * D_801B3164) >> 12) + y;
    }
    AddPrims(&g_cDb->unk4080[2], &D_801B31E8[0][0].polys[g_dbIndex], &D_801B31E8[15][15].polys[g_dbIndex]);
    AddPrims(&g_cDb->unk4080[2], &D_801B9A6C[g_dbIndex][0], &D_801B9A6C[g_dbIndex][15]);
    // This overlay calls the packet initializer with only the packet address.
    SET_DRAW_MOVE_PS1(&D_801B9CEC[g_dbIndex].primitive);
    D_801B9CEC[g_dbIndex].data.sourceX = x - (s16)D_801B3164;
    D_801B9CEC[g_dbIndex].data.sourceY = y - (s16)D_801B3164 + ((g_dbIndex ^ 1) * 240);
    AddPrim(&g_cDb->unk4080[2], &D_801B9CEC[g_dbIndex]);
}

void func_801B06E0(s32 displacement, s32 phase, s32 strength) {
    s32 offsetX;
    s32 offsetY;
    s32 p;
    s32 flag;
    s32 savedDisplacement;
    s32 savedPhase;
    s32 savedStrength;
    s32 radius;
    s32 ring;
    s32 row;
    s32 col;
    s32 slot;
    s32 angle;
    s32 scale;
    s32 distanceSquared;
    SVECTOR* scratch;
    DVECTOR* screenXY;
    s32* rotScale;
    s32* rowBase;
    s32* cell;
    MATRIX* matrix;

    scratch = (SVECTOR*)0x1F800000;
    screenXY = (DVECTOR*)0x1F800008;
    savedDisplacement = displacement;
    savedPhase = phase;
    savedStrength = strength;
    rotScale = &D_801B3168.t[2];
    *rotScale = ReadGeomScreen() * 4;
    ReadGeomOffset(&offsetX, &offsetY);
    matrix = &D_801B3168;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    row = 0;
    rowBase = D_801B9628[0];
    do {
        radius = row * D_801B3164;
        col = 0;
        if (radius < 0) {
            radius += 0xF;
        }
        ring = radius >> 4;
        slot = row << 6;
        cell = rowBase;
        do {
            angle = col << 8;
            scratch->vx = (s16)((s32)(ring * rsin(angle)) >> 12);
            scratch->vy = (s16)((s32)(ring * rcos(angle)) >> 12);
            scratch->vz = (s16)((s32)(savedDisplacement * *cell) >> 12);
            RotTransPers(scratch, (long*)screenXY, &p, &flag);
            cell += 1;
            if (savedStrength != 0) {
                screenXY->vx -= offsetX;
                screenXY->vy -= offsetY;
                distanceSquared = screenXY->vx * screenXY->vx + screenXY->vy * screenXY->vy;
                scale = ((s32)(rsin(SquareRoot0(distanceSquared) * 0x64 + savedPhase) * savedStrength) >> 12) + 0x1000;
                screenXY->vx = ((screenXY->vx * scale) >> 12) + offsetX;
                screenXY->vy = ((screenXY->vy * scale) >> 12) + offsetY;
            }
            ((DVECTOR*)((u8*)D_801B91E8 + slot))->vx = screenXY->vx - offsetX;
            ((DVECTOR*)((u8*)D_801B91E8 + slot))->vy = screenXY->vy - offsetY;
            col += 1;
            slot += sizeof(DVECTOR);
        } while (col < 0x10);
        row += 1;
        rowBase += 0x10;
    } while (row < 0x10);
}

void func_801B095C(void) {
    s32 row;
    s32 col;
    s32 buffer;
    s32 radius;
    s32 fade;
    TimedmgCell* cell;
    POLY_FT4* poly;
    POLY_F3* triangle;
    TimedmgMove* move;

    for (row = 0; row < 17; row++) {
        radius = row * D_801B3164 / 16;
        fade = ((D_801B3164 - radius) << 12) / D_801B3164;
        fade = (fade * fade) >> 12;
        for (col = 0; col < 16; col++) {
            D_801B91E8[row][col].vx = (radius * rsin(col << 8)) >> 12;
            D_801B91E8[row][col].vy = (radius * rcos(col << 8)) >> 12;
            D_801B9628[row][col] = fade;
        }
    }
    for (row = 0; row < 16; row++) {
        for (col = 0; col < 16; col++) {
            cell = &D_801B31E8[row][col];
            cell->vertices[0] = &D_801B91E8[row][col];
            cell->vertices[1] = &D_801B91E8[row][(col + 1) % 16];
            cell->vertices[2] = &D_801B91E8[row + 1][col];
            cell->vertices[3] = &D_801B91E8[row + 1][(col + 1) % 16];
            for (buffer = 0; buffer < 2; buffer++) {
                poly = &cell->polys[buffer];
                SetPolyFT4(poly);
                cell->polys[buffer].u0 = (u8)cell->vertices[0]->vx + (u8)D_801B3164;
                cell->polys[buffer].v0 = (u8)cell->vertices[0]->vy + (u8)D_801B3164;
                cell->polys[buffer].u1 = (u8)cell->vertices[1]->vx + (u8)D_801B3164;
                cell->polys[buffer].v1 = (u8)cell->vertices[1]->vy + (u8)D_801B3164;
                cell->polys[buffer].u2 = (u8)cell->vertices[2]->vx + (u8)D_801B3164;
                cell->polys[buffer].v2 = (u8)cell->vertices[2]->vy + (u8)D_801B3164;
                cell->polys[buffer].u3 = (u8)cell->vertices[3]->vx + (u8)D_801B3164;
                cell->polys[buffer].v3 = (u8)cell->vertices[3]->vy + (u8)D_801B3164;
                cell->polys[buffer].r0 = cell->polys[buffer].g0 = cell->polys[buffer].b0 = 0x80;
                cell->polys[buffer].tpage = 0x10C;
                if (row != 0 || col != 0) {
                    CatPrim(&cell[-1].polys[buffer], poly);
                }
            }
        }
    }
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 16; col++) {
            triangle = &D_801B9A6C[row][col];
            SetPolyF3(triangle);
            D_801B9A6C[row][col].r0 = D_801B9A6C[row][col].g0 = D_801B9A6C[row][col].b0 = 0;
            if (col != 0) {
                CatPrim(&D_801B9A6C[row][col - 1], triangle);
            }
        }
        move = &D_801B9CEC[row];
        SET_DRAW_MOVE_PS1(&move->primitive);
        D_801B9CEC[row].data.destX = 0x300;
        D_801B9CEC[row].data.destY = 0;
        move->data.height = D_801B3160 + 1;
        D_801B9CEC[row].data.width = D_801B3160 + 1;
    }
}

void func_801B0DD0(void) {
    Hari1000Data* effect;
    s32 arg0;
    s32 arg1;
    s32 arg2;
    s32 frame;
    s32 elapsed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    elapsed = frame;
    if (frame < 0xA) {
        arg0 = frame * 0x96;
        arg1 = 0;
        arg2 = 0;
    } else {
        frame -= 0xA;
        if (frame < 5) {
            arg0 = 0x5DC;
            arg1 = 0;
            arg2 = 0;
        } else {
            frame -= 5;
            if (frame < 5) {
                arg0 = (-(frame * 0x5DC) / 5) + 0x5DC;
                arg1 = -elapsed * 0x200;
                arg2 = (frame << 9) / 5;
            } else {
                frame -= 5;
                if (frame < 0xF) {
                    arg0 = 0;
                    arg1 = -elapsed * 0x200;
                    arg2 = 0x200;
                } else {
                    frame -= 0xF;
                    if (frame < 0xA) {
                        arg0 = 0;
                        arg1 = -elapsed * 0x200;
                        arg2 = (-(frame << 9) / 10) + 0x200;
                    } else {
                        effect->StartFrame = -1;
                        return;
                    }
                }
            }
        }
    }
    func_801B06E0(arg0, arg1, arg2);
    func_801B0124(D_801B9A68.vx, D_801B9A68.vy);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0F74(void) {
    s32 offsetX, offsetY;
    s32 p, flag;
    Hari1000Data* effect;
    SVECTOR* pos;
    MATRIX* matrix;
    DVECTOR* screen;
    MATRIX* drawMatrix;
    s32 frame;
    s32 radius;
    s32 i;
    u8 fade;

    pos = (SVECTOR*)0x1F800008;
    matrix = (MATRIX*)0x1F800010;
    screen = (DVECTOR*)0x1F800030;
    drawMatrix = (MATRIX*)0x1F800034;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        fade = (frame << 7) / 10;
        radius = frame * 100;
        D_801B3188.color.r = D_801B3188.color.g = D_801B3188.color.b = fade;
    } else {
        frame -= 10;
        if (frame < 25) {
            radius = 1000;
            fade = 128;
            D_801B3188.color.r = D_801B3188.color.g = D_801B3188.color.b = fade;
        } else {
            frame -= 25;
            if (frame < 10) {
                fade = (-(frame << 7) / 10) - 128;
                radius = frame * 400 + 1000;
                D_801B3188.color.r = D_801B3188.color.g = D_801B3188.color.b = fade;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    ReadGeomOffset(&offsetX, &offsetY);
    RotMatrixYXZ(&effect->Velocity, matrix);
    matrix->t[0] = 0;
    matrix->t[1] = 0;
    matrix->t[2] = ReadGeomScreen() * 5;
    for (i = 0; i < 16; i++) {
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        pos->vx = (rsin(i << 8) * radius) >> 12;
        pos->vy = (rsin(i << 10) * radius) >> 15;
        pos->vz = (rcos(i << 8) * radius) >> 12;
        RotTransPers(pos, (long*)screen, &p, &flag);
        drawMatrix->t[0] = screen->vx - offsetX + (D_801B9A68.vx - offsetX) * 5;
        drawMatrix->t[1] = screen->vy - offsetY + (D_801B9A68.vy - offsetY) * 5;
        drawMatrix->t[2] = matrix->t[2];
        SetRotMatrix(&D_801B319C);
        SetTransMatrix(drawMatrix);
        D_801D9D1C = func_800D4D90(&D_801B3188, (u_long**)&g_cDb->unk4080[2], 0, D_801D9D1C);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 35) {
            effect->Velocity.vx += 16;
            effect->Velocity.vy += 192;
            effect->Velocity.vz += 64;
        }
        effect->AnimationFrame++;
    }
}

void func_801B128C(void) {
    s32 offsetX;
    s32 offsetY;
    Hari1000Data* effect;
    SVECTOR* spadRot;
    MATRIX* spadMatrix;
    s32 frame;
    s32 rotationFrame;
    s8 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    spadRot = (SVECTOR*)0x1F800020;
    spadMatrix = (MATRIX*)0x1F800000;
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801B31BC.color.cd = 0x2E;
        fade = (frame << 7) / 10;
        D_801B31BC.color.b = fade;
        D_801B31BC.color.g = fade;
        D_801B31BC.color.r = fade;
    } else {
        frame -= 0xA;
        if (frame < 0x19) {
            *(s32*)&D_801B31BC.color = 0x2C808080;
        } else {
            frame -= 0x19;
            if (frame < 0xA) {
                D_801B31BC.color.cd = 0x2E;
                fade = (-(frame << 7) / 10) - 0x80;
                D_801B31BC.color.b = fade;
                D_801B31BC.color.g = fade;
                D_801B31BC.color.r = fade;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    ReadGeomOffset(&offsetX, &offsetY);
    spadRot->vx = 0;
    spadRot->vy = 0;
    rotationFrame = effect->AnimationFrame;
    spadRot->vz = rotationFrame << 8;
    RotMatrixYXZ(spadRot, spadMatrix);
    ScaleMatrix(spadMatrix, &D_801B31C8);
    spadMatrix->t[0] = (D_801B9A68.vx - offsetX) * 4;
    spadMatrix->t[1] = (D_801B9A68.vy - offsetY) * 4;
    spadMatrix->t[2] = ReadGeomScreen() * 4;
    SetRotMatrix(spadMatrix);
    SetTransMatrix(spadMatrix);
    D_801D9D1C = func_800D4D90(&D_801B31BC, (u_long**)&g_cDb->unk4080[1], 0, D_801D9D1C);
    spadRot->vz = spadRot->vz / 12;
    RotMatrixYXZ(spadRot, spadMatrix);
    ScaleMatrix(spadMatrix, &D_801B31D8);
    SetRotMatrix(spadMatrix);
    D_801D9D1C = func_800D4D90(&D_801B31BC, (u_long**)&g_cDb->unk4080[1], 0, D_801D9D1C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B1504(void) {
    Hari1000Data* spawn;
    Hari1000Data* effect;
    s32 slot;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleFixedPointRampUpdateInit(0x400, 4);
            D_800F5B72 = 0;
            D_800F5B71 = 0;
            D_800F5B70 = 0;
        }
        if (effect->AnimationFrame == 4) {
            i = 0;
            slot = BattleEffectRegister(func_801B0DD0);
            spawn = &g_BattleEffectSlots[slot];
            *(PosBlock*)&spawn->Pos = *(PosBlock*)&effect->Pos;
            for (; i < 4; i++) {
                slot = BattleEffectRegister(func_801B0F74);
                spawn = &g_BattleEffectSlots[slot];
                spawn->StartFrame = 0;
                spawn->Velocity.vy = 0;
                spawn->Velocity.vx = 0;
                spawn->Velocity.vz = i << 9;
                *(PosBlock*)&spawn->Pos = *(PosBlock*)&effect->Pos;
            }
            BattleEffectRegister(func_801B128C);
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->Pos), 0x181);
        }
        if (effect->AnimationFrame == 0x27) {
            func_800D5774(effect->StartFrame);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1688(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0020(&effect->Pos, &D_801B9A68.vx);
    D_801D9D1C = D_801B9D1C[effect->AnimationFrame];
    effect->AnimationFrame = effect->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 4);
        effect->StartFrame = -1;
    }
}

void func_801B095C(void);
void func_801B1504(void);

extern u32 D_801B1834;
extern s32 D_801D9D20;

void func_801B171C(s32 targetMask) {
    SVECTOR pos;
    Hari1000Data* effect;
    s32 partIndex;

    BattleSetLoadTimToVram(&D_801B1834, 0, 0, 0);
    partIndex = 0;
    D_801D9D20 = targetMask;
    do {
        if ((targetMask >> partIndex) & 1) {
            BattleGetPartPosition(partIndex, g_BattleModels[partIndex].boneIndices[0], &pos);
            break;
        }
        partIndex++;
    } while (partIndex < 0xA);
    func_801B095C();
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1688)];
    effect->Pos = pos;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1504)];
    effect->StartFrame = partIndex;
    effect->Pos = pos;
}
