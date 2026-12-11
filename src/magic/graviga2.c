//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} ModelTexTri; // size:0x10

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} ModelTexQuad; // size:0x14

typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 color[3];
} ModelColorTri; // size:0x14

typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 color[4];
} ModelColorQuad; // size:0x18
typedef struct {
    /* 0x00 */ u8 bytes[8];
} BarrierBlock;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 TargetIndex;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData;
extern ModelRenderDesc D_801D3BFC;
extern s16 D_801D3C10;
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);

extern u8 D_801B1DF0[];
extern u8 D_801D3C74[];
extern void* D_801E3C74;
extern BarrierData g_BattleEffectSlots[];
extern ModelRenderDesc D_801D3C64;
extern ModelRenderDesc D_801D3C28;
extern SpriteRenderDesc D_801D3C38;
extern VECTOR D_801D3C44;
extern VECTOR D_801D3C54;
extern s32 D_801D2470;
extern s32 D_801E3C84;
extern SVECTOR D_801E3C7C;
extern s32 D_801E3C78;
extern CVECTOR D_800F5B70;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        SVECTOR Rotation;
        SVECTOR Velocity;
    } u;
    /* 0x14 */ char pad14[0xC];
} GravigaParticleData;

extern u8 D_801D3C24[3];
void func_801B0DE8(void);

void func_801B1D44(s32 targetMask);

static void func_801B0000(s32 targetMask) { func_801B1D44(targetMask); }

// Draws the model like the battle renderer, with grey textured faces and the
// Gouraud faces between two draw-mode packets (subtractive, then additive).
void* func_801B0020(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
    s32 flag;
    s32 opz;
    s32 depth;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    u16 tpage;
    DR_MODE* mode;
    DR_MODE* nextMode;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x1F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)prim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(prim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                    *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2;
                    poly->tpage = tpage;
                    *(u32*)&poly->r0 = 0x24808080;
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT3);
                }
            }
            entry += sizeof(ModelTexTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT4* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_FT4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_FT4*)prim)->tag = 0x09000000;
                    PSYZ_TAG_WORD(prim, 0x09000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                    *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                    *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                    *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                    poly->tpage = tpage;
                    *(u32*)&poly->r0 = 0x2C808080;
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_FT4);
                }
            }
            entry += sizeof(ModelTexQuad);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    for (i = 0; i < count; i++) {
        gte_ldv3(first, second, third);
        gte_rtpt();
        first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
        second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
        third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & 0x60000)) {
            gte_stopz(&opz);
            if (opz >= 0) {
                POLY_G3* poly;

                gte_avsz3();
                gte_stotz(&depth);
                poly = (POLY_G3*)((DR_MODE*)prim + 1);
                mode = prim;
                prim = poly;
                mode->tag = 0x02000000;
                PSYZ_TAG_WORD(mode, 0x02000000);
                mode->code[0] = 0xE1000240;
                mode->code[1] = 0;
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), mode);
                ((POLY_G3*)(mode + 1))->tag = 0x06000000;
                PSYZ_TAG_WORD((POLY_G3*)(mode + 1), 0x06000000);
                setaddr(mode + 1, getaddr(mode));
                setaddr(mode, prim);
                gte_stsxy3(&((POLY_G3*)(mode + 1))->x0, &((POLY_G3*)(mode + 1))->x1, &((POLY_G3*)(mode + 1))->x2);
                if (desc->color > 0) {
                    gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                               &((ModelColorTri*)entry)->color[2]);
                    gte_lddp((u16)desc->color);
                    gte_dpct();
                    gte_strgb3(&((POLY_G3*)(mode + 1))->r0, &((POLY_G3*)(mode + 1))->r1, &((POLY_G3*)(mode + 1))->r2);
                    ((POLY_G3*)(mode + 1))->code = 0x32;
                } else {
                    *(u32*)&((POLY_G3*)(mode + 1))->r0 = ((ModelColorTri*)entry)->color[0] | 0x02000000;
                    *(u32*)&((POLY_G3*)(mode + 1))->r1 = ((ModelColorTri*)entry)->color[1];
                    *(u32*)&((POLY_G3*)(mode + 1))->r2 = ((ModelColorTri*)entry)->color[2];
                }
                prim = poly;
                mode = (DR_MODE*)(poly + 1);
                mode->tag = 0x02000000;
                PSYZ_TAG_WORD(mode, 0x02000000);
                mode->code[0] = 0xE1000220;
                mode->code[1] = 0;
                addPrim(prim, mode);
                prim = mode + 1;
            }
        }
        entry += sizeof(ModelColorTri);
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G4* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorQuad*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&opz);
                if (opz >= 0) {
                    mode = prim;
                    mode->tag = 0x02000000;
                    PSYZ_TAG_WORD(mode, 0x02000000);
                    ((DR_MODE*)poly)->code[0] = 0xE1000240;
                    ((DR_MODE*)poly)->code[1] = 0;
                    poly = (POLY_G4*)((u8*)poly + sizeof(DR_MODE));
                    prim = (u8*)prim + sizeof(DR_MODE);
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), mode);
                    addPrim(mode, prim);
                    if (desc->color > 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)prim)->r3);
                        poly->code = 0x3A;
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0] | 0x02000000;
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    mode = (DR_MODE*)((POLY_G4*)prim + 1);
                    nextMode = (DR_MODE*)(poly + 1);
                    nextMode->tag = 0x02000000;
                    PSYZ_TAG_WORD(nextMode, 0x02000000);
                    nextMode->code[0] = 0xE1000220;
                    nextMode->code[1] = 0;
                    setaddr(nextMode, getaddr(prim));
                    setaddr(prim, mode);
                    poly = (POLY_G4*)((u8*)poly + sizeof(*poly) + sizeof(DR_MODE));
                    prim = (u8*)prim + sizeof(*poly) + sizeof(DR_MODE);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

void func_801B09D0(void) {
    BarrierData* effect;
    SVECTOR* offset;
    MATRIX* matrix;
    VECTOR* scale;
    MATRIX* rot;
    s32 frame;
    s32 count;
    s16* angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    offset = (SVECTOR*)0x1F800000;
    matrix = (MATRIX*)0x1F800008;
    rot = (MATRIX*)0x1F800028;
    scale = (VECTOR*)0x1F800048;

    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        D_801D3BFC.color = (-(frame << 0xC) / 15) + 0x1000;
    } else {
        frame -= 0xF;
        if (frame < 0x1E) {
            D_801D3BFC.color = 0;
        } else {
            frame -= 0x1E;
            if (frame >= 0xA) {
                effect->StartFrame = -1;
                return;
            }
            D_801D3BFC.color = (frame << 0xC) / 10;
        }
    }

    ApplyMatrixSV(&g_BattleWorldView.m, (SVECTOR*)&effect->TargetIndex, offset);
    offset->vx += (u16)g_BattleWorldView.m.t[0];
    offset->vy += (u16)g_BattleWorldView.m.t[1];
    offset->vz += (u16)g_BattleWorldView.m.t[2];
    BattleMatrixFromDirection(offset, matrix);
    scale->vx = scale->vy = scale->vz = 0x5800;
    ScaleMatrix(matrix, scale);
    angle = &D_801D3C10;
    *angle = effect->AnimationFrame * 0x18;
    RotMatrixYXZ((SVECTOR*)((u8*)angle - 4), rot);
    MulMatrix0(matrix, rot, matrix);
    matrix->t[0] = offset->vx;
    matrix->t[1] = offset->vy;
    matrix->t[2] = offset->vz;
    SetRotMatrix(matrix);
    offset->vx = 0;
    offset->vy = 0;
    offset->vz = -0x3E8;
    ApplyRotMatrix(offset, scale);
    for (count = 0; count < 1; count++) {
        SetTransMatrix(matrix);
        D_801E3C74 = func_800D29D4(&D_801D3BFC, g_cDb->unk70, 0xC, D_801E3C74);
        matrix->t[0] += scale->vx;
        matrix->t[1] += scale->vy;
        matrix->t[2] += scale->vz;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern u8 D_801D3C1C;
extern u8 D_801D3C1D;
extern u8 D_801D3C1E;

void func_801B0C78(SVECTOR* pos, u8* color, s32 depthBias) {
    u8* colorR;

    BattleSetBillboardMatrix(pos, 0x900, depthBias);
    colorR = &D_801D3C1C;
    *colorR = color[0];
    D_801D3C1D = color[1];
    D_801D3C1E = color[2];
    D_801E3C74 = BattleEffectSpriteAdd((BattleSpriteDesc*)(colorR - 8), g_cDb->unk70, 0xC, D_801E3C74);
}

void func_801B0CF8(void) {
    u8 color[3];
    BarrierData* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        color[0] = color[1] = color[2] = (frame << 7) / 5;
    } else if ((frame -= 5) < 5) {
        color[0] = color[1] = color[2] = 0x80;
    } else {
        effect->StartFrame = -1;
        return;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->TargetIndex = (u16)effect->TargetIndex + (u16)effect->Pos.vz;
        effect->unk6 = (u16)effect->unk6 + (u16)effect->Pos.pad;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Rot.vx;
    }
    func_801B0C78((SVECTOR*)&effect->TargetIndex, color, -0xE);
}

void func_801B0DE8(void) {
    u8 color[3];
    BarrierData* slot;
    s32 frame;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = slot->AnimationFrame;
    if (frame < 10) {
        color[0] = color[1] = color[2] = 0x80;
    } else if ((frame -= 10) < 5) {
        color[0] = color[1] = color[2] = (-(frame << 7) / 5) - 0x80;
    } else {
        slot->StartFrame = -1;
        return;
    }
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
        slot->TargetIndex = (u16)slot->TargetIndex + (u16)slot->Pos.vz;
        slot->unk6 = (u16)slot->unk6 + (u16)slot->Pos.pad;
        slot->Pos.vx = (u16)slot->Pos.vx + (u16)slot->Rot.vx;
    }
    func_801B0C78((SVECTOR*)&slot->TargetIndex, color, -0xE);
}

void func_801B0EDC(void) {
    MATRIX* matrix = (MATRIX*)0x1F800008;
    SVECTOR* point = (SVECTOR*)0x1F800000;
    GravigaParticleData* effect;
    s32 angle;
    s32 particleAngle;
    s32 radius;
    GravigaParticleData* particle;
    s32 frame;
    s32 i;
    s32 speed;

    effect = (GravigaParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        radius = frame * 200;
    } else if ((frame -= 5) < 20) {
        radius = 1000;
    } else {
        RotMatrixYXZ(&effect->u.Rotation, matrix);
        for (i = 0; i < 12; i++) {
            particle = (GravigaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0DE8)];
            particleAngle = (i << 12) / 12;
            point->vx = (rsin(particleAngle) * 1000) >> 12;
            point->vy = 0;
            point->vz = (rcos(particleAngle) * 1000) >> 12;
            ApplyMatrixSV(matrix, point, point);
            particle->Pos.vx = point->vx + effect->Pos.vx;
            particle->Pos.vy = point->vy + effect->Pos.vy;
            particle->Pos.vz = point->vz + effect->Pos.vz;
            speed = rand() % 0x700 + 0x500;
            particle->u.Velocity.vx = (point->vx * speed) >> 12;
            particle->u.Velocity.vy = (point->vy * speed) >> 12;
            particle->u.Velocity.vz = (point->vz * speed) >> 12;
        }
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&effect->u.Rotation, matrix);
    for (i = 0; i < 12; i++) {
        angle = (i << 12) / 12;
        point->vx = (radius * rsin(angle)) >> 12;
        point->vy = 0;
        point->vz = (radius * rcos(angle)) >> 12;
        ApplyMatrixSV(matrix, point, point);
        point->vx += effect->Pos.vx;
        point->vy += effect->Pos.vy;
        point->vz += effect->Pos.vz;
        func_801B0C78(point, D_801D3C24, D_801E3C84 - 14);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        effect->u.Rotation.vx += 8;
        effect->u.Rotation.vy += 0x80;
        effect->u.Rotation.vz += 0x20;
    }
}

void func_801B1220(void) {
    SVECTOR* rotation = (SVECTOR*)0x1F800008;
    MATRIX* matrix = (MATRIX*)0x1F800010;
    SVECTOR* point;
    GravigaParticleData* effect;
    GravigaParticleData* particle;
    s32 frame;
    s32 i;

    effect = (GravigaParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    point = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 15) {
            for (i = 0; i < 2; i++) {
                particle = (GravigaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0CF8)];
                point->vx = rand() % 3000 + 3000;
                point->vy = 0;
                point->vz = 0;
                rotation->vx = 0;
                rotation->vy = rand() & 0xFFF;
                rotation->vz = rand() % 2560 - 256;
                RotMatrixYXZ(rotation, matrix);
                ApplyMatrixSV(matrix, point, point);
                particle->Pos.vx = (u16)D_801E3C7C.vx + (u16)point->vx;
                particle->Pos.vy = (u16)D_801E3C7C.vy + (u16)point->vy;
                particle->Pos.vz = (u16)D_801E3C7C.vz + (u16)point->vz;
                particle->u.Velocity.vx = -point->vx / 10;
                particle->u.Velocity.vy = -point->vy / 10;
                particle->u.Velocity.vz = -point->vz / 10;
            }
        } else if ((frame -= 15) >= 10) {
            for (i = 0; i < 3; i++) {
                particle = (GravigaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0EDC)];
                *(BarrierBlock*)&particle->Pos = *(BarrierBlock*)&D_801E3C7C;
                particle->u.Rotation.vx = (i << 9) / 3;
                particle->u.Rotation.vy = 0;
                particle->u.Rotation.vz = (i << 11) / 3;
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B1520(void) {
    BarrierData* effect;
    MATRIX* baseMatrix;
    MATRIX* matrix;
    u16* frameIndex;
    SpriteRenderDesc* desc;
    s32* frameCount;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    matrix = (MATRIX*)0x1F800000;
    if (frame < 15) {
        scale = (frame * 0x3000) / 15;
    } else if ((frame -= 15) < 35) {
        scale = 0x3000;
    } else if ((frame -= 35) < 15) {
        scale = (-(frame * 0x3000) / 15) + 0x3000;
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801E3C84 = (-(scale * 500)) >> 12;
    baseMatrix = BattleSetBillboardMatrix((SVECTOR*)&effect->TargetIndex, (s16)scale, D_801E3C84);
    *matrix = *baseMatrix;
    ScaleMatrix(matrix, &D_801D3C44);
    SetRotMatrix(matrix);
    frameCount = &D_801D2470;
    frameIndex = &D_801D3C38.frameIndex;
    desc = (SpriteRenderDesc*)((u8*)frameIndex - 8);
    *frameIndex = effect->AnimationFrame % *frameCount;
    D_801E3C74 = func_800D4D90(desc, (u_long**)(g_cDb->unk70 - 1), 12, D_801E3C74);
    *matrix = *baseMatrix;
    ScaleMatrix(matrix, &D_801D3C54);
    SetRotMatrix(matrix);
    *frameIndex = (effect->AnimationFrame + 5) % *frameCount;
    D_801E3C74 = func_800D4D90(desc, (u_long**)(g_cDb->unk70 - 1), 12, D_801E3C74);
    SetRotMatrix(baseMatrix);
    D_801E3C74 = func_801B0020(&D_801D3C28, g_cDb->unk70, 12, D_801E3C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B183C(void) {
    MATRIX* matrix = (MATRIX*)0x1F800000;
    VECTOR* scale = (VECTOR*)0x1F800020;
    BarrierData* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame <= 0) {
        D_801D3C64.color = 0;
    } else {
        frame = frame - 1;
        if (frame < 0xF) {
            D_801D3C64.color = (frame << 0xC) / 15;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = effect->AnimationFrame * 0x600;
    RotMatrixYXZ((SVECTOR*)&effect->Pos.vz, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->TargetIndex;
    matrix->t[1] = effect->unk6;
    matrix->t[2] = effect->Pos.vx;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    D_801E3C74 = func_801B0020(&D_801D3C64, g_cDb->unk70, 0xC, D_801E3C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B183C(void);
s32 rand(void);

void func_801B19C0(void) {
    BarrierData* effect;
    BarrierData* spawned;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (!((u16)effect->AnimationFrame & 3)) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B183C)];
            *(BarrierBlock*)&spawned->TargetIndex = *(BarrierBlock*)&D_801E3C7C;
            spawned->Pos.vz = (rand() & 0x3FF) - 0x200;
            spawned->Pos.pad = 0;
            spawned->Rot.vx = (rand() & 0x3FF) - 0x200;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1AB8(void) {
    BarrierData* effect;
    GravigaParticleData* spawned;
    s16 frame;
    s32 bit;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleFixedPointRampUpdateInit(0x800, 4);
            D_800F5B70.r = 0x80;
            D_800F5B70.g = 0x80;
            D_800F5B70.b = 0x80;
        }
        frame = effect->AnimationFrame;
        if (frame == 4) {
            BattleEffectRegister(func_801B1220);
            if (effect->AnimationFrame == frame) {
                spawned = (GravigaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B1520)];
                spawned->Pos = D_801E3C7C;
            }
        }
        if (effect->AnimationFrame == 0xA) {
            spawned = (GravigaParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B09D0)];
            spawned->Pos = D_801E3C7C;
        }
        if (effect->AnimationFrame == 0x36) {
            BattleEffectRegister(func_801B19C0);
        }
        if (effect->AnimationFrame == 0x45) {
            for (bit = 0; bit < 10; bit++) {
                if ((D_801E3C78 >> bit) & 1) {
                    func_800D5774(bit);
                }
            }
            if (effect->AnimationFrame == 0x45) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1CB8(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E3C74 = effect->AnimationFrame == 0 ? D_801D3C74 : D_801B1DF0;
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleFixedPointRampUpdateInit(0, 4);
        effect->StartFrame = -1;
    }
}

void func_801B1AB8(void);
extern u8 D_801517BC;

void func_801B1D44(s32 targetMask) {
    if (D_801517BC == 0) {
        BattleSetLoadTimToVram(D_801B1DF0, 0, 0, 0);
    }
    BattleEffectRegister(func_801B1CB8);
    D_801E3C78 = targetMask;
    BattleEntityGetCenter(targetMask, &D_801E3C7C);
    D_801E3C7C.vy -= 0x3E8;
    BattleEffectRegister(func_801B1AB8);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x93);
}
