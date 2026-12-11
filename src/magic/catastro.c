//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

#include <psxsdk/inline_o.h>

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
    /* 0x28 */ s16 Curve;
} CatastroCameraPath; // size:0x2C

extern CatastroCameraPath D_801C872C;
extern CatastroCameraPath D_801C8758;
extern CatastroCameraPath* D_801C8784;
extern CatastroCameraPath* D_801C8788;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

s32 func_801B0B7C(s32 value, s32 ease);
typedef struct {
    /* 0x00 */ SVECTOR Start;
    /* 0x08 */ SVECTOR End;
    /* 0x10 */ char pad10[0x20];
    /* 0x30 */ s32 Depth;
    /* 0x34 */ s32 Interpolation;
    /* 0x38 */ s32 Flags;
} CatastroLineWork;
extern CatastroLineWork* D_801C86A0;
extern MATRIX D_801D885C;

extern s32 D_801C86A4;
extern s32 D_801C86A8;
extern s32 D_801C86AC;
extern s32 D_801C8820;
extern s32 D_801C87E8;
extern s32 D_801C87EC;
extern s32 D_801C87F0;
extern VECTOR D_801C87F4;
extern VECTOR D_801C8804;
extern s32 D_801D88C0;
extern s32 D_801D88C4;
extern s32 D_801D88C8;

extern u16 D_801C86FC;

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
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
} CatastroPair; // size:0x4

typedef struct {
    /* 0x00 */ s32 vx;
    /* 0x04 */ s32 vy;
    /* 0x08 */ s32 vz;
    /* 0x0C */ s32 unk0C;
} CatastroDirection; // size:0x10

typedef struct {
    u8 bytes[8];
} Block;

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern u8 D_801C68F4[];
extern u16 D_801C8668;

extern Block D_801B0050;
extern SVECTOR D_801C864C;
extern MATRIX D_801D887C;
void func_801B2020(SVECTOR* origin, RECT* area);
extern ModelRenderDesc D_801C85E4;
extern VECTOR D_801C8608;
extern DVECTOR D_801C8620;
extern DR_ENV D_801C878C;
extern DR_AREA D_801C87CC;
extern DR_OFFSET D_801C87D8;
extern u16 D_801C87E4[2];
extern DB g_db[2];
extern s32* D_8016209C;
void func_801B2278(SVECTOR* position, Block* block);
typedef struct {
    SVECTOR* Vertex[4];
    POLY_GT4 Poly[2];
} CatastroQuad;

typedef struct {
    MATRIX Matrix;
    s32 pad20[3];
    s32 Flag;
} CatastroProjection;

extern MATRIX D_801C8624;
extern CatastroProjection* D_801C8644;
extern s32 D_801C8648;
extern CatastroQuad D_801D9A90[32][16];
extern SVECTOR D_801D8908[33][17];

void func_801B24C8(SVECTOR* position);

extern s16 D_801D88F4[2];
extern Choco0Data g_BattleEffectSlots[];
extern EffectModel D_801C6C08;
extern u8 D_801C6A1C[];
extern u16 D_801C865C[2];
extern void* D_80163C74;
extern u8 D_800FAFDC;
extern s32 D_801C8838;
extern void* D_801D8838;
extern MATRIX D_800FA6E0[][2];
extern s16 D_801C8676;
extern MATRIX D_801C867C;
extern MATRIX* D_801C869C;
extern s32 D_801C8824;
extern SVECTOR* D_801C8710;

extern CVECTOR D_800F5B70;
extern SVECTOR D_801C8714;
extern s32 D_801C871C;
extern MATRIX* D_801C8720;
extern Choco0Data* D_801C881C;
extern CatastroPair D_801D88CC[];
extern u8 D_800F8380;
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
void BattleComputeRelativeMatrix(BattleWorldView* view, void* bone, MATRIX* out);
void func_801B36E4(void);

void func_801B0C68(void);
void func_801B4AB0(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0058(s32 targetMask, s32 callbackArg) {
    func_801B4AB0(targetMask, callbackArg);
    return &D_801C6C08;
}

void* func_801B0080(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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

static s32 func_801B0B40(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801D88F4[-word - 1];
    }
    return word;
}

s32 func_801B0B7C(s32 value, s32 ease) {
    const s32 start = value;
    s32 steps;
    s32 i;

    steps = ease >> 8;
    if (steps > 0) {
        for (i = 0; i < steps; i++) {
            value = rsin(value / 4);
        }
    } else {
        value = 0x1000 - value;
        for (i = 0; i < -steps; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    }
    steps = ease & 0xFF;
    value = (value * steps + start * (0x100 - steps)) >> 8;
    return value;
}

void func_801B0C68(void) {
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
            D_801C872C.ActorIndex = -1;
            D_801C8758.ActorIndex = -1;
            D_801C872C.FramesLeft = 0;
            D_801C8758.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801C872C.FramesLeft == 0 || D_801C8758.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801C8784 = &D_801C872C;
                D_801C8788 = &D_801C8758;
            } else {
                D_801C8784 = &D_801C8758;
                D_801C8788 = &D_801C872C;
            }
            D_801C8784->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801C8784->Opcode) {
            case CAM_OP_SET_POS:
                D_801C8784->Pos.vx = *effect->u.camera.Script++;
                D_801C8784->Pos.vy = *effect->u.camera.Script++;
                D_801C8784->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801C8784->FramesLeft = func_801B0B40(&effect->u.camera.Script);
                D_801C8784->Step.vx = (*effect->u.camera.Script++ - D_801C8784->Pos.vx) / D_801C8784->FramesLeft;
                D_801C8784->Step.vy = (*effect->u.camera.Script++ - D_801C8784->Pos.vy) / D_801C8784->FramesLeft;
                D_801C8784->Step.vz = (*effect->u.camera.Script++ - D_801C8784->Pos.vz) / D_801C8784->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801C8788->Pos.vx - D_801C8784->Pos.vx;
                delta->vy = D_801C8788->Pos.vy - D_801C8784->Pos.vy;
                delta->vz = D_801C8788->Pos.vz - D_801C8784->Pos.vz;
                D_801C8784->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801C8784->StartPos = D_801C8784->Pos;
                D_801C8784->FramesLeft = func_801B0B40(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801C8784->Step.vx = (delta->vx - D_801C8784->Pos.vx) / D_801C8784->FramesLeft;
                D_801C8784->Step.vy = (delta->vy - D_801C8784->Pos.vy) / D_801C8784->FramesLeft;
                D_801C8784->Step.vz = (delta->vz - D_801C8784->Pos.vz) / D_801C8784->FramesLeft;
                if (D_801C8788->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801C8788->Pos.vx + D_801C8788->Step.vx * D_801C8788->FramesLeft;
                    otherEnd->vy = D_801C8788->Pos.vy + D_801C8788->Step.vy * D_801C8788->FramesLeft;
                    otherEnd->vz = D_801C8788->Pos.vz + D_801C8788->Step.vz * D_801C8788->FramesLeft;
                } else {
                    otherEnd->vx = D_801C8788->Pos.vx;
                    otherEnd->vy = D_801C8788->Pos.vy;
                    otherEnd->vz = D_801C8788->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801C8784->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801C8784->u.dolly.Distance) /
                    D_801C8784->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801C8784->FramesLeft = func_801B0B40(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801C8784->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801C8784->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801C8784->Pos.vz;
                D_801C8784->StartPos.vx = ((delta->vx - D_801C8784->Step.vx * D_801C8784->FramesLeft) * 2) /
                                          (D_801C8784->FramesLeft * D_801C8784->FramesLeft);
                D_801C8784->StartPos.vy = ((delta->vy - D_801C8784->Step.vy * D_801C8784->FramesLeft) * 2) /
                                          (D_801C8784->FramesLeft * D_801C8784->FramesLeft);
                D_801C8784->StartPos.vz = ((delta->vz - D_801C8784->Step.vz * D_801C8784->FramesLeft) * 2) /
                                          (D_801C8784->FramesLeft * D_801C8784->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801C8784->FramesLeft = func_801B0B40(&effect->u.camera.Script);
                D_801C8784->Curve = *effect->u.camera.Script++;
                D_801C8784->u.ease.Progress = 0;
                D_801C8784->StartPos.vx = D_801C8784->Pos.vx;
                D_801C8784->StartPos.vy = D_801C8784->Pos.vy;
                D_801C8784->StartPos.vz = D_801C8784->Pos.vz;
                D_801C8784->u.ease.ProgressStep = 0x1000 / D_801C8784->FramesLeft;
                D_801C8784->Step.vx = *effect->u.camera.Script++ - D_801C8784->Pos.vx;
                D_801C8784->Step.vy = *effect->u.camera.Script++ - D_801C8784->Pos.vy;
                D_801C8784->Step.vz = *effect->u.camera.Script++ - D_801C8784->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801C8784->ActorIndex = *effect->u.camera.Script++;
                if (D_801C8784->ActorIndex == 0) {
                    D_801C8784->ActorIndex = effect->Scale;
                }
                D_801C8784->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801C8784->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801C8784->FramesLeft = func_801B0B40(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801C8784 = &D_801C872C;
        D_801C8788 = &D_801C8758;
        for (i = 0; i < 2; i++) {
            switch (D_801C8784->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801C8784->Step.vx += D_801C8784->StartPos.vx;
                D_801C8784->Step.vy += D_801C8784->StartPos.vy;
                D_801C8784->Step.vz += D_801C8784->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801C8784->Pos.vx += D_801C8784->Step.vx;
                D_801C8784->Pos.vy += D_801C8784->Step.vy;
                D_801C8784->Pos.vz += D_801C8784->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801C8784->StartPos.vx += D_801C8784->Step.vx;
                D_801C8784->StartPos.vy += D_801C8784->Step.vy;
                D_801C8784->StartPos.vz += D_801C8784->Step.vz;
                D_801C8784->u.dolly.Distance += D_801C8784->u.dolly.DistanceStep;
                worldPos->vx = D_801C8788->Pos.vx - D_801C8784->StartPos.vx;
                worldPos->vy = D_801C8788->Pos.vy - D_801C8784->StartPos.vy;
                worldPos->vz = D_801C8788->Pos.vz - D_801C8784->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801C8784->Pos.vx = D_801C8788->Pos.vx - ((delta->vx * D_801C8784->u.dolly.Distance) >> 12);
                D_801C8784->Pos.vy = D_801C8788->Pos.vy - ((delta->vy * D_801C8784->u.dolly.Distance) >> 12);
                D_801C8784->Pos.vz = D_801C8788->Pos.vz - ((delta->vz * D_801C8784->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801C8784->u.ease.Progress += D_801C8784->u.ease.ProgressStep;
                t = func_801B0B7C(t, D_801C8784->Curve);
                D_801C8784->Pos.vx = D_801C8784->StartPos.vx + ((D_801C8784->Step.vx * t) >> 12);
                D_801C8784->Pos.vy = D_801C8784->StartPos.vy + ((D_801C8784->Step.vy * t) >> 12);
                D_801C8784->Pos.vz = D_801C8784->StartPos.vz + ((D_801C8784->Step.vz * t) >> 12);
                break;
            }
            D_801C8784->FramesLeft--;
            D_801C8784 = &D_801C8758;
            D_801C8788 = &D_801C872C;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801C872C.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801C872C.ActorIndex == -1) {
                RotTrans(&D_801C872C.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801C872C.Pos, worldPos);
                if (D_801C872C.PartIndex != -1) {
                    BattleGetPartPosition(D_801C872C.ActorIndex, D_801C872C.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801C872C.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801C872C.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801C872C.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801C8758.Opcode != 9) {
            if (D_801C8758.ActorIndex == -1) {
                RotTrans(&D_801C8758.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801C8758.Pos, worldPos);
                if (D_801C8758.PartIndex != -1) {
                    BattleGetPartPosition(D_801C8758.ActorIndex, D_801C8758.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801C8758.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801C8758.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801C8758.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801C872C.Opcode != 9) {
            g_BattleCameraPos = D_801C872C.Pos;
        }
        if (D_801C8758.Opcode != 9) {
            g_BattleCameraTarget = D_801C8758.Pos;
        }
    }
}

static void func_801B1C9C(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C68)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void func_801B1D00(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame & 1) {
            g_BattleWorldView.u.sub.trans.vy = 100;
        } else {
            g_BattleWorldView.u.sub.trans.vy = -100;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 100) {
            g_BattleWorldView.u.sub.trans.vy = 0;
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801C85D4;

void func_801B1D7C(void) {
    Choco0Data* effect;
    s16 frame;
    s16 scale;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 3) {
        D_801C85D4.color = 0;
        scale = (frame << 0xD) / 3;
    } else {
        step = frame - 3;
        if (step < 5) {
            D_801C85D4.color = (step << 0xC) / 5;
            scale = 0x2000;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, scale, 0);
    D_80163C74 = func_800D29D4(&D_801C85D4, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern CatastroDirection D_801B0040;

s32 func_801B1E94(SVECTOR* arg0, SVECTOR* arg1, MATRIX* matrix) {
    VECTOR side;
    CatastroDirection dir;
    VECTOR up;
    s32 distance;

    dir = D_801B0040;
    dir.vx = arg1->vx - arg0->vx;
    dir.vy = arg1->vy - arg0->vy;
    dir.vz = arg1->vz - arg0->vz;
    distance = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)((VECTOR*)&dir, (VECTOR*)&dir));

    side.vx = dir.vy;
    side.vy = -dir.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    OuterProduct12(&side, (VECTOR*)&dir, &up);
    VectorNormal(&up, &up);

    matrix->m[0][0] = side.vx;
    matrix->m[1][0] = side.vy;
    matrix->m[2][0] = side.vz;
    matrix->m[0][1] = dir.vx;
    matrix->m[1][1] = dir.vy;
    matrix->m[2][1] = dir.vz;
    matrix->m[0][2] = up.vx;
    matrix->m[1][2] = up.vy;
    matrix->m[2][2] = up.vz;
    matrix->t[0] = arg0->vx;
    matrix->t[1] = arg0->vy;
    matrix->t[2] = arg0->vz;
    return distance;
}

void func_801B2020(SVECTOR* origin, RECT* area) {
    s32 prevOffsetX;
    s32 prevOffsetY;
    s32* trans;
    MATRIX* matrix;
    ModelRenderDesc* model;
    s16* sizeSlot;
    TILE* tile;
    u16* offsetSlot;

    trans = &D_801C8608.vx;
    *trans = -origin->vz / 4;
    D_801C8608.vy = -origin->vx / 4;
    D_801C8608.vz = origin->vy;
    SetDrawEnv(&D_801C878C, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801C878C);
    ReadGeomOffset(&prevOffsetX, &prevOffsetY);
    SetGeomOffset(area->w / 2, area->h / 2);
    matrix = (MATRIX*)((u8*)trans - 0x14);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    model = &D_801C85E4;
    model->model = D_8016209C;
    D_801C85E4.color = (u16)D_800F5B74;
    SetFarColor(D_800F5B70.r, D_800F5B70.g, D_800F5B70.b);
    D_80163C74 = func_801B0080(model, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(prevOffsetX, prevOffsetY);
    sizeSlot = &D_801C8620.vx;
    tile = (TILE*)((u8*)sizeSlot - 0xC);
#ifdef PLATFORM_PSYZ
    // the TILE is PS1 bytes in the overlay data: w is the word at sizeSlot
    *sizeSlot = area->w;
#else
    tile->w = area->w;
#endif
    D_801C8620.vy = area->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM(tile));
    SetDrawArea(&D_801C87CC, area);
    AddPrim(&g_cDb->unk4080[1], &D_801C87CC);
    offsetSlot = D_801C87E4;
    *offsetSlot = (u16)area->x;
    D_801C87E4[1] = (u16)area->y;
    SetDrawOffset(&D_801C87D8, offsetSlot);
    AddPrim(&g_cDb->unk4080[1], &D_801C87D8);
}

void func_801B2278(SVECTOR* position, Block* block) {
    CatastroQuad* quad;
    POLY_GT4* poly;
    s32 x;
    s32 z;
    s32 row;
    s32 col;
    s32 part;
    s32 bottomV;

    position->vy = ReadGeomScreen() * 0x18;
    func_801B2020(position, (RECT*)block);
    for (row = 0; row < 0x20; row++) {
        for (col = 0; col < 0x10; col++) {
            quad = &D_801D9A90[row][col];
            quad->Vertex[0] = &D_801D8908[row][col];
            quad->Vertex[1] = &D_801D8908[row][col + 1];
            quad->Vertex[2] = &D_801D8908[row + 1][col];
            quad->Vertex[3] = &D_801D8908[row + 1][col + 1];
            for (part = 0; part < 2; part++) {
                poly = &quad->Poly[part];
                *(u32*)&poly->tag = 0x0C000000;
                PSYZ_TAG_WORD(poly, 0x0C000000);
                *(u32*)&poly->r0 = 0x3C808080;
                *(u32*)&poly->r1 = 0x3C808080;
                *(u32*)&poly->r2 = 0x3C808080;
                *(u32*)&poly->r3 = 0x3C808080;
                poly->u0 = poly->u2 = col * 8;
                poly->u1 = poly->u3 = (col + 1) * 8 - (col >= 0xF);
                poly->v0 = poly->v1 = row * 8;
                bottomV = (row + 1) * 8;
                bottomV -= row >= 0x1F;
                poly->v2 = poly->v3 = bottomV;
                poly->tpage = 0x14E;
            }
        }
    }

    for (row = 0, x = -0x3000; row < 0x21; row++) {
        for (col = 0, z = -0x1800; col < 0x11; col++) {
            D_801D8908[row][col].vz = z;
            z += 0x300;
            D_801D8908[row][col].vx = x;
            D_801D8908[row][col].vy = 0;
        }
        x += 0x300;
    }
}

void func_801B24C8(SVECTOR* position) {
    s32 row;
    s32 column;

    D_801C8624.t[0] = position->vx;
    D_801C8624.t[1] = position->vy;
    D_801C8624.t[2] = position->vz;
    CompMatrix(&g_BattleWorldView.m, &D_801C8624, &D_801C8644->Matrix);
    SetRotMatrix(&D_801C8644->Matrix);
    SetTransMatrix(&D_801C8644->Matrix);
    for (row = 0; row < 32; row++) {
        for (column = 0; column < 16; column++) {
            gte_ldv3(D_801D9A90[row][column].Vertex[0], D_801D9A90[row][column].Vertex[1],
                     D_801D9A90[row][column].Vertex[2]);
            gte_rtpt();
            gte_stflg(&D_801C8644->Flag);
            if (!(D_801C8644->Flag & 0x60000)) {
                gte_stsxy3(&D_801D9A90[row][column].Poly[D_801C8648].x0, &D_801D9A90[row][column].Poly[D_801C8648].x1,
                           &D_801D9A90[row][column].Poly[D_801C8648].x2);
                gte_ldv0(D_801D9A90[row][column].Vertex[3]);
                gte_rtps();
                gte_stsxy(&D_801D9A90[row][column].Poly[D_801C8648].x3);
                addPrim(&g_cDb->unk4078[0], &D_801D9A90[row][column].Poly[D_801C8648]);
            }
        }
    }
    D_801C8648 ^= 1;
}

void func_801B27BC(SVECTOR* position) {
    s32 centerX;
    s32 centerZ;
    s32 firstX, lastX, firstZ, lastZ;
    s32 x, z;
    s32 dx, dz;
    s32 gridX, gridZ;
    s32 strength, height;
    s32 shade;
    u32 high;
    u32 lower;

    centerX = position->vx;
    firstX = (centerX - 2000) / 768 + 16;
    centerZ = position->vz - D_801D887C.t[2];
    if (firstX <= 0) {
        firstX = 1;
    }
    lastX = (centerX + 2000) / 768 + 16;
    if (lastX >= 33) {
        lastX = 32;
    }
    firstZ = (centerZ - 2000) / 768 + 8;
    if (firstZ <= 0) {
        firstZ = 1;
    }
    lastZ = (centerZ + 2000) / 768 + 8;
    if (lastZ >= 17) {
        lastX = 16;
    }
    for (x = firstX; x < lastX; x++) {
        gridX = x * 768 - 12288;
        z = firstZ;
        dx = gridX - centerX;
        if (z < lastZ) {
            do {
                gridZ = z * 768 - 6144;
                dz = gridZ - centerZ;
                strength = (SquareRoot0(dx * dx + dz * dz) << 12) / 2000;
                strength = 4096 - strength * strength / 4096;
                height = strength * 125 >> 10;
                if (D_801D8908[x][z].vy < height) {
                    shade = ((-(strength * 96)) >> 12) + 128;
                    high = shade << 16;
                    lower = (shade << 8) | 0x3C000000;
                    shade |= high | lower;
                    D_801D8908[x][z].vy = height;
                    *(s32*)&D_801D9A90[x][z].Poly[0].r0 = *(s32*)&D_801D9A90[x][z].Poly[1].r0 =
                        *(s32*)&D_801D9A90[x][z - 1].Poly[0].r1 = *(s32*)&D_801D9A90[x][z - 1].Poly[1].r1 =
                            *(s32*)&D_801D9A90[x - 1][z].Poly[0].r2 = *(s32*)&D_801D9A90[x - 1][z].Poly[1].r2 =
                                *(s32*)&D_801D9A90[x - 1][z - 1].Poly[0].r3 =
                                    *(s32*)&D_801D9A90[x - 1][z - 1].Poly[1].r3 = shade;
                }
                z++;
            } while (z < lastZ);
        }
    }
}

void func_801B2AC4(void) {
    Block block;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    Choco0Data* effect;
    s16 frame;
    u16* slot;

    block = D_801B0050;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        slot = (u16*)&D_801C864C.vz;
        *slot = *(u16*)&D_801D887C.t[2];
        func_801B2278((SVECTOR*)((u8*)slot - 4), &block);
        D_801C864C.vy = 0;
    }
    func_801B24C8(&D_801C864C);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x8A) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B2BA4(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x5000, 0);
    D_801C865C[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C865C - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= D_801C6A1C[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2C64(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    u16* frameSlot;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    frameSlot = &D_801C8668;
    *frameSlot = effect->AnimationFrame;
    depth = matrix->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)&g_cDb->unk70[depth >> 4], 0x20);
        D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 12, D_80163C74);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C68F4[0]) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vy = (u16)effect->Pos.vy - (u16)effect->u.velocity.vy;
    }
}

void func_801B2D74(void) {
    Choco0Data* effect;
    s16* frameSlot;
    VECTOR* scaleVec;
    s32 quotient;
    s32 scale;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    quotient = (effect->AnimationFrame << 0xC) / 10;
    scale = (s32)(quotient * 0x3000) >> 0xC;
    scaleVec = (VECTOR*)((u8*)D_801C869C + 0x20);
    scaleVec->vx = scaleVec->vy = scaleVec->vz = scale;
    frameSlot = &D_801C8676;
    *frameSlot = quotient;
    CompMatrix(D_800FA6E0[D_801C8824], &D_801C867C, D_801C869C);
    ScaleMatrix(D_801C869C, (VECTOR*)((u8*)D_801C869C + 0x20));
    SetRotMatrix(D_801C869C);
    SetTransMatrix(D_801C869C);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2ECC(void) {
    Choco0Data* effect;
    LINE_F2* prim;
    s32 frame;
    s32 blend;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 3) {
        D_801C86A0->Start.vx = effect->Pos.vx;
        D_801C86A0->Start.vy = effect->Pos.vy;
        D_801C86A0->Start.vz = effect->Pos.vz;
        blend = (frame << 12) / 3;
        D_801C86A0->End.vx = effect->Pos.vx + (((effect->u.velocity.vx - effect->Pos.vx) * blend) >> 12);
        D_801C86A0->End.vy = effect->Pos.vy + (((effect->u.velocity.vy - effect->Pos.vy) * blend) >> 12);
        D_801C86A0->End.vz = effect->Pos.vz + (((effect->u.velocity.vz - effect->Pos.vz) * blend) >> 12);
    } else {
        frame -= 3;
        if (frame < 3) {
            blend = 0x1000 - ((frame << 12) / 3);
            D_801C86A0->Start.vx = effect->Pos.vx + (((effect->u.velocity.vx - effect->Pos.vx) * blend) >> 12);
            D_801C86A0->Start.vy = effect->Pos.vy + (((effect->u.velocity.vy - effect->Pos.vy) * blend) >> 12);
            D_801C86A0->Start.vz = effect->Pos.vz + (((effect->u.velocity.vz - effect->Pos.vz) * blend) >> 12);
            D_801C86A0->End.vx = effect->u.velocity.vx;
            D_801C86A0->End.vy = effect->u.velocity.vy;
            D_801C86A0->End.vz = effect->u.velocity.vz;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }

    prim = D_80163C74;
    SetRotMatrix(&D_801D885C);
    SetTransMatrix(&D_801D885C);
    D_801C86A0->Depth =
        RotTransPers3(&D_801C86A0->Start, &D_801C86A0->End, &D_801C86A0->End, (long*)&prim->x0, (long*)&prim->x1,
                      (long*)&prim->x1, &D_801C86A0->Interpolation, &D_801C86A0->Flags);
    if (!(D_801C86A0->Flags & 0x60000)) {
        prim->tag = 0x03000000;
        PSYZ_TAG_WORD(prim, 0x03000000);
        *(u32*)&prim->r0 = 0x40FFFFFF;
        AddPrim(&g_cDb->unk70[D_801C86A0->Depth >> 2], prim);
        D_80163C74 = prim + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
    }
}

s32 func_801B3184(SVECTOR* position) {
    SVECTOR target;
    s32 blend;
    s32 inverseBlend;
    s32 speed;
    s32 directionX;

    if (D_801C86A4 == 0) {
        while (!((D_801C8820 >> D_801C86AC) & 1)) {
            D_801C86AC++;
        }
        BattleGetPartPosition(D_801C86AC, g_BattleModels[D_801C86AC].boneIndices[0], &target);
        position->vx = (s16)(target.vx - 1000) + rand() % 2000;
        position->vy = 0;
        position->vz = (s16)(target.vz - 1000) + rand() % 2000;
        D_801C87E8 = 0;
        D_801C86A4++;
    }
    if (D_801C87E8 == 0) {
        D_801C86A8 = D_801C86AC++;
        if (D_801C8820 < (1 << D_801C86AC)) {
            D_801C86AC = -1;
        } else {
            while (!((D_801C8820 >> D_801C86AC) & 1)) {
                D_801C86AC++;
            }
        }
        BattleGetPartPosition(D_801C86A8, g_BattleModels[D_801C86A8].boneIndices[0], &target);
        D_801C87F4.vx = target.vx - position->vx;
        D_801C87F4.vy = 0;
        D_801C87F4.vz = target.vz - position->vz;
        D_801C87EC = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801C87F4, &D_801C87F4)) / D_801D88C4;
        D_801C87E8 = D_801D88C8;
    }
    if (D_801C87E8 > D_801D88C0) {
        position->vx += (D_801C87F4.vx * D_801C87EC) >> 12;
        position->vz += (D_801C87F4.vz * D_801C87EC) >> 12;
    } else if (D_801C86AC != -1) {
        BattleGetPartPosition(D_801C86AC, g_BattleModels[D_801C86AC].boneIndices[0], &target);
        D_801C8804.vx = target.vx - position->vx;
        D_801C8804.vy = 0;
        D_801C8804.vz = target.vz - position->vz;
        D_801C87F0 = SquareRoot0(((long (*)(VECTOR*, VECTOR*))VectorNormal)(&D_801C8804, &D_801C8804)) / D_801D88C0;
        blend = func_801B0B7C((D_801C87E8 << 12) / D_801D88C0, 0x130);
        inverseBlend = 0x1000 - blend;
        directionX = (blend * D_801C87F4.vx + inverseBlend * D_801C8804.vx) >> 12;
        speed = (blend * D_801C87EC + inverseBlend * D_801C87F0) >> 12;
        position->vx += (directionX * speed) >> 12;
        position->vz += (((blend * D_801C87F4.vz + inverseBlend * D_801C8804.vz) >> 12) * speed) >> 12;
    } else {
        position->vx += (D_801C87F4.vx * D_801C87EC) >> 12;
        position->vz += (D_801C87F4.vz * D_801C87EC) >> 12;
        D_801C87E8++;
    }
    D_801C87E8--;
    return 0;
}

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
} CatastroVecU16; // size:0x6

extern CatastroVecU16 D_801C8830;
extern ModelRenderDesc D_801C86B0;
extern MATRIX D_801C86C0;
extern VECTOR D_801C86E0;
extern SVECTOR D_801C8814;
extern MATRIX D_801D883C;
void BattleMatrixOrthonormalize(MATRIX* matrix);

void func_801B36E4(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s32 frame;
    s32 i;
    s32 offset;
    s32 radius;
    s32 distance;
    s32 y;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 15) {
        if (D_80062D98 == 0 && (s16)(frame % 5) == 0) {
            BattleEffectRegister(func_801B2D74);
        }
        CompMatrix(D_800FA6E0[D_801C8824], &D_801C86C0, &D_801D885C);
        BattleMatrixOrthonormalize(&D_801D885C);
        D_801C86E0.vx = (frame * 0xD00) / 15;
        ScaleMatrix(&D_801D885C, &D_801C86E0);
    } else {
        frame -= 15;
        if (frame < 100) {
            if (D_80062D98 == 0) {
                func_801B3184(&D_801C8814);
                func_801B27BC(&D_801C8814);
                for (i = 0; i < 3; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2BA4)];
                    offset = (i << 12) / 3 + rand() % 1365;
                    child->Pos.vx = D_801C8814.vx + ((rsin(offset) * 1000) >> 12);
                    child->Pos.vy = 0;
                    child->Pos.vz = D_801C8814.vz + ((rcos(offset) * 1000) >> 12);
                }
                for (i = 0; i < 2; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2C64)];
                    offset = (i << 11) + rand() % 0x800;
                    radius = rand() % 700 + 500;
                    child->Pos.vx = D_801C8814.vx + ((rsin(offset) * radius) >> 12);
                    child->Pos.vy = 0;
                    child->Pos.vz = D_801C8814.vz + ((rcos(offset) * radius) >> 12);
                    child->Scale = rand() % 0x2000 + 0x4000;
                    child->u.velocity.vy = rand() % 50 + 50;
                }
            }
            distance = func_801B1E94((SVECTOR*)&D_801C8830, &D_801C8814, &D_801D883C);
            D_801C86E0.vx = 0xD00;
            D_801C86E0.vy = (distance << 12) / 12500;
            CompMatrix(&g_BattleWorldView.m, &D_801D883C, &D_801D885C);
            BattleMatrixOrthonormalize(&D_801D885C);
            ScaleMatrix(&D_801D885C, &D_801C86E0);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801D885C);
    SetTransMatrix(&D_801D885C);
    D_80163C74 = func_800D29D4(&D_801C86B0, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame < 109) {
            for (i = 0; i < 5; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B2ECC)];
                child->Pos.vx = child->u.velocity.vx = rand() % 3000 - 1500;
                offset = rand() % 1500 + 500;
                y = 12500 - offset;
                if (y != 1000) {
                    y = rand() % (11500 - offset) + 1000;
                }
                child->Pos.vy = y;
                child->Pos.vz = child->u.velocity.vz = 0;
                // The target reloads and stores this field: original code.
                child->Pos.vy += 0;
                child->u.velocity.vy = child->Pos.vy + offset;
            }
        }
    }
}

void func_801B3CF0(void) {
    Choco0Data* effect;
    u16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, 0);
    frameSlot = &D_801C86FC;
    *frameSlot = effect->AnimationFrame;
    D_801D8838 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801D8838);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        effect->AnimationFrame = frame + 1;
        if (effect->AnimationFrame >= D_801C68F4[0]) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vx = (effect->u.velocity.vx * 5) >> 3;
        effect->u.velocity.vy = ((effect->u.velocity.vy * 5) >> 3) - 0xA;
        effect->u.velocity.vz = (effect->u.velocity.vz * 5) >> 3;
    }
}

s32 rand(void);

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
} CatastroVecS16; // size:0x6

extern CatastroVecS16 D_801C8700;
extern CatastroVecU16* D_801C870C;

void func_801B3E24(void) {
    Choco0Data* newEffect;
    Choco0Data* effect;
    s16 nextFrame;
    s32 frame;
    s32 blend;
    s32 velX;
    s32 speed;
    s32 angle;
    s32 newIndex;
    s32 rnd;
    s32 fraction;
    s32 i;
    s32 adjusted;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            newIndex = BattleEffectRegister(func_801B3CF0);
            D_801C870C->unk0 = (u16)D_801C8830.unk0;
            D_801C870C->unk2 = (u16)D_801C8830.unk2;
            D_801C870C->unk4 = (u16)D_801C8830.unk4;
            frame = effect->AnimationFrame;
            newEffect = &g_BattleEffectSlots[newIndex];
            if (frame != 0) {
                fraction = i << 0xC;
                if (fraction < 0) {
                    fraction += 3;
                }
                blend = fraction >> 2;
                frame = 0x1000 - blend;
                D_801C870C->unk0 = (u16)((s32)((D_801C8700.unk0 * blend) + ((s16)D_801C870C->unk0 * frame)) >> 0xC);
                D_801C870C->unk2 = (u16)((s32)((D_801C8700.unk2 * blend) + ((s16)D_801C870C->unk2 * frame)) >> 0xC);
                D_801C870C->unk4 = (u16)((s32)((D_801C8700.unk4 * blend) + ((s16)D_801C870C->unk4 * frame)) >> 0xC);
            }
            newEffect->Pos.vx = (s16)D_801C870C->unk0;
            newEffect->Pos.vy = (s16)D_801C870C->unk2;
            newEffect->Pos.vz = (s16)D_801C870C->unk4;
            speed = (rand() % 100) + 0x32;
            angle = rand() & 0xFFF;
            velX = speed * rsin(angle);
            newEffect->u.velocity.vy = 0;
            newEffect->u.velocity.vx = (s16)(velX >> 0xC);
            newEffect->u.velocity.vz = (s16)((s32)(speed * rcos(angle)) >> 0xC);
            adjusted = rand();
            rnd = adjusted;
            if (rnd < 0) {
                adjusted = rnd + 0x7FF;
            }
            i += 1;
            newEffect->Scale = (rnd - ((adjusted >> 0xB) << 0xB)) + 0x800;
        } while (i < 4);
        D_801C8700.unk0 = (s16)(u16)newEffect->Pos.vx;
        D_801C8700.unk2 = (u16)newEffect->Pos.vy;
        D_801C8700.unk4 = (u16)newEffect->Pos.vz;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x23) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B40C8(void) {
    Choco0Data* effect;
    s32 i;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 2; i++) {
            D_801C8710->vx = (u16)g_BattleModels[D_801C8824].rootTrans.vx + (rand() % 1000 - 500);
            D_801C8710->vy = (u16)g_BattleModels[D_801C8824].rootTrans.vy + 100;
            D_801C8710->vz = (u16)g_BattleModels[D_801C8824].rootTrans.vz + (rand() % 1000 - 500);
            scale = rand() % 0x800 + 0x1000;
            BattleSpawnSparkleEffect(D_801C8710, scale, scale);
        }
        if (++effect->AnimationFrame >= 4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B40C8();
extern u8 D_80151A4E;

typedef struct {
    /* 0x00 */ u8 pad00[0x0C];
    /* 0x0C */ u16 D_8015120C;
    /* 0x0E */ u8 pad0E[0x66];
} CatastroActorRecord; // size:0x74

extern CatastroActorRecord D_80151200[];

void func_801B42A8(void) {
    Choco0Data* effect;
    s16 frame;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        phase = frame + 1;
        if (phase >= 0x36) {
            phase = frame - 0x35;
            if (phase < 0xA) {
                if (phase == 0) {
                    BattleEffectRegister(func_801B40C8);
                }
                *(s16*)(&D_80151A4E + (D_801C8824 * 0xB9C)) = (phase * phase * 0x64) - (phase * 0x7D0);
            } else {
                phase = frame - 0x3F;
                if (phase >= 0x13) {
                    phase = frame - 0x52;
                    if (phase < 0x73) {
                        if (phase == 0x31) {
                            D_80151200[D_801C8824].D_8015120C |= 2;
                        } else if (phase == 0x72) {
                            D_80151200[D_801C8824].D_8015120C &= 0xFFFD;
                        }
                    } else {
                        phase = frame - 0xC5;
                        if (phase >= 0xA) {
                            BattleEffectRegister(func_801B40C8);
                            *(s16*)(&D_80151A4E + (D_801C8824 * 0xB9C)) = 0;
                            effect->StartFrame = -1;
                            return;
                        }
                        *(s16*)(&D_80151A4E + (D_801C8824 * 0xB9C)) = (phase * phase * 0x64) - 0x2710;
                    }
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);

void func_801B4538(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            func_800D5138(4);
        }
        if (effect->AnimationFrame == 4) {
            D_800F5B74 = 0;
        }
        if (effect->AnimationFrame == 5) {
            BattleFixedPointRampReconfigure(5);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B45DC(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s32 frame;
    s16* event;
    u16 target;
    s32 index;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleComputeRelativeMatrix(&g_BattleWorldView, D_800FA6E0[D_801C8824], D_801C8720);
    ApplyMatrixSV(D_801C8720, &D_801C8714, (SVECTOR*)&D_801C8830);
    D_801C8830.unk0 += (u16)D_801C8720->t[0];
    D_801C8830.unk2 += (u16)D_801C8720->t[1];
    D_801C8830.unk4 += (u16)D_801C8720->t[2];
    if (!D_80062D98) {
        frame = effect->AnimationFrame;
        if (frame < 54) {
            if (frame == 0) {
                D_800F5B70.r = 0x40;
                D_800F5B70.g = 0x10;
                D_800F5B70.b = 0;
                BattleFixedPointRampUpdateInit(0x500, 10);
            }
            if (frame == 30) {
                BattleEffectRegister(func_801B3E24);
                BattleAkaoCommand(0x20, BattlePositionToStereoPan(&g_BattleModels[D_801C8824].rootTrans), 0x18C);
            }
        } else {
            frame -= 54;
            if (frame >= 10) {
                frame -= 10;
                if (frame < 19) {
                    if (frame == 0) {
                        D_801C881C = &g_BattleEffectSlots[BattleEffectRegister(func_801B2AC4)];
                    }
                } else {
                    frame -= 19;
                    if (frame < 115) {
                        if (frame == 0) {
                            BattleEffectRegister(func_801B36E4);
                            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B1D7C)];
                            *(Block*)&child->Pos = *(Block*)&D_801C8830;
                            BattleAkaoCommand(0x20, BattlePositionToStereoPan((SVECTOR*)&D_801C8830), 0x182);
                        }
                        if (frame == 15) {
                            BattleEffectRegister(func_801B1D00);
                        }
                        if (frame >= 15) {
                            frame -= 15;
                            if ((frame / 9) * 9 == frame - 4 && D_801C871C < 10) {
                                event = BattleEventQueuePush(10);
                                index = D_801C871C;
                                event[0] = (u16)D_801D88CC[index].unk00;
                                target = D_801D88CC[index].unk02;
                                D_801C871C = index + 1;
                                event[8] = target;
                            }
                        }
                    } else {
                        frame -= 115;
                        if (frame < 10) {
                            if (frame == 0) {
                                BattleEffectRegister(func_801B4538);
                            }
                        } else {
                            frame -= 10;
                            if (frame < 10) {
                                if (frame == 0) {
                                    BattleAkaoCommand(
                                        0x20, BattlePositionToStereoPan(&g_BattleModels[D_801C8824].rootTrans), 0x38);
                                }
                            } else {
                                D_800F8380 = 0;
                                effect->StartFrame = -1;
                            }
                        }
                    }
                }
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B49CC(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D8838 = (void*)((effect->AnimationFrame << 15) + (s32)&D_801C8838);
    effect->AnimationFrame = (u16)effect->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
        D_800FAFDC = 0;
    }
}

extern u8 D_801517F0[0x4E];

void func_801B4A34(void) {
    s32 count;
    s32 kind;
    s32 slot;

    count = 0;
    for (kind = 0; kind < 0xA; kind++) {
        for (slot = 0; slot < 0xA; slot++) {
            if (D_801517F0[slot] == kind) {
                D_801D88CC[count].unk00 = kind;
                D_801D88CC[count].unk02 = slot;
                count++;
            }
        }
    }
}

s32 BattleCountSetBits(s32);
void func_801B42A8();
extern u32 D_801B4CD4;
extern s16 D_801C8518;
extern SVECTOR D_801C8724;
extern SVECTOR D_801C8828;

void func_801B4AB0(s32 targetMask, s32 callbackArg) {
    s32 total;
    s32 half;
    s32 slot;

    BattleSetLoadTimToVram(&D_801B4CD4, 0, 0, 0);
    BattleEffectRegister(func_801B49CC);
    D_801C8820 = targetMask;
    D_801C8824 = callbackArg;
    BattleEntityGetCenter(targetMask, &D_801C8828);
    if (D_801C8828.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801C8724.vy = 0x800;
    }
    RotMatrixYXZ(&D_801C8724, &D_801D887C);
    D_801D887C.t[0] = 0;
    D_801D887C.t[1] = 0;
    D_801D887C.t[2] = D_801C8828.vz;
    total = 0x5A / BattleCountSetBits(targetMask);
    half = total / 2;
    D_801D88C8 = total;
    D_801D88C4 = half;
    D_801D88C0 = total - half;
    func_801B4A34();
    slot = BattleEffectRegister(func_801B45DC);
    *(Block*)&g_BattleEffectSlots[slot].Pos = *(Block*)&D_801C8828;
    BattleEffectRegister(func_801B42A8);
    func_801B1C9C(&D_801C8518, &D_801D887C, callbackArg);
    D_800FAFDC = 1;
    D_800F8380 |= 8;
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/catastro", D_801B0040);

INCLUDE_RODATA("asm/us/magic/nonmatchings/catastro", D_801B0050);
