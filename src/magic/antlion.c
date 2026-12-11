//! PSYQ=3.5 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

#include "magic.h"
#include "magic_private.h"
#include <psxsdk/inline_o.h>

typedef struct {
    /* 0x00 */ s16 x1, y1;
    /* 0x04 */ u8 u1, v1;
    /* 0x06 */ u16 tpage;
    /* 0x08 */ s16 x2, y2;
    /* 0x0C */ u8 u2, v2;
    /* 0x0E */ u16 pad2;
    /* 0x10 */ s16 x3, y3;
    /* 0x14 */ u8 u3, v3;
    /* 0x16 */ u16 pad3;
} AntlionQuadTail; // POLY_FT4 from x1 onward
extern DB g_db[2];
extern DR_ENV D_801E4084;
extern AntlionQuadTail D_801E3F5C;
extern DVECTOR D_801E3F48;
extern DR_AREA D_801E40C4;
extern DR_OFFSET D_801E40D0;
extern DVECTOR D_801E40DC;
extern ModelRenderDesc D_801E3F2C;
extern s32* D_8016209C;
extern void* D_80163C74;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32* unk4[1];
    /* 0x08 */ BattleModelSub unk8[1];
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u8 unk3E[2];
} AntlionModelParts; // size:0x40

typedef struct {
    SVECTOR input;
    SVECTOR output;
    MATRIX matrix;
} AntlionSwirlWork;

extern AntlionModelParts D_800FA6D8[];
extern SVECTOR D_801E404C;
extern AntlionSwirlWork* D_801E4054;

typedef struct {
    SVECTOR* vertices[4];
    POLY_GT4 innerQuads[2];
    POLY_GT4 quads[4];
} AntlionCell;

typedef struct {
    SVECTOR positions[17][16];
    AntlionCell cells[16][16];
    CVECTOR colors[17];
} AntlionGrid;

typedef struct {
    char pad0[0x18];
    s32 depth;
    s32 p;
    s32 flag;
    MATRIX matrix;
    VECTOR scale;
    CVECTOR color;
} AntlionGridWork;

extern AntlionGrid* D_801E3FC8;
extern s32 D_801E4020;
extern AntlionGridWork* D_801E4024;
extern AntlionGridWork* D_801E4018;
extern s32 D_801E4014;
extern s32 D_801E4164;
extern s32 D_801E4060;
void func_801B3708(void);
s32 func_801B2FB0(SVECTOR* pos);
void BattleAddDrawModePrim(u_long* ot, u16 tpage);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        SVECTOR velocity; // dust, smoke
        struct {
            /* 0x0C */ s16 unk0C;
            /* 0x0E */ s16 Angle;
        } stars;
        struct {
            /* 0x0C */ s16* Script;
            /* 0x10 */ MATRIX* SceneMatrix;
        } camera;
    } u;
    /* 0x14 */ s16 Scale; // the camera effect keeps the caster index here
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} Choco0Data; // size:0x20

typedef struct {
    /* 0x00 */ u8 bytes[8];
} Block;

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ VECTOR scale;
    /* 0x18 */ MATRIX matrix;
} AntlionTransform; // size:0x38

extern Choco0Data g_BattleEffectSlots[];
extern s16 D_801E4168[2];
extern s16 D_801E3F06;
extern MATRIX D_801E3F0C;
extern MATRIX D_801E3FCC;
extern MATRIX D_801E3FEC;
extern RECT D_801E400C;
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ u8 brightness;
    /* 0x07 */ u8 attr;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} ModelTexTri;
typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
    /* 0x10 */ u16 uv3;
    /* 0x12 */ u8 brightness;
    /* 0x13 */ u8 attr;
} ModelTexQuad;
typedef struct {
    /* 0x00 */ s16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 color[3];
} ModelColorTri;
typedef struct {
    /* 0x00 */ s16 vertex[4];
    /* 0x08 */ u32 color[4];
} ModelColorQuad;

void func_801B3D30(s32 targetMask, s32 callbackArg);
void func_801B0F48(void);
void func_801B0B20(MATRIX* matrix, RECT* rect);

static void func_801B0040(s32 targetMask, s32 callbackArg) { func_801B3D30(targetMask, callbackArg); }

void* func_801B0060(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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
    u32 color;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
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
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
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
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexTri*)entry)->brightness;

                        color = brightness | (0x24000000 | brightness << 16 | brightness << 8);
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT3*)prim)->r0);
                            poly->code = 0x24;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        // color is not set on this path: retail reads its last value.
                        *(u32*)&poly->r0 = 0x24000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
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
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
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
                    if (desc->flags & MODEL_DEPTH_CUE) {
                        s32 brightness = ((ModelTexQuad*)entry)->brightness;

                        color = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
                        if (desc->color != 0) {
                            gte_ldrgb(&color);
                            gte_lddp((u16)desc->color);
                            gte_dpcs();
                            gte_strgb(&((POLY_FT4*)prim)->r0);
                            poly->code = 0x2C;
                        } else {
                            *(u32*)&poly->r0 = color;
                        }
                    } else {
                        color = (u8)desc->color;
                        *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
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
    {
        POLY_G3* poly = prim;
        for (i = 0; i < count; i++) {
            gte_ldv3(first, second, third);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelColorTri*)entry)[1].vertex[2]);
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_avsz3();
                    ((POLY_G3*)prim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(prim, 0x06000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G3);
                }
            }
            entry += sizeof(ModelColorTri);
        }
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
            if (!(flag & 0x60000)) {
                if (desc->flags & MODEL_NO_CULL) {
                    opz = 1;
                } else {
                    gte_nclip();
                    gte_stopz(&opz);
                }
                if (opz >= 0) {
                    gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)prim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)prim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(prim, 0x08000000);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), prim);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)prim)->r3);
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    poly++;
                    prim = (u8*)prim + sizeof(POLY_G4);
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return prim;
}

void func_801B0B20(MATRIX* matrix, RECT* rect) {
    s32 savedOffsetX;
    s32 savedOffsetY;
    ModelRenderDesc* desc;

    SetDrawEnv(&D_801E4084, &g_db[g_dbIndex ^ 1].draw);
    AddPrim((u_long*)&g_cDb->unk4080[1], &D_801E4084);
    D_801E3F5C.x1 = D_801E3F5C.x3 = rect->w;
    D_801E3F5C.y2 = D_801E3F5C.y3 = rect->h;
    // a POLY_FT4 in PS1 layout in the file's bytes (PS1_PRIM: a PSY-Z copy natively)
    AddPrim((u_long*)&g_cDb->unk4080[1], PS1_PRIM((u8*)&D_801E3F5C - 0x10));
    ReadGeomOffset(&savedOffsetX, &savedOffsetY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    desc = &D_801E3F2C;
    desc->model = D_8016209C;
    D_80163C74 = func_801B0060(desc, (u_long*)&g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(savedOffsetX, savedOffsetY);
    D_801E3F48.vx = rect->w;
    D_801E3F48.vy = rect->h;
    AddPrim((u_long*)&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)&D_801E3F48 - 0xC)));
    SetDrawArea(&D_801E40C4, rect);
    AddPrim((u_long*)&g_cDb->unk4080[1], &D_801E40C4);
    D_801E40DC.vx = rect->x;
    D_801E40DC.vy = rect->y;
    SetDrawOffset(&D_801E40D0, (u_short*)&D_801E40DC);
    AddPrim((u_long*)&g_cDb->unk4080[1], &D_801E40D0);
}

static s32 func_801B0D24(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801E4168[-word - 1];
    }
    return word;
}

static s32 func_801B0D60(s32 value, s32 ease) {
    s32 start;
    s32 steps;
    s32 i;

    start = value;
    if (ease > 0) {
        steps = ease >> 8;
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
    } else if (ease < 0) {
        ease = -ease;
        steps = ease >> 8;
        value = 0x1000 - value;
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    } else {
        return value;
    }
    steps = (ease & 0xFF) + 1;
    value = (value * steps + start * (0x100 - steps)) >> 8;
    return value;
}

void func_801B0E58(s32 actor, s32 part, MATRIX* matrix, SVECTOR* position) {
    MATRIX inverse;
    s32 offset;

    if (part != -1) {
        BattleGetPartPosition(actor, part, position);
    } else {
        offset = actor * sizeof(BattleModel);
        position->vx = (u16)*(u16*)((u8*)&g_BattleModels[0].rootTrans.vx + offset);
        position->vy = (u16)*(u16*)((u8*)&g_BattleModels[0].rootTrans.vy + offset);
        position->vz = (u16)*(u16*)((u8*)&g_BattleModels[0].rootTrans.vz + offset);
    }
    position->vx = (u16)position->vx - (u16)matrix->t[0];
    position->vy = (u16)position->vy - (u16)matrix->t[1];
    position->vz = (u16)position->vz - (u16)matrix->t[2];
    TransposeMatrix(matrix, &inverse);
    ApplyMatrixSV(&inverse, position, position);
}

typedef struct {
    /* 0x00 */ s16 Opcode;
    /* 0x02 */ s16 FramesLeft;
    /* 0x04 */ union {
        struct {
            /* 0x04 */ s32 Distance; // to the other path
            /* 0x08 */ s32 DistanceStep;
        } dolly;
        struct {
            /* 0x04 */ s32 Progress; // 0 to 0x1000
            /* 0x08 */ s32 ProgressStep;
        } ease;
    } u;
    /* 0x0C */ s16 ActorIndex;
    /* 0x0E */ s16 PartIndex;
    /* 0x10 */ SVECTOR Pos;
    /* 0x18 */ SVECTOR StartPos; // the acceleration for CAM_OP_ACCEL_TO
    /* 0x20 */ SVECTOR Step;     // the whole displacement for CAM_OP_EASE_TO
    /* 0x28 */ s16 Ease;
} AntlionCameraPath; // size:0x2C

extern AntlionCameraPath D_801E40E0;
extern AntlionCameraPath D_801E410C;
extern AntlionCameraPath* D_801E4138;
extern AntlionCameraPath* D_801E413C;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
void func_801B0E58(s32 actor, s32 part, MATRIX* matrix, SVECTOR* position);

void func_801B0F48(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100];
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801E40E0.ActorIndex = -1;
            D_801E410C.ActorIndex = -1;
            D_801E40E0.FramesLeft = 0;
            D_801E410C.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801E40E0.FramesLeft == 0 || D_801E410C.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801E4138 = &D_801E40E0;
                D_801E413C = &D_801E410C;
            } else {
                D_801E4138 = &D_801E410C;
                D_801E413C = &D_801E40E0;
            }
            D_801E4138->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801E4138->Opcode) {
            case CAM_OP_SET_POS:
                D_801E4138->Pos.vx = *effect->u.camera.Script++;
                D_801E4138->Pos.vy = *effect->u.camera.Script++;
                D_801E4138->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801E4138->FramesLeft = func_801B0D24(&effect->u.camera.Script);
                D_801E4138->Step.vx = (*effect->u.camera.Script++ - D_801E4138->Pos.vx) / D_801E4138->FramesLeft;
                D_801E4138->Step.vy = (*effect->u.camera.Script++ - D_801E4138->Pos.vy) / D_801E4138->FramesLeft;
                D_801E4138->Step.vz = (*effect->u.camera.Script++ - D_801E4138->Pos.vz) / D_801E4138->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801E413C->Pos.vx - D_801E4138->Pos.vx;
                delta->vy = D_801E413C->Pos.vy - D_801E4138->Pos.vy;
                delta->vz = D_801E413C->Pos.vz - D_801E4138->Pos.vz;
                D_801E4138->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801E4138->StartPos = D_801E4138->Pos;
                D_801E4138->FramesLeft = func_801B0D24(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801E4138->Step.vx = (delta->vx - D_801E4138->Pos.vx) / D_801E4138->FramesLeft;
                D_801E4138->Step.vy = (delta->vy - D_801E4138->Pos.vy) / D_801E4138->FramesLeft;
                D_801E4138->Step.vz = (delta->vz - D_801E4138->Pos.vz) / D_801E4138->FramesLeft;
                if (D_801E413C->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801E413C->Pos.vx + D_801E413C->Step.vx * D_801E4138->FramesLeft;
                    otherEnd->vy = D_801E413C->Pos.vy + D_801E413C->Step.vy * D_801E4138->FramesLeft;
                    otherEnd->vz = D_801E413C->Pos.vz + D_801E413C->Step.vz * D_801E4138->FramesLeft;
                } else {
                    otherEnd->vx = D_801E413C->Pos.vx;
                    otherEnd->vy = D_801E413C->Pos.vy;
                    otherEnd->vz = D_801E413C->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801E4138->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801E4138->u.dolly.Distance) /
                    D_801E4138->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801E4138->FramesLeft = func_801B0D24(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801E4138->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801E4138->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801E4138->Pos.vz;
                D_801E4138->StartPos.vx = ((delta->vx - D_801E4138->Step.vx * D_801E4138->FramesLeft) * 2) /
                                          (D_801E4138->FramesLeft * D_801E4138->FramesLeft);
                D_801E4138->StartPos.vy = ((delta->vy - D_801E4138->Step.vy * D_801E4138->FramesLeft) * 2) /
                                          (D_801E4138->FramesLeft * D_801E4138->FramesLeft);
                D_801E4138->StartPos.vz = ((delta->vz - D_801E4138->Step.vz * D_801E4138->FramesLeft) * 2) /
                                          (D_801E4138->FramesLeft * D_801E4138->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801E4138->FramesLeft = func_801B0D24(&effect->u.camera.Script);
                D_801E4138->Ease = *effect->u.camera.Script++;
                D_801E4138->u.ease.Progress = 0;
                D_801E4138->StartPos.vx = D_801E4138->Pos.vx;
                D_801E4138->StartPos.vy = D_801E4138->Pos.vy;
                D_801E4138->StartPos.vz = D_801E4138->Pos.vz;
                D_801E4138->u.ease.ProgressStep = 0x1000 / D_801E4138->FramesLeft;
                D_801E4138->Step.vx = *effect->u.camera.Script++ - D_801E4138->Pos.vx;
                D_801E4138->Step.vy = *effect->u.camera.Script++ - D_801E4138->Pos.vy;
                D_801E4138->Step.vz = *effect->u.camera.Script++ - D_801E4138->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801E4138->ActorIndex = *effect->u.camera.Script++;
                if (D_801E4138->ActorIndex == 0) {
                    D_801E4138->ActorIndex = effect->Scale;
                }
                D_801E4138->PartIndex = *effect->u.camera.Script++;
                func_801B0E58(D_801E4138->ActorIndex, D_801E4138->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801E4138->Pos.vx -= delta->vx;
                D_801E4138->Pos.vy -= delta->vy;
                D_801E4138->Pos.vz -= delta->vz;
                break;
            case CAM_OP_DETACH:
                func_801B0E58(D_801E4138->ActorIndex, D_801E4138->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801E4138->Pos.vx += delta->vx;
                D_801E4138->Pos.vy += delta->vy;
                D_801E4138->Pos.vz += delta->vz;
                D_801E4138->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801E4138->FramesLeft = func_801B0D24(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801E4138 = &D_801E40E0;
        D_801E413C = &D_801E410C;
        for (i = 0; i < 2; i++) {
            switch (D_801E4138->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801E4138->Step.vx += D_801E4138->StartPos.vx;
                D_801E4138->Step.vy += D_801E4138->StartPos.vy;
                D_801E4138->Step.vz += D_801E4138->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801E4138->Pos.vx += D_801E4138->Step.vx;
                D_801E4138->Pos.vy += D_801E4138->Step.vy;
                D_801E4138->Pos.vz += D_801E4138->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801E4138->StartPos.vx += D_801E4138->Step.vx;
                D_801E4138->StartPos.vy += D_801E4138->Step.vy;
                D_801E4138->StartPos.vz += D_801E4138->Step.vz;
                D_801E4138->u.dolly.Distance += D_801E4138->u.dolly.DistanceStep;
                worldPos->vx = D_801E413C->Pos.vx - D_801E4138->StartPos.vx;
                worldPos->vy = D_801E413C->Pos.vy - D_801E4138->StartPos.vy;
                worldPos->vz = D_801E413C->Pos.vz - D_801E4138->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801E4138->Pos.vx = D_801E413C->Pos.vx - ((delta->vx * D_801E4138->u.dolly.Distance) >> 12);
                D_801E4138->Pos.vy = D_801E413C->Pos.vy - ((delta->vy * D_801E4138->u.dolly.Distance) >> 12);
                D_801E4138->Pos.vz = D_801E413C->Pos.vz - ((delta->vz * D_801E4138->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801E4138->u.ease.Progress += D_801E4138->u.ease.ProgressStep;
                t = func_801B0D60(t, D_801E4138->Ease);
                D_801E4138->Pos.vx = D_801E4138->StartPos.vx + ((D_801E4138->Step.vx * t) >> 12);
                D_801E4138->Pos.vy = D_801E4138->StartPos.vy + ((D_801E4138->Step.vy * t) >> 12);
                D_801E4138->Pos.vz = D_801E4138->StartPos.vz + ((D_801E4138->Step.vz * t) >> 12);
                break;
            }
            D_801E4138->FramesLeft--;
            D_801E4138 = &D_801E410C;
            D_801E413C = &D_801E40E0;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801E40E0.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801E40E0.ActorIndex == -1) {
                RotTrans(&D_801E40E0.Pos, worldPos, &flag);
            } else {
                func_801B0E58(D_801E40E0.ActorIndex, D_801E40E0.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801E40E0.Pos.vx;
                delta->vy += D_801E40E0.Pos.vy;
                delta->vz += D_801E40E0.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
            }
            g_BattleCameraPos.vx = worldPos->vx;
            g_BattleCameraPos.vy = worldPos->vy;
            g_BattleCameraPos.vz = worldPos->vz;
        }
        if (D_801E410C.Opcode != 9) {
            if (D_801E410C.ActorIndex == -1) {
                RotTrans(&D_801E410C.Pos, worldPos, &flag);
            } else {
                func_801B0E58(D_801E410C.ActorIndex, D_801E410C.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801E410C.Pos.vx;
                delta->vy += D_801E410C.Pos.vy;
                delta->vz += D_801E410C.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
            }
            g_BattleCameraTarget.vx = worldPos->vx;
            g_BattleCameraTarget.vy = worldPos->vy;
            g_BattleCameraTarget.vz = worldPos->vz;
        }
    } else {
        if (D_801E40E0.Opcode != 9) {
            g_BattleCameraPos = D_801E40E0.Pos;
        }
        if (D_801E410C.Opcode != 9) {
            g_BattleCameraTarget = D_801E410C.Pos;
        }
    }
}

static void func_801B1EAC(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F48)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

static void func_801B1F10(void) {
    MATRIX matrix;

    D_801E3FEC.m[0][0] = D_801E3FEC.m[2][2] = D_801E3F0C.m[0][0];
    if (D_801E3F06 != 0) {
        D_801E3FEC.t[2] = D_801E3F0C.t[2];
    } else {
        D_801E3FEC.t[2] = -D_801E3F0C.t[2];
    }
    CompMatrix(&D_801E3FCC, &D_801E3FEC, &matrix);
    func_801B0B20(&matrix, &D_801E400C);
}

void func_801B1FA0(void) {
    s32 row;
    s32 column;
    s32 buffer;
    s32 radius;
    s32 vertexRadius;
    s32 outerRadius;
    s32 angle;
    s32 nextAngle;
    AntlionCell* cell;

    for (row = 0; row < 16; row++) {
        radius = row * 4;
        outerRadius = radius + 4;
        if (outerRadius >= 0x40) {
            outerRadius = 0x3F;
        }
        for (column = 0; column < 16; column++) {
            cell = &D_801E3FC8->cells[row][column];
            cell->vertices[0] = &D_801E3FC8->positions[row][column];
            cell->vertices[1] = &D_801E3FC8->positions[row][(column + 1) % 16];
            cell->vertices[2] = &D_801E3FC8->positions[row + 1][column];
            cell->vertices[3] = &D_801E3FC8->positions[row + 1][(column + 1) % 16];
            angle = column << 8;
            nextAngle = (column + 1) << 8;
            for (buffer = 0; buffer < 2; buffer++) {
                cell->innerQuads[buffer].tag = 0x0C000000;
                PSYZ_TAG_WORD(&cell->innerQuads[buffer], 0x0C000000);
                cell->innerQuads[buffer].tpage = 0x12E;
            }
            for (buffer = 0; buffer < 4; buffer++) {
                cell->quads[buffer].tag = 0x0C000000;
                PSYZ_TAG_WORD(&cell->quads[buffer], 0x0C000000);
                cell->quads[buffer].u0 = ((radius * rsin(angle)) >> 11) - 0x80;
                cell->quads[buffer].v0 = ((radius * rcos(angle)) >> 11) - 0x80;
                cell->quads[buffer].u1 = ((radius * rsin(nextAngle)) >> 11) - 0x80;
                cell->quads[buffer].v1 = ((radius * rcos(nextAngle)) >> 11) - 0x80;
                cell->quads[buffer].u2 = ((outerRadius * rsin(angle)) >> 11) - 0x80;
                cell->quads[buffer].v2 = ((outerRadius * rcos(angle)) >> 11) - 0x80;
                cell->quads[buffer].u3 = ((outerRadius * rsin(nextAngle)) >> 11) - 0x80;
                cell->quads[buffer].v3 = ((outerRadius * rcos(nextAngle)) >> 11) - 0x80;
                cell->quads[buffer].tpage = 0xAC;
                cell->quads[buffer].clut = 0x3FF0;
            }
        }
    }
    for (row = 0; row < 17; row++) {
        if (row < 16) {
            vertexRadius = row << 8;
        } else {
            vertexRadius = 0xFC0;
        }
        for (column = 0; column < 16; column++) {
            angle = column << 8;
            D_801E3FC8->positions[row][column].vx = (vertexRadius * rsin(angle)) >> 12;
            D_801E3FC8->positions[row][column].vy = 0;
            D_801E3FC8->positions[row][column].vz = (-vertexRadius * rcos(angle)) >> 12;
        }
        *(u32*)&D_801E3FC8->colors[row] = 0x3C808080;
    }
    D_801E4164 = 0;
}

void func_801B22D4(s32 distance, s32 startShade, s32 endShade) {
    s32 row;
    s32 column;
    s32 step;
    s32 shade;
    s32 blend;
    s32 code;

    step = (distance << 12) / 1000;
    row = 0;
    do {
        blend = (row << 12) / 15;
        blend = func_801B0D60(blend, -0x3FF);
        for (column = 0; column < 16; column++) {
            D_801E3FC8->positions[row][column].vy = (distance * (0x1000 - blend)) >> 12;
        }
        shade = startShade + (((endShade - startShade) * ((step * blend) >> 12)) >> 12);
        code = 0x3C;
        *(u32*)&D_801E3FC8->colors[row] = shade | ((shade << 8) | (code << 24)) | (shade << 16);
        row++;
    } while (row < 16);
}

void func_801B241C(MATRIX* matrix) {
    s32 row;
    s32 column;
    s32 radius;
    s32 outerRadius;
    s32 angle;
    s32 nextAngle;
    AntlionCell* cell;
    POLY_GT4* quad;

    D_801E4018->scale.vx = D_801E4018->scale.vy = D_801E4018->scale.vz = D_801E4164;
    D_801E4018->matrix = *matrix;
    ScaleMatrix(&D_801E4018->matrix, &D_801E4018->scale);
    SetRotMatrix(&D_801E4018->matrix);
    SetTransMatrix(&D_801E4018->matrix);
    for (row = 0; row < 16; row++) {
        radius = row * 4;
        outerRadius = radius + 4;
        if (outerRadius >= 0x40) {
            outerRadius = 0x3F;
        }
        for (column = 0; column < 16; column++) {
            cell = &D_801E3FC8->cells[row][column];
            quad = &cell->innerQuads[D_801E4014];
            D_801E4018->depth = RotAverage4(
                cell->vertices[0], cell->vertices[1], cell->vertices[2], cell->vertices[3], (long*)&quad->x0,
                (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, &D_801E4018->p, &D_801E4018->flag);
            if (!(D_801E4018->flag & 0x60000)) {
                angle = column << 8;
                nextAngle = (column + 1) << 8;
                cell->innerQuads[D_801E4014].u0 = ((((radius * rsin(angle)) >> 12) * D_801E4164) >> 12) + 0x40;
                cell->innerQuads[D_801E4014].v0 = ((((radius * rcos(angle)) >> 11) * D_801E4164) >> 12) - 0x80;
                cell->innerQuads[D_801E4014].u1 = ((((radius * rsin(nextAngle)) >> 12) * D_801E4164) >> 12) + 0x40;
                cell->innerQuads[D_801E4014].v1 = ((((radius * rcos(nextAngle)) >> 11) * D_801E4164) >> 12) - 0x80;
                cell->innerQuads[D_801E4014].u2 = ((((outerRadius * rsin(angle)) >> 12) * D_801E4164) >> 12) + 0x40;
                cell->innerQuads[D_801E4014].v2 = ((((outerRadius * rcos(angle)) >> 11) * D_801E4164) >> 12) - 0x80;
                cell->innerQuads[D_801E4014].u3 = ((((outerRadius * rsin(nextAngle)) >> 12) * D_801E4164) >> 12) + 0x40;
                cell->innerQuads[D_801E4014].v3 = ((((outerRadius * rcos(nextAngle)) >> 11) * D_801E4164) >> 12) - 0x80;
                *(u32*)&cell->innerQuads[D_801E4014].r0 = *(u32*)&cell->innerQuads[D_801E4014].r1 =
                    *(u32*)&D_801E3FC8->colors[row];
                *(u32*)&cell->innerQuads[D_801E4014].r2 = *(u32*)&cell->innerQuads[D_801E4014].r3 =
                    *(u32*)&D_801E3FC8->colors[row + 1];
                AddPrim(&g_cDb->unk4078[0], &cell->innerQuads[D_801E4014]);
            }
        }
    }
    D_801E4014 ^= 1;
}

void func_801B290C(void) {
    Choco0Data* effect;
    s32 frame;
    s32 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        func_801B1F10();
        func_801B1FA0();
        effect->AnimationFrame++;
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 30) {
        value = (frame << 12) / 30;
        D_801E4164 = value;
        value = func_801B0D60(value, 0x3FF);
        func_801B22D4((value * 1000) >> 12, (-(value * 80) >> 12) + 128, 128);
    } else {
        frame -= 30;
        if (frame < 60) {
            D_801E4164 = 0x1000;
        } else {
            frame -= 60;
            if (frame < 30) {
                value = ((30 - frame) << 12) / 30;
                D_801E4164 = value;
                value = func_801B0D60(value, 0);
                func_801B22D4((value * 1000) >> 12, (-(value * 80) >> 12) + 128, 128);
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B241C(MATRIX* matrix);
extern s16 D_801E4140;

void func_801B2A7C(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0x78) {
        func_801B241C((MATRIX*)&D_801E4140);
    } else {
        effect->StartFrame = -1;
        return;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B2B0C(MATRIX* matrix, s32 fade) {
    s32 row;
    s32 column;
    AntlionCell* cell;
    POLY_GT4* quad;

    D_801E4024->scale.vx = D_801E4024->scale.vy = D_801E4024->scale.vz = D_801E4164;
    D_801E4024->matrix = *matrix;
    ScaleMatrix(&D_801E4024->matrix, &D_801E4024->scale);
    SetRotMatrix(&D_801E4024->matrix);
    SetTransMatrix(&D_801E4024->matrix);
    BattleAddDrawModePrim(&g_cDb->unk4078[0], 0x40);
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            cell = &D_801E3FC8->cells[row][column];
            quad = &cell->quads[D_801E4020];
            D_801E4024->depth = RotAverage4(
                cell->vertices[0], cell->vertices[1], cell->vertices[2], cell->vertices[3], (long*)&quad->x0,
                (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, &D_801E4024->p, &D_801E4024->flag);
            if (!(D_801E4024->flag & 0x60000)) {
                SetFarColor(0, 0, 0);
                DpqColor(&D_801E3FC8->colors[row], fade, &D_801E4024->color);
                D_801E4024->color.cd = 0x3E;
                *(u32*)&cell->quads[D_801E4020].r0 = *(u32*)&cell->quads[D_801E4020].r1 = *(u32*)&D_801E4024->color;
                DpqColor(&D_801E3FC8->colors[row + 1], fade, &D_801E4024->color);
                *(u32*)&cell->quads[D_801E4020].r2 = *(u32*)&cell->quads[D_801E4020].r3 = *(u32*)&D_801E4024->color;
                AddPrim(&g_cDb->unk4078[0], &cell->quads[D_801E4020]);
            }
        }
    }
    D_801E4020 = (D_801E4020 + 1) & 3;
}

void func_801B2B0C(MATRIX* matrix, s32 fade);
extern SVECTOR D_801E4028;
extern SVECTOR D_801E4030;

void func_801B2DF8(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    MATRIX* matrix2;
    Choco0Data* effect;
    s32 frame;
    s32 angle;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x1E) {
        angle = 0x1000 - ((frame << 0xC) / 30);
    } else {
        frame -= 0x1E;
        angle = 0;
        if (frame >= 0x3C) {
            frame -= 0x3C;
            if (frame < 0x1E) {
                angle = (frame << 0xC) / 30;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    matrix2 = &matrix;
    RotMatrix(&D_801E4028, matrix2);
    matrix2->t[2] = 0;
    matrix2->t[1] = 0;
    matrix2->t[0] = 0;
    CompMatrix((MATRIX*)&D_801E4140, matrix2, matrix2);
    scale = ((s32)((angle - 0x1000) << 0xB) >> 0xC) + 0x1000;
    func_801B2B0C(matrix2, scale);
    D_801E4028.vy = (u16)D_801E4028.vy + 0x100;
    RotMatrix(&D_801E4030, matrix2);
    matrix2->t[2] = 0;
    matrix2->t[1] = 0;
    matrix2->t[0] = 0;
    CompMatrix((MATRIX*)&D_801E4140, matrix2, matrix2);
    func_801B2B0C(matrix2, scale);
    D_801E4030.vy = (u16)D_801E4030.vy + 0x80;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

s32 func_801B2FB0(SVECTOR* pos) {
    s32 dz;
    s32 dist;
    s32 ratio;
    s32 slot;
    s32 frac;
    s32 base;
    s32 next;

    if (D_801E4164 == 0) {
        return 0;
    }
    dz = pos->vz - D_801E3F0C.t[2];
    dist = SquareRoot0(pos->vx * pos->vx + dz * dz);
    ratio = ((dist / 64) << 12) / D_801E4164;
    slot = ratio / 4;
    if (slot < 0x10) {
        base = D_801E3FC8->positions[slot][0].vy;
        next = D_801E3FC8->positions[slot + 1][0].vy;
        frac = ((ratio - slot * 4) << 12) / 4;
        return base + (((next - base) * frac) >> 12);
    }
    return 0;
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
s32 func_801B2FB0(SVECTOR* pos);
extern ModelRenderDesc D_801E4038;
extern AntlionTransform* D_801E4048;

void func_801B30C4(BattleModel* model, Choco0Data* effect) {
    MATRIX* matrix;
    s32 negPosY;

    model->rootTrans.vy = (u16)effect->Pos.vy + func_801B2FB0(&model->rootTrans);
    if (!((u16)effect->Scale & 0x10)) {
        D_801E4048->rot.vz = 0;
        D_801E4048->rot.vy = 0;
        D_801E4048->rot.vx = 0;
        RotMatrixYXZ(&D_801E4048->rot, &D_801E4048->matrix);
        if (model->modelSetting3 == -1) {
            negPosY = -effect->Pos.vy;
            D_801E4048->matrix.t[1] = negPosY;
            D_801E4048->matrix.t[0] = negPosY;
            D_801E4048->matrix.t[2] = 0;
        } else {
            D_801E4048->matrix.t[0] = model->boneTransforms[0].trans.vx;
            D_801E4048->matrix.t[1] = -effect->Pos.vy;
            D_801E4048->matrix.t[2] = model->boneTransforms[0].trans.vz + model->modelSetting3;
        }
        D_801E4048->scale.vx = model->modelSetting1;
        D_801E4048->scale.vy = 0;
        D_801E4048->scale.vz = model->modelSetting2;
        ScaleMatrix(&D_801E4048->matrix, &D_801E4048->scale);
        matrix = &D_801E4048->matrix;
        CompMatrix(&model->stageMatrix, matrix, matrix);
        SetRotMatrix(&D_801E4048->matrix);
        SetTransMatrix(&D_801E4048->matrix);
        BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x20);
        D_80163C74 = func_800D29D4(&D_801E4038, (u_long**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
        BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x40);
    }
}

void func_801B30C4(BattleModel* model, Choco0Data* effect);

void func_801B325C(void) {
    BattleModel* model;
    Choco0Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[effect->StartFrame];
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame;
        if (animFrame == 0) {
            *(Block*)&effect->Pos = *(Block*)&model->rootTrans;
            effect->Scale = model->specialFlags;
            model->specialFlags |= 0x10;
        } else {
            if (animFrame >= 0x78) {
                effect->StartFrame = -1;
                return;
            }
            func_801B30C4(model, effect);
            if (animFrame == 0x77) {
                model->rootTrans.vy = effect->Pos.vy;
                model->specialFlags = (model->specialFlags & 0xEB) | ((u8)effect->Scale & 0x14);
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B338C(void) {
    s32 phase;
    BattleModel* model;
    Choco0Data* effect;
    AntlionModelParts* parts;
    s32 frame;
    s32 weight;
    s32 inverseWeight;
    s32 i;
    s16* angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[effect->StartFrame];
    parts = &D_800FA6D8[effect->StartFrame];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 0) {
            *(Block*)&effect->Pos = *(Block*)&model->rootTrans;
            *(Block*)&effect->u.velocity = *(Block*)&model->rootRot;
            effect->Scale = model->specialFlags;
            model->specialFlags |= 0x10;
        } else if ((phase = frame) < 90) {
            func_801B30C4(model, effect);
            if (phase >= 15) {
                phase -= 15;
                if (phase < 60) {
                    if (phase == 0) {
                        func_800D5774(effect->StartFrame);
                    }
                    phase = (phase << 12) / 60;
                    weight = func_801B0D60(phase, -0x2FF);
                    angle = &D_801E404C.vy;
                    *angle += (phase << 8) >> 12;
                    RotMatrix((SVECTOR*)(angle - 1), &D_801E4054->matrix);
                    inverseWeight = 0x1000 - weight;
                    D_801E4054->input.vx = (effect->Pos.vx * inverseWeight) >> 12;
                    D_801E4054->input.vy = 0;
                    D_801E4054->input.vz = ((effect->Pos.vz - D_801E3F0C.t[2]) * inverseWeight) >> 12;
                    ApplyMatrixSV(&D_801E4054->matrix, &D_801E4054->input, &D_801E4054->output);
                    model->rootTrans.vx = D_801E4054->output.vx;
                    model->rootTrans.vz = (u16)D_801E4054->output.vz + (u16)D_801E3F0C.t[2];
                    model->rootRot.vy += 0x100;
                } else {
                    phase = frame - 75;
                    if (phase < 15) {
                        model->colorR = model->colorG = model->colorB = 0;
                        phase = (phase << 12) / 15;
                        model->blendAlpha = phase;
                        for (i = 0; i < model->numBones; i++) {
                            model->boneFlags[i] |= 8;
                        }
                        for (i = 0; i < parts->unk3C; i++) {
                            parts->unk3E[i] |= 8;
                        }
                        model->rootRot.vy += 0x100;
                    }
                }
            }
        } else {
            *(Block*)&model->rootTrans = *(Block*)&effect->Pos;
            *(Block*)&model->rootRot = *(Block*)&effect->u.velocity;
            model->specialFlags |= 2;
            effect->StartFrame = -1;
            return;
        }
        effect->AnimationFrame++;
    }
}

typedef struct {
    SVECTOR vec;
    MATRIX matrix;
    s32 depth;
    s32 unk2C;
    s32 flags;
} AntlionProjection;
extern AntlionProjection* D_801E405C;
extern s32 D_801E4058;

void func_801B3708(void) {
    Choco0Data* effect;
    SVECTOR* pos;
    POLY_F4* prim;
    s32 animFrame;
    s16 x;
    s16 y;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    animFrame = effect->AnimationFrame;
    prim = D_80163C74;
    if (animFrame < 10) {
        *(s32*)&prim->r0 = D_801E4058;
    } else {
        animFrame -= 10;
        if (animFrame < 5) {
            DpqColor((CVECTOR*)&D_801E4058, (animFrame << 12) / 5, (CVECTOR*)&prim->r0);
            prim->code = 0x2A;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    SetRotMatrix((MATRIX*)&D_801E4140);
    SetTransMatrix((MATRIX*)&D_801E4140);
    pos = &effect->Pos;
    D_801E405C->depth = RotTransPers(pos, (long*)&prim->x0, (long*)&D_801E405C->unk2C, (long*)&D_801E405C->flags);
    if (!(D_801E405C->flags & 0x60000)) {
        prim->tag = 0x05000000;
        PSYZ_TAG_WORD(prim, 0x05000000);
        x = prim->x0;
        y = prim->y0;
        prim->x2 = x;
        prim->x1 = prim->x3 = x + 2;
        prim->y1 = y;
        prim->y2 = prim->y3 = y + 2;
        AddPrim(&g_cDb->unk70[D_801E405C->depth >> 2], prim);
        D_80163C74 = (u8*)(prim + 1);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        D_801E405C->vec.vx = 0;
        D_801E405C->vec.vy = 0x80;
        D_801E405C->vec.vz = 0;
        RotMatrix(&D_801E405C->vec, &D_801E405C->matrix);
        D_801E405C->vec.vx = (u16)effect->Pos.vx;
        D_801E405C->vec.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        D_801E405C->vec.vz = (u16)effect->Pos.vz;
        ApplyMatrixSV(&D_801E405C->matrix, &D_801E405C->vec, pos);
        effect->u.velocity.vy = (s16)((s32)(effect->u.velocity.vy * 7) >> 3);
    }
}

void func_801B3910(void) {
    Choco0Data* particle;
    Choco0Data* effect;
    s32 frame;
    s32 radius;
    s32 angle;
    s32 rate;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 30) {
            progress = (frame << 12) / 30;
            rate = (0x300 * progress) >> 12;
        } else {
            rate = 0x300;
            frame -= 30;
            if (frame >= 60) {
                frame -= 60;
                if (frame >= 30) {
                    effect->StartFrame = -1;
                    return;
                }
                progress = (frame << 12) / 30;
                rate = (0x300 * (0x1000 - progress)) >> 12;
            }
        }
        D_801E4060 += rate;
        if (rate >= 0x100) {
            do {
                rate -= 0x100;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B3708)];
                angle = rand() & 0xFFF;
                radius = (((D_801E4164 << 12) >> 12) * (rand() & 0xFFF)) >> 12;
                particle->Pos.vx = (rsin(angle) * radius) >> 12;
                particle->Pos.vz = (rcos(angle) * radius) >> 12;
                particle->Pos.vy = func_801B2FB0(&particle->Pos);
                particle->u.velocity.vy = -((rand() % 100) + 0xC8);
            } while (rate >= 0x100);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s16 D_801E4160;
void func_801B325C(void);
void func_801B338C(void);

void func_801B3B24(s32 targetMask, s32 callbackArg) {
    u8 flags;
    Choco0Data* effect;

    flags = g_BattleModels[targetMask].specialFlags;
    if ((flags & 0x80) && !(flags & 4) && !(flags & 2)) {
        if ((D_801E4160 >> targetMask) & 1) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B338C)];
        } else {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B325C)];
        }
        effect->StartFrame = targetMask;
    }
}

void func_801B290C(void);
void func_801B2DF8(void);
void func_801B3910(void);
void func_801B3B24(s32 targetMask, s32 callbackArg);
extern s8 D_800FAFDC;

void func_801B3BD8(void) {
    Choco0Data* effect;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801E3F0C, (MATRIX*)&D_801E4140);
    if (D_80062D98 == 0) {
        phase = effect->AnimationFrame;
        if (phase >= 5) {
            phase -= 5;
            if (phase < 0x1E) {
                if (phase == 0) {
                    BattleEffectRegister(func_801B290C);
                    BattleEffectRegister(func_801B2DF8);
                    BattleEffectRegister(func_801B2A7C);
                    MagicAnimationRegister(7, 0, 0, func_801B3B24);
                    BattleEffectRegister(func_801B3910);
                    BattleAkaoCommand(0x22, 0x40, 0x105, 0x17F, 0x27E);
                }
            } else {
                phase -= 0x1E;
                if (phase >= 0x3C) {
                    phase -= 0x3C;
                    if (phase >= 0x1E) {
                        D_800FAFDC = 0;
                        effect->StartFrame = -1;
                        BattleAkaoCommand(0x22, 0x40, 0, 0, 0);
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

extern u_long D_801B3DE4[];
extern s16 D_801E3F74[];

// Both arms of the random choice are the same, and the compiler merges them after register
// allocation: only the rand() call stays. Identical arms.
void func_801B3D30(s32 targetMask, s32 callbackArg) {
    s32 unused[2];

    BattleSetLoadTimToVram(D_801B3DE4, 0, 0, 0);
    D_801E4160 = targetMask;
    D_801E3F0C.t[2] = -2000;
    RotMatrixYXZ((SVECTOR*)(&D_801E3F06 - 1), &D_801E3F0C);
    if (rand() & 1) {
        func_801B1EAC(D_801E3F74, &D_801E3F0C, callbackArg);
    } else {
        func_801B1EAC(D_801E3F74, &D_801E3F0C, callbackArg);
    }
    BattleEffectRegister(func_801B3BD8);
    D_800FAFDC = 1;
}
