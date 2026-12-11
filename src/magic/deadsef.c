//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "psxsdk/inline_o.h"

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

extern SVECTOR* D_801B42D8;
#include "../battle/battle.h"

extern MATRIX D_801B42B8;
extern s16 D_801B42DC[];

typedef struct {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ s16 count;
    /* 0x12 */ char pad12[0x66];
    /* 0x78 */ s32* models[10];
} DeadsefTable;

extern DeadsefTable D_80154754;
extern MATRIX D_801B431C;
extern ModelRenderDesc D_801B433C;
extern MATRIX* D_801B434C;

void func_801B2908(s32 frame);
void* func_801B0060(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim, void* verts, void* offsets, void* fades);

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
} DeadsefCameraPath; // size:0x2C

extern DeadsefCameraPath D_801B43E0;
extern DeadsefCameraPath D_801B440C;
extern DeadsefCameraPath* D_801B4438;
extern DeadsefCameraPath* D_801B443C;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

extern s32 D_801B43DC;
extern SVECTOR D_801B4444;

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
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
} DeadsefTransform;

typedef struct {
    SVECTOR Rot;
    VECTOR Scale;
    MATRIX Matrix;
} DeadsefParticleTransform;

typedef struct {
    s16 StartFrame;
    s16 Velocity;
} DeadsefParticleTiming;

typedef struct {
    VECTOR Vertices[4];
    s32 Flag;
} DeadsefVertexWork;

extern DeadsefVertexWork* D_801B4314;
extern DeadsefParticleTransform* D_801B4318;
extern SVECTOR D_801B4454[2428][4];
extern SVECTOR D_801C73D4[2428];
extern s16 D_801CBFB4[2428];
extern DeadsefParticleTiming D_801CD2AC[2428];

extern MATRIX D_801B4384;
extern MATRIX D_801B43A4;
extern DeadsefTransform* D_801B43C4;
extern SVECTOR D_801B444C;
extern s16 D_801CF89C[2];
extern Choco0Data g_BattleEffectSlots[];
extern ModelRenderDesc D_801B4374;
extern ModelRenderDesc D_801B43CC;
extern void* D_80163C74;

extern CVECTOR D_800F5B70;
extern u16 D_801513DC;
extern u8 D_800FAFDC;
s32 func_801B1FD0(s32* model, s32 index);
void func_801B2748(void);
void func_801B2C30(void);
void func_801B1014(void);
void func_801B384C(void);

static void func_801B0040(void) { func_801B384C(); }

// Draw displaced model polygons with per-face fades.
void* func_801B0060(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim, void* verts, void* offsets, void* fades) {
    // Set-once named constant locals: reload puts them
    // back as immediates. Their stores lengthen otLen's live range, so the
    // triangle loop's shift gets s8.
    s32 quadDepthCue = MODEL_DEPTH_CUE;
    s32 triSemiTrans = MODEL_SEMI_TRANS;
    s32 quadSemiTrans = MODEL_SEMI_TRANS;
    s32 i;
    s32 flag;
    s32 depth;
    s32 color;
    s32 count;
    s16 tpage;
    u8* modelVertices;
    u8* data;
    SVECTOR* vertex;
    SVECTOR* offset;
    s16* fade;

#ifdef PLATFORM_PSYZ
    // Set to 0: the original reads this stack word unset on one path.
    color = 0;
#endif
    i = 0;
    modelVertices = (u8*)(desc->model + 1);
    data = modelVertices + desc->model[0];
    vertex = *(SVECTOR**)verts;
    offset = *(SVECTOR**)offsets;
    fade = *(s16**)fades;
    count = *(s16*)data;
    data += 2;
    tpage = desc->tpage | (*(u16*)data & 0x19F);
    data += 2;
    {
        POLY_FT3* packet = prim;
        for (; i < count; i++) {
            ModelTexTri* face = (ModelTexTri*)data;
            // Set-once constant: hoisted out of the loop before the 0x24000000
            // pair, which then stays in the loop.
            s32 semiTrans = MODEL_SEMI_TRANS;
            D_801B42D8[0].vx = (u16)vertex[0].vx + (u16)offset->vx;
            D_801B42D8[0].vy = (u16)vertex[0].vy + (u16)offset->vy;
            D_801B42D8[0].vz = (u16)vertex[0].vz + (u16)offset->vz;
            D_801B42D8[1].vx = (u16)vertex[1].vx + (u16)offset->vx;
            D_801B42D8[1].vy = (u16)vertex[1].vy + (u16)offset->vy;
            D_801B42D8[1].vz = (u16)vertex[1].vz + (u16)offset->vz;
            D_801B42D8[2].vx = (u16)vertex[2].vx + (u16)offset->vx;
            D_801B42D8[2].vy = (u16)vertex[2].vy + (u16)offset->vy;
            D_801B42D8[2].vz = (u16)vertex[2].vz + (u16)offset->vz;
            gte_ldv3(&D_801B42D8[0], &D_801B42D8[1], &D_801B42D8[2]);
            gte_rtpt();
            vertex += 4;
            offset++;
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_avsz3();
#ifdef PLATFORM_PSYZ
                setlen(prim, 7);
#else
                ((POLY_FT3*)prim)->tag = 0x07000000;
                PSYZ_TAG_WORD(prim, 0x07000000);
#endif
                gte_stotz(&depth);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), (POLY_FT3*)prim);
                gte_stsxy3(&((POLY_FT3*)prim)->x0, &((POLY_FT3*)prim)->x1, &((POLY_FT3*)prim)->x2);
                *(s32*)&packet->u0 = face->uv0Clut;
                *(u16*)&packet->u1 = face->uv1;
                *(u16*)&packet->u2 = face->uv2;
                packet->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    s32 high;
                    s32 lower;
                    color = face->brightness;
                    high = color << 16;
                    lower = (color << 8) | 0x24000000;
                    color |= high | lower;
                    if (*fade) {
                        gte_ldrgb(&color);
                        gte_lddp((u16)*fade);
                        gte_dpcs();
                        gte_strgb(&((POLY_FT3*)prim)->r0);
                        setcode(packet, 0x24);
                    } else {
                        *(s32*)&packet->r0 = color;
                    }
                } else {
                    s32 high = color << 16;
                    s32 lower = (color << 8) | 0x24000000;
                    *(s32*)&packet->r0 = (high | lower) | color;
                }
                if (desc->flags & semiTrans) {
                    setSemiTrans(packet, 1);
                }
                packet++;
                prim = (u8*)prim + sizeof(POLY_FT3);
            }
            fade++;
            data += sizeof(*face);
        }
    }
    count = *(s16*)data;
    data += 4;
    {
        POLY_FT4* packet = prim;
        for (i = 0; i < count; i++) {
            ModelTexQuad* face = (ModelTexQuad*)data;
            D_801B42D8[0].vx = (u16)vertex[0].vx + (u16)offset->vx;
            D_801B42D8[0].vy = (u16)vertex[0].vy + (u16)offset->vy;
            D_801B42D8[0].vz = (u16)vertex[0].vz + (u16)offset->vz;
            D_801B42D8[1].vx = (u16)vertex[1].vx + (u16)offset->vx;
            D_801B42D8[1].vy = (u16)vertex[1].vy + (u16)offset->vy;
            D_801B42D8[1].vz = (u16)vertex[1].vz + (u16)offset->vz;
            D_801B42D8[2].vx = (u16)vertex[2].vx + (u16)offset->vx;
            D_801B42D8[2].vy = (u16)vertex[2].vy + (u16)offset->vy;
            D_801B42D8[2].vz = (u16)vertex[2].vz + (u16)offset->vz;
            gte_ldv3(&D_801B42D8[0], &D_801B42D8[1], &D_801B42D8[2]);
            gte_rtpt();
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_stsxy3(&((POLY_FT4*)prim)->x0, &((POLY_FT4*)prim)->x1, &((POLY_FT4*)prim)->x2);
                D_801B42D8[2].vx = (u16)vertex[3].vx + (u16)offset->vx;
                D_801B42D8[2].vy = (u16)vertex[3].vy + (u16)offset->vy;
                D_801B42D8[2].vz = (u16)vertex[3].vz + (u16)offset->vz;
                gte_ldv0(&D_801B42D8[2]);
                gte_rtps();
                gte_stsxy(&((POLY_FT4*)prim)->x3);
                gte_avsz4();
                gte_stotz(&depth);
#ifdef PLATFORM_PSYZ
                setlen(prim, 9);
#else
                ((POLY_FT4*)prim)->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
#endif
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), (POLY_FT4*)prim);
                *(s32*)&packet->u0 = face->uv0Clut;
                *(u16*)&packet->u1 = face->uv1;
                *(u16*)&packet->u2 = face->uv2;
                *(u16*)&packet->u3 = face->uv3;
                packet->tpage = tpage;
                if (desc->flags & quadDepthCue) {
                    s32 high;
                    s32 lower;
                    color = face->brightness;
                    high = color << 16;
                    lower = (color << 8) | 0x2C000000;
                    color |= high | lower;
                    if (*fade) {
                        gte_ldrgb(&color);
                        gte_lddp((u16)*fade);
                        gte_dpcs();
                        gte_strgb(&((POLY_FT4*)prim)->r0);
                        setcode(packet, 0x2C);
                    } else {
                        *(s32*)&packet->r0 = color;
                    }
                } else {
                    s32 high;
                    s32 lower;
                    color = (u8)desc->color;
                    high = color << 16;
                    lower = (color << 8) | 0x2C000000;
                    *(s32*)&packet->r0 = (high | lower) | color;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    setSemiTrans(packet, 1);
                }
                packet++;
                prim = (u8*)prim + sizeof(POLY_FT4);
            }
            vertex += 4;
            offset++;
            fade++;
            data += sizeof(*face);
        }
    }
    count = *(s16*)data;
    data += 4;
    {
        POLY_G3* packet = prim;
        for (i = 0; i < count; i++) {
            ModelColorTri* face = (ModelColorTri*)data;
            D_801B42D8[0].vx = (u16)vertex[0].vx + (u16)offset->vx;
            D_801B42D8[0].vy = (u16)vertex[0].vy + (u16)offset->vy;
            D_801B42D8[0].vz = (u16)vertex[0].vz + (u16)offset->vz;
            D_801B42D8[1].vx = (u16)vertex[1].vx + (u16)offset->vx;
            D_801B42D8[1].vy = (u16)vertex[1].vy + (u16)offset->vy;
            D_801B42D8[1].vz = (u16)vertex[1].vz + (u16)offset->vz;
            D_801B42D8[2].vx = (u16)vertex[2].vx + (u16)offset->vx;
            D_801B42D8[2].vy = (u16)vertex[2].vy + (u16)offset->vy;
            D_801B42D8[2].vz = (u16)vertex[2].vz + (u16)offset->vz;
            gte_ldv3(&D_801B42D8[0], &D_801B42D8[1], &D_801B42D8[2]);
            gte_rtpt();
            vertex += 4;
            offset++;
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_avsz3();
#ifdef PLATFORM_PSYZ
                setlen(prim, 6);
#else
                ((POLY_G3*)prim)->tag = 0x06000000;
                PSYZ_TAG_WORD(prim, 0x06000000);
#endif
                gte_stotz(&depth);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), (POLY_G3*)prim);
                gte_stsxy3(&((POLY_G3*)prim)->x0, &((POLY_G3*)prim)->x1, &((POLY_G3*)prim)->x2);
                if (*fade) {
                    gte_ldrgb3(&face->color[0], &face->color[1], &face->color[2]);
                    gte_lddp((u16)*fade);
                    gte_dpct();
                    gte_strgb3(&((POLY_G3*)prim)->r0, &((POLY_G3*)prim)->r1, &((POLY_G3*)prim)->r2);
                    setcode(packet, 0x30);
                } else {
                    *(s32*)&packet->r0 = face->color[0];
                    *(s32*)&packet->r1 = face->color[1];
                    *(s32*)&packet->r2 = face->color[2];
                }
                if (desc->flags & triSemiTrans) {
                    setSemiTrans(packet, 1);
                }
                packet++;
                prim = (u8*)prim + sizeof(POLY_G3);
            }
            fade++;
            data += sizeof(*face);
        }
    }
    count = *(s16*)data;
    data += 4;
    {
        POLY_G4* packet = prim;
        for (i = 0; i < count; i++) {
            ModelColorQuad* face = (ModelColorQuad*)data;
            D_801B42D8[0].vx = (u16)vertex[0].vx + (u16)offset->vx;
            D_801B42D8[0].vy = (u16)vertex[0].vy + (u16)offset->vy;
            D_801B42D8[0].vz = (u16)vertex[0].vz + (u16)offset->vz;
            D_801B42D8[1].vx = (u16)vertex[1].vx + (u16)offset->vx;
            D_801B42D8[1].vy = (u16)vertex[1].vy + (u16)offset->vy;
            D_801B42D8[1].vz = (u16)vertex[1].vz + (u16)offset->vz;
            D_801B42D8[2].vx = (u16)vertex[2].vx + (u16)offset->vx;
            D_801B42D8[2].vy = (u16)vertex[2].vy + (u16)offset->vy;
            D_801B42D8[2].vz = (u16)vertex[2].vz + (u16)offset->vz;
            gte_ldv3(&D_801B42D8[0], &D_801B42D8[1], &D_801B42D8[2]);
            gte_rtpt();
            gte_stflg(&flag);
            if (!(flag & 0x60000)) {
                gte_stsxy3(&((POLY_G4*)prim)->x0, &((POLY_G4*)prim)->x1, &((POLY_G4*)prim)->x2);
                D_801B42D8[2].vx = (u16)vertex[3].vx + (u16)offset->vx;
                D_801B42D8[2].vy = (u16)vertex[3].vy + (u16)offset->vy;
                D_801B42D8[2].vz = (u16)vertex[3].vz + (u16)offset->vz;
                gte_ldv0(&D_801B42D8[2]);
                gte_rtps();
                gte_stsxy(&((POLY_G4*)prim)->x3);
                gte_avsz4();
                gte_stotz(&depth);
#ifdef PLATFORM_PSYZ
                setlen(prim, 8);
#else
                ((POLY_G4*)prim)->tag = 0x08000000;
                PSYZ_TAG_WORD(prim, 0x08000000);
#endif
                addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), (POLY_G4*)prim);
                if (*fade) {
                    gte_ldrgb3(&face->color[0], &face->color[1], &face->color[2]);
                    gte_lddp((u16)*fade);
                    gte_dpct();
                    gte_strgb3(&((POLY_G4*)prim)->r0, &((POLY_G4*)prim)->r1, &((POLY_G4*)prim)->r2);
                    gte_ldrgb(&face->color[3]);
                    gte_lddp((u16)*fade);
                    gte_dpcs();
                    gte_strgb(&((POLY_G4*)prim)->r3);
                    setcode(packet, 0x38);
                } else {
                    *(s32*)&packet->r0 = face->color[0];
                    *(s32*)&packet->r1 = face->color[1];
                    *(s32*)&packet->r2 = face->color[2];
                    *(s32*)&packet->r3 = face->color[3];
                }
                if (desc->flags & quadSemiTrans) {
                    setSemiTrans(packet, 1);
                }
                packet++;
                prim = (u8*)prim + sizeof(POLY_G4);
            }
            vertex += 4;
            offset++;
            fade++;
            data += sizeof(*face);
        }
    }
    *(SVECTOR**)verts = vertex;
    *(SVECTOR**)offsets = offset;
    *(s16**)fades = fade;
    return prim;
}

static s32 func_801B0DE4(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801CF89C[-word - 1];
    }
    return word;
}

static s32 func_801B0E20(s32 value, s32 ease) {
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

static void func_801B0F18(s32 actor, s32 bone, MATRIX* matrix, SVECTOR* pos) {
    MATRIX inverse;

    if (bone != -1) {
        BattleGetPartPosition(actor, bone, pos);
    } else {
        pos->vx = g_BattleModels[actor].rootTrans.vx;
        pos->vy = g_BattleModels[actor].rootTrans.vy;
        pos->vz = g_BattleModels[actor].rootTrans.vz;
    }
    pos->vx -= matrix->t[0];
    pos->vy -= matrix->t[1];
    pos->vz -= matrix->t[2];
    TransposeMatrix(matrix, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

void func_801B1014(void) {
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
            D_801B43E0.ActorIndex = -1;
            D_801B440C.ActorIndex = -1;
            D_801B43E0.FramesLeft = 0;
            D_801B440C.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801B43E0.FramesLeft == 0 || D_801B440C.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801B4438 = &D_801B43E0;
                D_801B443C = &D_801B440C;
            } else {
                D_801B4438 = &D_801B440C;
                D_801B443C = &D_801B43E0;
            }
            D_801B4438->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801B4438->Opcode) {
            case CAM_OP_SET_POS:
                D_801B4438->Pos.vx = *effect->u.camera.Script++;
                D_801B4438->Pos.vy = *effect->u.camera.Script++;
                D_801B4438->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801B4438->FramesLeft = func_801B0DE4(&effect->u.camera.Script);
                D_801B4438->Step.vx = (*effect->u.camera.Script++ - D_801B4438->Pos.vx) / D_801B4438->FramesLeft;
                D_801B4438->Step.vy = (*effect->u.camera.Script++ - D_801B4438->Pos.vy) / D_801B4438->FramesLeft;
                D_801B4438->Step.vz = (*effect->u.camera.Script++ - D_801B4438->Pos.vz) / D_801B4438->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801B443C->Pos.vx - D_801B4438->Pos.vx;
                delta->vy = D_801B443C->Pos.vy - D_801B4438->Pos.vy;
                delta->vz = D_801B443C->Pos.vz - D_801B4438->Pos.vz;
                D_801B4438->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801B4438->StartPos = D_801B4438->Pos;
                D_801B4438->FramesLeft = func_801B0DE4(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801B4438->Step.vx = (delta->vx - D_801B4438->Pos.vx) / D_801B4438->FramesLeft;
                D_801B4438->Step.vy = (delta->vy - D_801B4438->Pos.vy) / D_801B4438->FramesLeft;
                D_801B4438->Step.vz = (delta->vz - D_801B4438->Pos.vz) / D_801B4438->FramesLeft;
                if (D_801B443C->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801B443C->Pos.vx + D_801B443C->Step.vx * D_801B4438->FramesLeft;
                    otherEnd->vy = D_801B443C->Pos.vy + D_801B443C->Step.vy * D_801B4438->FramesLeft;
                    otherEnd->vz = D_801B443C->Pos.vz + D_801B443C->Step.vz * D_801B4438->FramesLeft;
                } else {
                    otherEnd->vx = D_801B443C->Pos.vx;
                    otherEnd->vy = D_801B443C->Pos.vy;
                    otherEnd->vz = D_801B443C->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801B4438->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801B4438->u.dolly.Distance) /
                    D_801B4438->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801B4438->FramesLeft = func_801B0DE4(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801B4438->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801B4438->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801B4438->Pos.vz;
                D_801B4438->StartPos.vx = ((delta->vx - D_801B4438->Step.vx * D_801B4438->FramesLeft) * 2) /
                                          (D_801B4438->FramesLeft * D_801B4438->FramesLeft);
                D_801B4438->StartPos.vy = ((delta->vy - D_801B4438->Step.vy * D_801B4438->FramesLeft) * 2) /
                                          (D_801B4438->FramesLeft * D_801B4438->FramesLeft);
                D_801B4438->StartPos.vz = ((delta->vz - D_801B4438->Step.vz * D_801B4438->FramesLeft) * 2) /
                                          (D_801B4438->FramesLeft * D_801B4438->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801B4438->FramesLeft = func_801B0DE4(&effect->u.camera.Script);
                D_801B4438->Curve = *effect->u.camera.Script++;
                D_801B4438->u.ease.Progress = 0;
                D_801B4438->StartPos.vx = D_801B4438->Pos.vx;
                D_801B4438->StartPos.vy = D_801B4438->Pos.vy;
                D_801B4438->StartPos.vz = D_801B4438->Pos.vz;
                D_801B4438->u.ease.ProgressStep = 0x1000 / D_801B4438->FramesLeft;
                D_801B4438->Step.vx = *effect->u.camera.Script++ - D_801B4438->Pos.vx;
                D_801B4438->Step.vy = *effect->u.camera.Script++ - D_801B4438->Pos.vy;
                D_801B4438->Step.vz = *effect->u.camera.Script++ - D_801B4438->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801B4438->ActorIndex = *effect->u.camera.Script++;
                if (D_801B4438->ActorIndex == 0) {
                    D_801B4438->ActorIndex = effect->Scale;
                }
                D_801B4438->PartIndex = *effect->u.camera.Script++;
                func_801B0F18(D_801B4438->ActorIndex, D_801B4438->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801B4438->Pos.vx -= delta->vx;
                D_801B4438->Pos.vy -= delta->vy;
                D_801B4438->Pos.vz -= delta->vz;
                break;
            case CAM_OP_DETACH:
                func_801B0F18(D_801B4438->ActorIndex, D_801B4438->PartIndex, effect->u.camera.SceneMatrix, delta);
                D_801B4438->Pos.vx += delta->vx;
                D_801B4438->Pos.vy += delta->vy;
                D_801B4438->Pos.vz += delta->vz;
                D_801B4438->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801B4438->FramesLeft = func_801B0DE4(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801B4438 = &D_801B43E0;
        D_801B443C = &D_801B440C;
        for (i = 0; i < 2; i++) {
            switch (D_801B4438->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801B4438->Step.vx += D_801B4438->StartPos.vx;
                D_801B4438->Step.vy += D_801B4438->StartPos.vy;
                D_801B4438->Step.vz += D_801B4438->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801B4438->Pos.vx += D_801B4438->Step.vx;
                D_801B4438->Pos.vy += D_801B4438->Step.vy;
                D_801B4438->Pos.vz += D_801B4438->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801B4438->StartPos.vx += D_801B4438->Step.vx;
                D_801B4438->StartPos.vy += D_801B4438->Step.vy;
                D_801B4438->StartPos.vz += D_801B4438->Step.vz;
                D_801B4438->u.dolly.Distance += D_801B4438->u.dolly.DistanceStep;
                worldPos->vx = D_801B443C->Pos.vx - D_801B4438->StartPos.vx;
                worldPos->vy = D_801B443C->Pos.vy - D_801B4438->StartPos.vy;
                worldPos->vz = D_801B443C->Pos.vz - D_801B4438->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801B4438->Pos.vx = D_801B443C->Pos.vx - ((delta->vx * D_801B4438->u.dolly.Distance) >> 12);
                D_801B4438->Pos.vy = D_801B443C->Pos.vy - ((delta->vy * D_801B4438->u.dolly.Distance) >> 12);
                D_801B4438->Pos.vz = D_801B443C->Pos.vz - ((delta->vz * D_801B4438->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801B4438->u.ease.Progress += D_801B4438->u.ease.ProgressStep;
                t = func_801B0E20(t, D_801B4438->Curve);
                D_801B4438->Pos.vx = D_801B4438->StartPos.vx + ((D_801B4438->Step.vx * t) >> 12);
                D_801B4438->Pos.vy = D_801B4438->StartPos.vy + ((D_801B4438->Step.vy * t) >> 12);
                D_801B4438->Pos.vz = D_801B4438->StartPos.vz + ((D_801B4438->Step.vz * t) >> 12);
                break;
            }
            D_801B4438->FramesLeft--;
            D_801B4438 = &D_801B440C;
            D_801B443C = &D_801B43E0;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801B43E0.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801B43E0.ActorIndex == -1) {
                RotTrans(&D_801B43E0.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                func_801B0F18(D_801B43E0.ActorIndex, D_801B43E0.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801B43E0.Pos.vx;
                delta->vy += D_801B43E0.Pos.vy;
                delta->vz += D_801B43E0.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            }
        }
        if (D_801B440C.Opcode != 9) {
            if (D_801B440C.ActorIndex == -1) {
                RotTrans(&D_801B440C.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                func_801B0F18(D_801B440C.ActorIndex, D_801B440C.PartIndex, effect->u.camera.SceneMatrix, delta);
                delta->vx += D_801B440C.Pos.vx;
                delta->vy += D_801B440C.Pos.vy;
                delta->vz += D_801B440C.Pos.vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
                RotTrans(delta, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            }
        }
    } else {
        if (D_801B43E0.Opcode != 9) {
            g_BattleCameraPos = D_801B43E0.Pos;
        }
        if (D_801B440C.Opcode != 9) {
            g_BattleCameraTarget = D_801B440C.Pos;
        }
    }
}

static void func_801B1F6C(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1014)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

s32 func_801B1FD0(s32* model, s32 index) {
    u8* vertexBase;
    s16* primitive;
    s32 j;
    s32 count;
    s32 i;
    VECTOR* vertices;

    vertexBase = (u8*)(model + 1);
    primitive = (s16*)(vertexBase + *model);
    count = *primitive;
    primitive += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            s32 offset = primitive[j];
            RotTrans((SVECTOR*)(vertexBase + offset), &D_801B4314->Vertices[j], &D_801B4314->Flag);
        }
        D_801C73D4[index].vx =
            (D_801B4314->Vertices[0].vx + D_801B4314->Vertices[1].vx + D_801B4314->Vertices[2].vx) / 3;
        D_801C73D4[index].vy =
            (D_801B4314->Vertices[0].vy + D_801B4314->Vertices[1].vy + D_801B4314->Vertices[2].vy) / 3;
        D_801C73D4[index].vz =
            (D_801B4314->Vertices[0].vz + D_801B4314->Vertices[1].vz + D_801B4314->Vertices[2].vz) / 3;
        vertices = D_801B4314->Vertices;
        for (j = 0; j < 3; j++) {
            D_801B4454[index][j].vx = (u16)vertices[j].vx - (u16)D_801C73D4[index].vx;
            D_801B4454[index][j].vy = (u16)vertices[j].vy - (u16)D_801C73D4[index].vy;
            D_801B4454[index][j].vz = (u16)vertices[j].vz - (u16)D_801C73D4[index].vz;
        }
        primitive += 8;
        index++;
    }
    count = *primitive;
    primitive += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            s32 offset = primitive[j];
            RotTrans((SVECTOR*)(vertexBase + offset), &D_801B4314->Vertices[j], &D_801B4314->Flag);
        }
        D_801C73D4[index].vx = (D_801B4314->Vertices[0].vx + D_801B4314->Vertices[1].vx + D_801B4314->Vertices[2].vx +
                                D_801B4314->Vertices[3].vx) /
                               4;
        D_801C73D4[index].vy = (D_801B4314->Vertices[0].vy + D_801B4314->Vertices[1].vy + D_801B4314->Vertices[2].vy +
                                D_801B4314->Vertices[3].vy) /
                               4;
        D_801C73D4[index].vz = (D_801B4314->Vertices[0].vz + D_801B4314->Vertices[1].vz + D_801B4314->Vertices[2].vz +
                                D_801B4314->Vertices[3].vz) /
                               4;
        vertices = D_801B4314->Vertices;
        for (j = 0; j < 4; j++) {
            D_801B4454[index][j].vx = (u16)vertices[j].vx - (u16)D_801C73D4[index].vx;
            D_801B4454[index][j].vy = (u16)vertices[j].vy - (u16)D_801C73D4[index].vy;
            D_801B4454[index][j].vz = (u16)vertices[j].vz - (u16)D_801C73D4[index].vz;
        }
        primitive += 10;
        index++;
    }
    count = *primitive;
    primitive += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            s32 offset = primitive[j];
            RotTrans((SVECTOR*)(vertexBase + offset), &D_801B4314->Vertices[j], &D_801B4314->Flag);
        }
        D_801C73D4[index].vx =
            (D_801B4314->Vertices[0].vx + D_801B4314->Vertices[1].vx + D_801B4314->Vertices[2].vx) / 3;
        D_801C73D4[index].vy =
            (D_801B4314->Vertices[0].vy + D_801B4314->Vertices[1].vy + D_801B4314->Vertices[2].vy) / 3;
        D_801C73D4[index].vz =
            (D_801B4314->Vertices[0].vz + D_801B4314->Vertices[1].vz + D_801B4314->Vertices[2].vz) / 3;
        vertices = D_801B4314->Vertices;
        for (j = 0; j < 3; j++) {
            D_801B4454[index][j].vx = (u16)vertices[j].vx - (u16)D_801C73D4[index].vx;
            D_801B4454[index][j].vy = (u16)vertices[j].vy - (u16)D_801C73D4[index].vy;
            D_801B4454[index][j].vz = (u16)vertices[j].vz - (u16)D_801C73D4[index].vz;
        }
        primitive += 10;
        index++;
    }
    count = *primitive;
    primitive += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            s32 offset = primitive[j];
            RotTrans((SVECTOR*)(vertexBase + offset), &D_801B4314->Vertices[j], &D_801B4314->Flag);
        }
        D_801C73D4[index].vx = (D_801B4314->Vertices[0].vx + D_801B4314->Vertices[1].vx + D_801B4314->Vertices[2].vx +
                                D_801B4314->Vertices[3].vx) /
                               4;
        D_801C73D4[index].vy = (D_801B4314->Vertices[0].vy + D_801B4314->Vertices[1].vy + D_801B4314->Vertices[2].vy +
                                D_801B4314->Vertices[3].vy) /
                               4;
        D_801C73D4[index].vz = (D_801B4314->Vertices[0].vz + D_801B4314->Vertices[1].vz + D_801B4314->Vertices[2].vz +
                                D_801B4314->Vertices[3].vz) /
                               4;
        vertices = D_801B4314->Vertices;
        for (j = 0; j < 4; j++) {
            D_801B4454[index][j].vx = (u16)vertices[j].vx - (u16)D_801C73D4[index].vx;
            D_801B4454[index][j].vy = (u16)vertices[j].vy - (u16)D_801C73D4[index].vy;
            D_801B4454[index][j].vz = (u16)vertices[j].vz - (u16)D_801C73D4[index].vz;
        }
        primitive += 12;
        index++;
    }
    return index;
}

void func_801B2748(void) {
    MATRIX matrix;
    BattleModel* model;
    s32 accum;
    s32 i;
    s32 value;
    s32 jitter;
    s32 positionIndex;
    s32 outputIndex;
    s32 radial;
    s16* clear;

    model = &g_BattleModels[4];
    accum = 0;
    for (i = 0; i < model->numBones; i++) {
        if (model->boneModels[i]) {
            BattleComputeRelativeMatrix(&g_BattleWorldView, &model->boneTransforms[i], &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            accum = func_801B1FD0(model->boneModels[i], accum);
        }
    }
    i = 0;
    outputIndex = 0;
    positionIndex = 0;
    clear = D_801CBFB4;
    for (; i < 0x97C; i++, outputIndex++, positionIndex++) {
        value = (rand() % 200) + 0xE74;
        radial = D_801C73D4[positionIndex].vz + value;
        D_801CD2AC[outputIndex].StartFrame = (radial * 0x1C2) / 3700;
        jitter = rand();
        D_801CD2AC[outputIndex].Velocity = ((jitter / 5) * 5) - jitter;
        *clear++ = 0;
    }
}

void func_801B2908(s32 frame) {
    s32 i;
    s32 j;
    s32 age;
    s16 velocity;
    u16 depth;

    D_801B4318->Rot.vz = D_801B4318->Rot.vx = D_801B4318->Rot.vy = 0;
    RotMatrixYXZ(&D_801B4318->Rot, &D_801B4318->Matrix);
    D_801B4318->Scale.vz = D_801B4318->Scale.vx = D_801B4318->Scale.vy = 0x1000;
    ScaleMatrix(&D_801B4318->Matrix, &D_801B4318->Scale);
    for (i = 0; i < 2428; i++) {
        age = frame - D_801CD2AC[i].StartFrame;
        if (age >= 0) {
            if (age < 40) {
                velocity = ((D_801CD2AC[i].Velocity * 15) >> 4) - 5;
                D_801CD2AC[i].Velocity = velocity;
                depth = D_801C73D4[i].vz;
                depth += velocity;
                D_801C73D4[i].vz = depth;
                D_801B4318->Rot.vx = (u16)D_801C73D4[i].vx - (u16)D_801B4444.vx;
                D_801B4318->Rot.vy = (u16)D_801C73D4[i].vy - (u16)D_801B4444.vy;
                ApplyMatrixSV(&D_801B4318->Matrix, &D_801B4318->Rot, &D_801B4318->Rot);
                D_801C73D4[i].vx = (u16)D_801B4318->Rot.vx + (u16)D_801B4444.vx;
                D_801C73D4[i].vy = (u16)D_801B4318->Rot.vy + (u16)D_801B4444.vy;
                for (j = 0; j < 4; j++) {
                    D_801B4454[i][j].vx = (D_801B4454[i][j].vx * 15) >> 4;
                    D_801B4454[i][j].vy = (D_801B4454[i][j].vy * 15) >> 4;
                }
                D_801B4454[i][0].vz += 20;
                D_801B4454[i][2].vz -= 20;
                D_801CBFB4[i] = (age << 12) / 40;
            } else {
                age -= 40;
                if (age < 20) {
                    D_801C73D4[i].vz -= 500;
                } else if (age == 20) {
                    for (j = 0; j < 4; j++) {
                        D_801B4454[i][j].vx = D_801B4454[i][j].vy = D_801B4454[i][j].vz = 0;
                    }
                }
            }
        }
    }
}

void func_801B2C30(void) {
    void* vertices;
    void* data;
    void* packets;
    Choco0Data* effect;
    s16 frame;
    s32 i;
    DeadsefTable* table;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        func_801B2908(effect->AnimationFrame);
    }
    vertices = D_801B4454;
    data = D_801C73D4;
    packets = D_801CBFB4;
    CompMatrix(&g_BattleWorldView.m, &D_801B431C, D_801B434C);
    i = 0;
    SetRotMatrix(D_801B434C);
    SetTransMatrix(D_801B434C);
    SetFarColor(0xFF, 0xFF, 0xFF);
    table = &D_80154754;
    for (; i < table->count; i++) {
        D_801B433C.model = table->models[i];
        if (D_801B433C.model) {
            D_80163C74 = func_801B0060(&D_801B433C, g_cDb->unk70, 0xC, D_80163C74, &vertices, &data, &packets);
        }
    }
    if (D_80062D98 == 0) {
        s32* timer = &D_801B431C.t[2];
        s16* stamp = &D_801B444C.vz;
        *timer -= 0x1E;
        *stamp -= 0x1E;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1FE) {
            effect->StartFrame = -1;
        }
    }
}

void BattleFixedPointRampReconfigure(s16 divisor);
void func_800D5138(s16 divisor);
extern s16 D_801B4350[];

void func_801B2DFC(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            effect->StartFrame = 0;
        }
        if (effect->AnimationFrame == D_801B4350[effect->StartFrame]) {
            func_800D5138(2);
        }
        if (effect->AnimationFrame == D_801B4350[effect->StartFrame] + 2) {
            BattleFixedPointRampReconfigure(6);
            effect->StartFrame = (u16)effect->StartFrame + 1;
            if (D_801B4350[effect->StartFrame] == -1) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2EFC(s32 color) {
    SetFarColor(0, 0, 0);
    D_801B4374.color = color;
    D_80163C74 = func_800D29D4(&D_801B4374, &g_cDb->unk70[2], 0, D_80163C74);
}

void func_801B2F64(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    s32 frame;
    s32 color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        color = 0x1000 - ((frame << 0xC) / 20);
    } else {
        color = 0;
        frame -= 0x14;
        if (frame >= 5) {
            frame -= 5;
            if (frame < 0x14) {
                color = (frame << 0xC) / 20;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }

    BattleSetMatrixPosition(&D_801B444C, 0, &D_801B4384);
    RotMatrixYXZ(&effect->u.velocity, &D_801B43C4->matrix);
    matrix = &D_801B43C4->matrix;
    D_801B43C4->matrix.t[2] = 0;
    D_801B43C4->matrix.t[1] = 0;
    D_801B43C4->matrix.t[0] = 0;
    CompMatrix(&D_801B4384, matrix, matrix);
    D_801B43A4.m[0][0] = (u16)effect->Scale;
    D_801B43A4.t[1] = effect->unk16;
    CompMatrix(&D_801B43C4->matrix, &D_801B43A4, &D_801B43C4->matrix);
    SetRotMatrix(&D_801B43C4->matrix);
    SetTransMatrix(&D_801B43C4->matrix);
    func_801B2EFC(color);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2F64(void);
extern s32 D_801B43C8;
extern s32 D_801B4440;

void func_801B3108(void) {
    Choco0Data* effect;
    Choco0Data* dust;
    s16 frame;
    s32 jitter;
    s32 velocityBase;
    s32 velocityZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        D_801B43C8 += 0xA0;
        if (D_801B43C8 >= 0x100) {
            do {
                dust = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F64)];
                dust->u.velocity.vx = 0;
                dust->u.velocity.vy = 0;
                jitter = rand();
                velocityBase = D_801B4440 + 0x400;
                velocityZ = velocityBase + (jitter & 0x7FF);
                D_801B4440 = velocityZ;
                dust->u.velocity.vz = velocityZ;
                dust->Scale = (rand() % 0x400) + 0x400;
                dust->unk16 = -((rand() % 200) + 100);
                D_801B43C8 -= 0x100;
            } while (D_801B43C8 >= 0x100);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x8C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3274(void) {
    s32 unused[4]; // The original frame reserves an unused sixteen-byte local.
    Choco0Data* effect;
    s32 phase;
    s32 ease;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 2) {
        scale = (s32)(effect->Scale * func_801B0E20(effect->AnimationFrame << 0xB, 0x1FF)) >> 0xC;
    } else if ((phase = effect->AnimationFrame - 2) < 2) {
        phase <<= 0xC;
        phase >>= 1;
        ease = func_801B0E20(phase, -0x1FF);
        scale = effect->Scale + ((-effect->Scale * ease) >> 0xC);
    } else {
        effect->StartFrame = -1;
        return;
    }
    BattleSetBillboardMatrix(&effect->Pos, (s16)scale, 0);
    D_80163C74 = func_800D29D4(&D_801B43CC, &g_cDb->unk70[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B338C(void) {
    Choco0Data* effect;
    Choco0Data* cursorSlot;
    s16 frame;

    cursorSlot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        D_801B43DC += 0x80;
        if (D_801B43DC >= 0x100) {
            do {
                effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B3274)];
                effect->Pos.vx = (rand() % 1600) + (s16)(D_801B4444.vx - 0x320);
                effect->Pos.vy = (rand() % 1600) + (s16)(D_801B4444.vy - 0x320);
                effect->Pos.vz = (rand() % 1600) + (s16)(D_801B4444.vz - 0x320);
                effect->Scale = rand() % 2048;
                D_801B43DC -= 0x100;
            } while (D_801B43DC >= 0x100);
        }
        frame = (u16)cursorSlot->AnimationFrame + 1;
        cursorSlot->AnimationFrame = frame;
        if (frame >= 0x8C) {
            cursorSlot->StartFrame = -1;
        }
    }
}

void* func_800C4FC8(s32 r, s32 g, s32 b);
extern s16 g_BattleDetachedCursor;
extern Choco0Data g_BattleDetachedSlots[];

void func_801B3568(void) {
    Choco0Data* slot;
    s32 brightness;

    slot = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    if (slot->AnimationFrame < 60) {
        brightness = (((slot->AnimationFrame << 12) / 60) * 0xFF) >> 12;
    } else {
        brightness = 0xFF;
    }
    D_80163C74 = func_800C4FC8(brightness, brightness, brightness);
    if (D_80062D98 == 0) {
        slot->AnimationFrame++;
    }
}

void func_801B361C(void) {
    Choco0Data* effect;
    s32 frame;
    s32 i;
    u32 brightness;
    s32 phase;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 200) {
            if (frame == 0) {
                u16* battleFlags;

                D_800F5B70.r = 0;
                D_800F5B70.g = 0;
                D_800F5B70.b = 0;
                BattleFixedPointRampUpdateInit(0x400, 10);
                battleFlags = &D_801513DC;
                *battleFlags |= 2;
                BattleEffectRegister(func_801B2DFC);
                g_BattleModels[4].colorR = 0xFF;
                g_BattleModels[4].colorG = 0xFF;
                g_BattleModels[4].colorB = 0xFF;
                g_BattleModels[4].blendAlpha = 0;
            }
            if (frame == 60) {
                BattleEffectRegister(func_801B3108);
                BattleEffectRegister(func_801B338C);
            }
            if (frame == 199) {
                u8* flags;
                u16* battleFlags;
                u8 modelFlagValue;
                u16 battleFlagValue;

                func_801B2748();
                flags = &g_BattleModels[4].specialFlags;
                battleFlags = &D_801513DC;
                modelFlagValue = *flags;
                battleFlagValue = *battleFlags;
                *flags = modelFlagValue | 2;
                *battleFlags = battleFlagValue & 0xFFFD;
            }
            phase = frame << 12;
            brightness = rsin(((frame << 13) + phase) / 200 + 0xC00) + 0x1000;
            g_BattleModels[4].blendAlpha = (brightness + (brightness >> 31)) >> 2;
        } else {
            frame -= 200;
            i = 0;
            if (frame < 510) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B2C30);
                }
                if (frame == 450) {
                    BattleDetachedRegister(func_801B3568);
                }
            } else {
                u8* flags;
                u8* playerFlags;

                flags = &g_BattleModels[4].specialFlags;
                *flags = (*flags & 0xFD) | 4;
                playerFlags = flags - 4 * sizeof(BattleModel);
                do {
                    i++;
                    *playerFlags = (*playerFlags & 0xFD) | 4;
                    playerFlags += sizeof(BattleModel);
                } while (i < 3);
                D_800FAFDC = 0;
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B384C(void) {
    s32 i;
    SVECTOR* pos;

    pos = &D_801B4444;
    BattleGetPartPosition(4, g_BattleModels[4].boneIndices[0], pos);
    D_801B444C.vx = pos->vx;
    D_801B444C.vy = pos->vy;
    D_801B42B8.t[0] = pos->vx;
    D_801B42B8.t[1] = pos->vy;
    D_801B444C.vz = pos->vz;
    D_801B42B8.t[2] = pos->vz;
    BattleEffectRegister(func_801B361C);
    for (i = 0; i < 3; i++) {
        g_BattleModels[i].specialFlags |= 2;
    }
    func_801B1F6C(D_801B42DC, &D_801B42B8, 0);
    D_800FAFDC = 1;
    BattleAkaoCommand(0x21, 0x40, 0x2DA, 0x2DB);
}
