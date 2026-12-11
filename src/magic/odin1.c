//! PSYQ=3.3 CC1=2.6.3

// Preserve the original volatile pause-byte reads.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>
#include <psxsdk/inline_o.h>

typedef struct {
    /* 0x00 */ DVECTOR screen;
    /* 0x04 */ s32 depth;
    /* 0x08 */ s32 perspective;
    /* 0x0C */ s32 flag;
    /* 0x10 */ s32 scale;
} OdinSpriteProjection;
extern OdinSpriteProjection* D_801F254C;

typedef struct {
    /* 0x00 */ DVECTOR first;
    /* 0x04 */ DVECTOR second;
    /* 0x08 */ s32 depth;
    /* 0x0C */ s32 perspective;
    /* 0x10 */ s32 flag;
    /* 0x14 */ s32 scale;
} OdinTrailProjection;
extern OdinTrailProjection* D_801F2550;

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
typedef struct {
    POLY_G3 poly;
    DR_MODE before;
    DR_MODE after;
} OdinColorTriPacket;
typedef struct {
    POLY_G4 poly;
    DR_MODE before;
    DR_MODE after;
} OdinColorQuadPacket;

typedef struct {
    /* 0x00 */ SVECTOR input;
    /* 0x08 */ VECTOR output;
    /* 0x18 */ MATRIX matrix;
} OdinSpawnTransform;

extern OdinSpawnTransform* D_801F28A0;

typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ CVECTOR color1;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ CVECTOR color2;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
} OdinTrianglePrim;

typedef struct {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ s16 Angle;
} OdinSpawnEvent;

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
} Choco0Data;
extern Choco0Data g_BattleEffectSlots[];
typedef struct {
    s32 ByteSize;
    SVECTOR Vertices[1];
} AlexVertexBlock;
extern EffectModel D_801DD640;
extern SVECTOR D_801F2AE4;
extern SVECTOR* D_801F2AEC;
extern u_long D_801B67C8[];
extern s32 D_801F3574;
extern SVECTOR D_801DD618;
extern MATRIX D_801DD620;
extern AlexVertexBlock D_801D6BC8;
extern AlexVertexBlock D_801D819C;
extern SVECTOR D_801DAE94[];
extern SVECTOR D_801DB554[];
extern SVECTOR D_801F3578[];
extern SVECTOR D_801F3C38[];
extern s16 D_801F2554[];
extern s16 D_801F26A0[];
extern u8 D_800F8380;
extern SVECTOR D_801F2AF0[4];
extern s16 D_801F2B10[4];
extern s32 D_801F2B18;
extern s32 D_801F76FC;
typedef struct {
    /* 0x00 */ SVECTOR rotation;
    /* 0x08 */ VECTOR position;
    /* 0x18 */ MATRIX matrix;
    /* 0x38 */ s32 depth;
    /* 0x3C */ s32 perspective;
    /* 0x40 */ s32 flag;
} OdinTrailTransform;
extern OdinTrailTransform* D_801F2AE0;
extern MATRIX D_80153ECC;
extern ModelRenderDesc D_801F2A68;
extern ModelRenderDesc D_801F2A78;
extern MATRIX D_801F2A88;
extern MATRIX D_801F2AA8;
extern SVECTOR D_801F2AC8[2];
extern s32 D_801F2AD8;
extern s32 D_801F2ADC;
extern SVECTOR D_801F3534[2][2];

void func_801B51AC(void);
void func_801B3DC0(void);

typedef struct {
    /* 0x00 */ char pad00[12];
    /* 0x0C */ u_long* texture;
    /* 0x10 */ s16 mode;
} OdinTextureEvent;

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
} OdinCameraPath; // size:0x2C
extern OdinCameraPath D_801F2B1C;
extern OdinCameraPath D_801F2B48;
extern OdinCameraPath* D_801F2B74;
extern OdinCameraPath* D_801F2B78;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
void func_801B5D14(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 Amplitude;
    /* 0x06 */ s16 AttackFrames;
    /* 0x08 */ s16 HoldFrames;
    /* 0x0A */ s16 DecayFrames;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
} KnightsData;
extern MATRIX D_801F27F0;
extern MATRIX D_801F3554;
extern MATRIX D_801F2850;
extern SpriteRenderDesc D_801F2844;
extern u8 D_801DBDA0[];
extern MATRIX D_801F2880;
extern u16 D_801F287C;
extern MATRIX D_801F28B0;
extern u16 D_801F28AC;
extern s16 D_801F2970;
extern s16 D_801F2980;
extern s16 D_801F2988;
extern s16 D_801F2990;
extern s16 D_801F297A;
extern s16 D_801F7700[2];
extern ModelRenderDesc D_801F29A0;
extern s16 D_801F2960;
extern s16 D_801F296A;
extern void* D_80163C74;
extern ModelRenderDesc D_801F29B0;
extern s16 D_801F29C0;
extern s16 D_801F29C8;
extern s16 D_801F29D0;
extern MATRIX* D_801F29E0;
extern s16 D_80162084;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR velocity;
} OdinParticle; // size:0x14
typedef void (*OdinParticleCallback)(OdinParticle* particle);
extern OdinParticle* D_801F27EC;
extern OdinParticleCallback D_801F7714[500];
typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
} OdinPrim; // size:0x10
extern s16 D_801F2A30[];
extern u8 D_801F2A40[4];
extern u8 D_801F2A44[];
extern s32 D_801F2A60;
extern s32 D_801F2A64;
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u16 D_801F2A2C;
extern u8 D_801DBF28[];
typedef struct {
    /* 0x00 */ SVECTOR rotation;
    /* 0x08 */ s16 speed;
    /* 0x0A */ s16 countdown;
} OdinEmitter;
extern OdinEmitter D_801F2B80[15];
extern s32 D_801F2B7C;
typedef struct {
    /* 0x00 */ SVECTOR input;
    /* 0x08 */ MATRIX matrix;
} OdinEmitterTransform;
extern OdinEmitterTransform* D_801F2870;
void func_801B2EC0(void);
void func_801B65A0(s32 targetMask, s32 callbackArg);
void func_801B1758(void);
void func_801B3A24(OdinParticle* particle);

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B65A0(targetMask, callbackArg);
    return &D_801DD640;
}

static void func_801B0068(AlexVertexBlock* block, SVECTOR* base, SVECTOR* delta) {
    s32 count;
    SVECTOR* vertex;
    s32 i;

    count = block->ByteSize / 8;
    vertex = block->Vertices;
    for (i = 0; i < count; vertex++, base++, delta++, i++) {
        delta->vx = vertex->vx - base->vx;
        delta->vy = vertex->vy - base->vy;
        delta->vz = vertex->vz - base->vz;
    }
}

static void func_801B00F8(AlexVertexBlock* block, SVECTOR* base, SVECTOR* delta, s32 weight) {
    s32 count;
    SVECTOR* vertex;
    s32 i;

    count = block->ByteSize / 8;
    vertex = block->Vertices;
    weight = 0x1000 - weight;
    for (i = 0; i < count; vertex++, base++, delta++, i++) {
        vertex->vx = base->vx + ((delta->vx * weight) >> 12);
        vertex->vy = base->vy + ((delta->vy * weight) >> 12);
        vertex->vz = base->vz + ((delta->vz * weight) >> 12);
    }
}

void* func_801B01C0(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim) {
    s32 flag;
    s32 opz;
    s32 depth;
    u8* vertices;
    u8* entry;
    s32 count;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 i;
    u16 tpage;
    s16 color;
    void* coloredPrim;
    DR_MODE* mode;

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

                        color = brightness | (brightness << 8);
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

                        color = (brightness << 8) | brightness;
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
                        s32 brightness = (u8)desc->color;
                        color = brightness;
                        *(u32*)&poly->r0 = 0x2C000000 | brightness << 16 | brightness << 8 | brightness;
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
    coloredPrim = prim;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_G3* poly = coloredPrim;
        s32 depthShift;
        // Set-once address mask retained across the draw-mode calls.
        for (i = 0; i < count; i++) {
            u32 addressMask;
            depthShift = 14 - otLen;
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
                    ((POLY_G3*)coloredPrim)->tag = 0x06000000;
                    PSYZ_TAG_WORD(coloredPrim, 0x06000000);
                    gte_stotz(&depth);
                    gte_stsxy3(
                        &((POLY_G3*)coloredPrim)->x0, &((POLY_G3*)coloredPrim)->x1, &((POLY_G3*)coloredPrim)->x2);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorTri*)entry)->color[0], &((ModelColorTri*)entry)->color[1],
                                   &((ModelColorTri*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(
                            &((POLY_G3*)coloredPrim)->r0, &((POLY_G3*)coloredPrim)->r1, &((POLY_G3*)coloredPrim)->r2);
                        poly->code = 0x30;
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorTri*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorTri*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorTri*)entry)->color[2];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    {
                        mode = &((OdinColorTriPacket*)coloredPrim)->before;
                        SetDrawMode(mode, 0, 1, 0x20, NULL);
                        AddPrim(OT_ENTRY(ot, depth >> depthShift), mode);
#ifdef PLATFORM_PSYZ
                        // the PS1 links 24-bit addresses by hand through a table of
                        // words; a PSY-Z entry has 8 bytes and its tag is a pointer
                        addPrim(OT_ENTRY(ot, depth >> depthShift), coloredPrim);
#else
                        {
                            u_long** link = (u_long**)((depth >> depthShift) * sizeof(*ot) + (u_long)ot);
                            addressMask = 0xFFFFFF;
                            ((POLY_G3*)coloredPrim)->tag =
                                (((POLY_G3*)coloredPrim)->tag & 0xFF000000) | ((u32)*link & addressMask);
                            *link = (u_long*)(((u32)*link & 0xFF000000) | ((u32)coloredPrim & addressMask));
                        }
#endif
                        mode = &((OdinColorTriPacket*)coloredPrim)->after;
                        SetDrawMode(mode, 0, 1, 0x40, NULL);
                        AddPrim(OT_ENTRY(ot, depth >> depthShift), mode);
                    }
                    poly = (POLY_G3*)((u8*)poly + sizeof(OdinColorTriPacket));
                    coloredPrim = (OdinColorTriPacket*)coloredPrim + 1;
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
        POLY_G4* poly = coloredPrim;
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
                    gte_stsxy3(
                        &((POLY_G4*)coloredPrim)->x0, &((POLY_G4*)coloredPrim)->x1, &((POLY_G4*)coloredPrim)->x2);
                    gte_ldv0((SVECTOR*)(vertices + ((ModelColorQuad*)entry)->vertex[3]));
                    gte_rtps();
                    gte_stsxy(&((POLY_G4*)coloredPrim)->x3);
                    gte_avsz4();
                    gte_stotz(&depth);
                    ((POLY_G4*)coloredPrim)->tag = 0x08000000;
                    PSYZ_TAG_WORD(coloredPrim, 0x08000000);
                    if (desc->color != 0) {
                        gte_ldrgb3(&((ModelColorQuad*)entry)->color[0], &((ModelColorQuad*)entry)->color[1],
                                   &((ModelColorQuad*)entry)->color[2]);
                        gte_lddp((u16)desc->color);
                        gte_dpct();
                        gte_strgb3(
                            &((POLY_G4*)coloredPrim)->r0, &((POLY_G4*)coloredPrim)->r1, &((POLY_G4*)coloredPrim)->r2);
                        gte_ldrgb(&((ModelColorQuad*)entry)->color[3]);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&((POLY_G4*)coloredPrim)->r3);
                        poly->code = 0x38;
                    } else {
                        *(u32*)&poly->r0 = ((ModelColorQuad*)entry)->color[0];
                        *(u32*)&poly->r1 = ((ModelColorQuad*)entry)->color[1];
                        *(u32*)&poly->r2 = ((ModelColorQuad*)entry)->color[2];
                        *(u32*)&poly->r3 = ((ModelColorQuad*)entry)->color[3];
                    }
                    if (desc->flags & MODEL_SEMI_TRANS) {
                        poly->code |= 2;
                    }
                    {
                        mode = &((OdinColorQuadPacket*)coloredPrim)->before;
                        SetDrawMode(mode, 0, 1, 0x20, NULL);
                        AddPrim(OT_ENTRY(ot, depth >> (14 - otLen)), mode);
                        addPrim(OT_ENTRY(ot, depth >> (14 - otLen)), coloredPrim);
                        mode = &((OdinColorQuadPacket*)coloredPrim)->after;
                        SetDrawMode(mode, 0, 1, 0x40, NULL);
                        AddPrim(OT_ENTRY(ot, depth >> (14 - otLen)), mode);
                    }
                    poly = (POLY_G4*)((u8*)poly + sizeof(OdinColorQuadPacket));
                    coloredPrim = (OdinColorQuadPacket*)coloredPrim + 1;
                }
            }
            entry += sizeof(ModelColorQuad);
        }
    }
    return coloredPrim;
}

POLY_FT4* func_801B0E60(
    SVECTOR* position, s32 scale, SpriteRenderDesc* desc, u_long** ot, s32 otLen, POLY_FT4* buffer) {
    POLY_FT4* prim;
    u8* cursor;
    s32 i;
    u16 frameIndex;
    s32 count;
    s16 right;
    s16 bottom;
    s8 rightU;
    s8 bottomV;
    s32 workspace[5]; // Unused workspace accounts for the retail 0x48-byte stack frame.
    s32 depthShift;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 u;
    u8 v;

    gte_ldv0(position);
    gte_rtps();
    gte_stsxy(&D_801F254C->screen);
    gte_stdp(&D_801F254C->perspective);
    gte_stflg(&D_801F254C->flag);
    gte_stszotz(&D_801F254C->depth);
    if (!(D_801F254C->flag & 0x60000)) {
        D_801F254C->scale = (ReadGeomScreen() << 10) / D_801F254C->depth;
        prim = buffer;
        cursor = (u8*)desc->frames->frames;
        frameIndex = desc->frameIndex;
        for (i = 0; i < frameIndex; i++) {
            cursor += ((SpriteFrame*)cursor)->quadCount * sizeof(SpriteQuad) + 4;
        }
        count = ((SpriteFrame*)cursor)->quadCount;
        cursor += 4;
        i = 0;
        if (count > 0) {
            depthShift = 14 - otLen;
            do {
                SpriteQuad* quad = (SpriteQuad*)cursor;

                prim->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
                *(u32*)&prim->r0 = *(u32*)&desc->color;
                prim->clut = quad->clut;
                prim->tpage = quad->tpage;
                width = *(u16*)&quad->w;
                height = *(u16*)&quad->h;
                x = D_801F254C->screen.vx + ((((quad->x * D_801F254C->scale) >> 9) * scale) >> 12);
                prim->x0 = prim->x2 = x;
                right = x + (((((width & 0xFF) * D_801F254C->scale) >> 9) * scale) >> 12);
                prim->x1 = prim->x3 = right;
                y = D_801F254C->screen.vy + ((((quad->y * D_801F254C->scale) >> 9) * scale) >> 12);
                prim->y0 = prim->y1 = y;
                bottom = y + (((((height & 0xFF) * D_801F254C->scale) >> 9) * scale) >> 12);
                prim->y2 = prim->y3 = bottom;
                u = quad->u;
                prim->u0 = prim->u2 = u;
                rightU = u + ((s32)(width << 16) >> 24);
                prim->u1 = prim->u3 = rightU;
                v = quad->v;
                prim->v0 = prim->v1 = v;
                bottomV = v + ((s32)(height << 16) >> 24);
                prim->v2 = prim->v3 = bottomV;
                addPrim(OT_ENTRY(ot, D_801F254C->depth >> depthShift), prim);
                prim++;
                cursor += sizeof(SpriteQuad);
                i++;
            } while (i < count);
        }
        return prim;
    }
    return buffer;
}

POLY_FT4* func_801B11C8(
    SVECTOR* position, SVECTOR* previous, s32 scale, SpriteRenderDesc* desc, u_long** ot, s32 otLen, POLY_FT4* buffer) {
    POLY_FT4* prim;
    u8* cursor;
    s32 i;
    u16 frameIndex;
    s32 count;
    s16 secondEdge;
    s16 bottom;
    s8 secondEdgeU;
    s8 bottomV;
    s32 workspace[5]; // Unused workspace accounts for the retail 0x48-byte stack frame.
    s32 depthShift;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 u;
    u8 v;

    gte_ldv0(position);
    gte_rtps();
    gte_stsxy(&D_801F2550->first);
    gte_stdp(&D_801F2550->perspective);
    gte_stflg(&D_801F2550->flag);
    gte_stszotz(&D_801F2550->depth);
    if (D_801F2550->flag & 0x60000) {
        return buffer;
    }
    gte_ldv0(previous);
    gte_rtps();
    gte_stsxy(&D_801F2550->second);
    gte_stdp(&D_801F2550->perspective);
    gte_stflg(&D_801F2550->flag);
    gte_stszotz(&D_801F2550->depth);
    if (!(D_801F2550->flag & 0x60000)) {
        D_801F2550->scale = (ReadGeomScreen() << 10) / D_801F2550->depth;
        prim = buffer;
        cursor = (u8*)desc->frames->frames;
        frameIndex = desc->frameIndex;
        for (i = 0; i < frameIndex; i++) {
            cursor += ((SpriteFrame*)cursor)->quadCount * sizeof(SpriteQuad) + 4;
        }
        count = ((SpriteFrame*)cursor)->quadCount;
        cursor += 4;
        i = 0;
        if (count > 0) {
            depthShift = 14 - otLen;
            do {
                SpriteQuad* quad = (SpriteQuad*)cursor;

                prim->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
                *(u32*)&prim->r0 = *(u32*)&desc->color;
                prim->clut = quad->clut;
                prim->tpage = quad->tpage;
                width = *(u16*)&quad->w;
                height = *(u16*)&quad->h;
                x = D_801F2550->first.vx + ((((quad->x * D_801F2550->scale) >> 9) * scale) >> 12);
                prim->x0 = prim->x2 = x;
                secondEdge =
                    D_801F2550->second.vx + (((((quad->x + (width & 0xFF)) * D_801F2550->scale) >> 9) * scale) >> 12);
                prim->x1 = prim->x3 = secondEdge;
                y = D_801F2550->first.vy + ((((quad->y * D_801F2550->scale) >> 9) * scale) >> 12);
                prim->y0 = y;
                bottom = y + (((((height & 0xFF) * D_801F2550->scale) >> 9) * scale) >> 12);
                prim->y2 = bottom;
                secondEdge = D_801F2550->second.vy + ((((quad->y * D_801F2550->scale) >> 9) * scale) >> 12);
                prim->y1 = secondEdge;
                bottom = secondEdge + (((((height & 0xFF) * D_801F2550->scale) >> 9) * scale) >> 12);
                prim->y3 = bottom;
                u = quad->u;
                prim->u0 = prim->u2 = u;
                secondEdgeU = u + ((s32)(width << 16) >> 24);
                prim->u1 = prim->u3 = secondEdgeU;
                v = quad->v;
                prim->v0 = prim->v1 = v;
                bottomV = v + ((s32)(height << 16) >> 24);
                prim->v2 = prim->v3 = bottomV;
                addPrim(OT_ENTRY(ot, D_801F2550->depth >> depthShift), prim);
                prim++;
                cursor += sizeof(SpriteQuad);
                i++;
            } while (i < count);
        }
        return prim;
    }
    return buffer;
}

static s32 func_801B1630(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F7700[-word - 1];
    }
    return word;
}

s32 func_801B166C(s32 value, s32 ease) {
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

void func_801B1758(void) {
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
    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801F2B1C.ActorIndex = -1;
            D_801F2B48.ActorIndex = -1;
            D_801F2B1C.FramesLeft = 0;
            D_801F2B48.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801F2B1C.FramesLeft == 0 || D_801F2B48.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801F2B74 = &D_801F2B1C;
                D_801F2B78 = &D_801F2B48;
            } else {
                D_801F2B74 = &D_801F2B48;
                D_801F2B78 = &D_801F2B1C;
            }
            D_801F2B74->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801F2B74->Opcode) {
            case CAM_OP_SET_POS:
                D_801F2B74->Pos.vx = *effect->u.camera.Script++;
                D_801F2B74->Pos.vy = *effect->u.camera.Script++;
                D_801F2B74->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801F2B74->FramesLeft = func_801B1630(&effect->u.camera.Script);
                D_801F2B74->Step.vx = (*effect->u.camera.Script++ - D_801F2B74->Pos.vx) / D_801F2B74->FramesLeft;
                D_801F2B74->Step.vy = (*effect->u.camera.Script++ - D_801F2B74->Pos.vy) / D_801F2B74->FramesLeft;
                D_801F2B74->Step.vz = (*effect->u.camera.Script++ - D_801F2B74->Pos.vz) / D_801F2B74->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801F2B78->Pos.vx - D_801F2B74->Pos.vx;
                delta->vy = D_801F2B78->Pos.vy - D_801F2B74->Pos.vy;
                delta->vz = D_801F2B78->Pos.vz - D_801F2B74->Pos.vz;
                D_801F2B74->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801F2B74->StartPos = D_801F2B74->Pos;
                D_801F2B74->FramesLeft = func_801B1630(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801F2B74->Step.vx = (delta->vx - D_801F2B74->Pos.vx) / D_801F2B74->FramesLeft;
                D_801F2B74->Step.vy = (delta->vy - D_801F2B74->Pos.vy) / D_801F2B74->FramesLeft;
                D_801F2B74->Step.vz = (delta->vz - D_801F2B74->Pos.vz) / D_801F2B74->FramesLeft;
                if (D_801F2B78->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801F2B78->Pos.vx + D_801F2B78->Step.vx * D_801F2B78->FramesLeft;
                    otherEnd->vy = D_801F2B78->Pos.vy + D_801F2B78->Step.vy * D_801F2B78->FramesLeft;
                    otherEnd->vz = D_801F2B78->Pos.vz + D_801F2B78->Step.vz * D_801F2B78->FramesLeft;
                } else {
                    otherEnd->vx = D_801F2B78->Pos.vx;
                    otherEnd->vy = D_801F2B78->Pos.vy;
                    otherEnd->vz = D_801F2B78->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801F2B74->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801F2B74->u.dolly.Distance) /
                    D_801F2B74->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801F2B74->FramesLeft = func_801B1630(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801F2B74->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801F2B74->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801F2B74->Pos.vz;
                D_801F2B74->StartPos.vx = ((delta->vx - D_801F2B74->Step.vx * D_801F2B74->FramesLeft) * 2) /
                                          (D_801F2B74->FramesLeft * D_801F2B74->FramesLeft);
                D_801F2B74->StartPos.vy = ((delta->vy - D_801F2B74->Step.vy * D_801F2B74->FramesLeft) * 2) /
                                          (D_801F2B74->FramesLeft * D_801F2B74->FramesLeft);
                D_801F2B74->StartPos.vz = ((delta->vz - D_801F2B74->Step.vz * D_801F2B74->FramesLeft) * 2) /
                                          (D_801F2B74->FramesLeft * D_801F2B74->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801F2B74->FramesLeft = func_801B1630(&effect->u.camera.Script);
                D_801F2B74->Curve = *effect->u.camera.Script++;
                D_801F2B74->u.ease.Progress = 0;
                D_801F2B74->StartPos.vx = D_801F2B74->Pos.vx;
                D_801F2B74->StartPos.vy = D_801F2B74->Pos.vy;
                D_801F2B74->StartPos.vz = D_801F2B74->Pos.vz;
                D_801F2B74->u.ease.ProgressStep = 0x1000 / D_801F2B74->FramesLeft;
                D_801F2B74->Step.vx = *effect->u.camera.Script++ - D_801F2B74->Pos.vx;
                D_801F2B74->Step.vy = *effect->u.camera.Script++ - D_801F2B74->Pos.vy;
                D_801F2B74->Step.vz = *effect->u.camera.Script++ - D_801F2B74->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801F2B74->ActorIndex = *effect->u.camera.Script++;
                if (D_801F2B74->ActorIndex == 0) {
                    D_801F2B74->ActorIndex = effect->Scale;
                }
                D_801F2B74->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801F2B74->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 8:
                D_801F2B74->FramesLeft = func_801B1630(&effect->u.camera.Script);
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801F2B74 = &D_801F2B1C;
        D_801F2B78 = &D_801F2B48;
        for (i = 0; i < 2; i++) {
            switch (D_801F2B74->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801F2B74->Step.vx += D_801F2B74->StartPos.vx;
                D_801F2B74->Step.vy += D_801F2B74->StartPos.vy;
                D_801F2B74->Step.vz += D_801F2B74->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801F2B74->Pos.vx += D_801F2B74->Step.vx;
                D_801F2B74->Pos.vy += D_801F2B74->Step.vy;
                D_801F2B74->Pos.vz += D_801F2B74->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801F2B74->StartPos.vx += D_801F2B74->Step.vx;
                D_801F2B74->StartPos.vy += D_801F2B74->Step.vy;
                D_801F2B74->StartPos.vz += D_801F2B74->Step.vz;
                D_801F2B74->u.dolly.Distance += D_801F2B74->u.dolly.DistanceStep;
                worldPos->vx = D_801F2B78->Pos.vx - D_801F2B74->StartPos.vx;
                worldPos->vy = D_801F2B78->Pos.vy - D_801F2B74->StartPos.vy;
                worldPos->vz = D_801F2B78->Pos.vz - D_801F2B74->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801F2B74->Pos.vx = D_801F2B78->Pos.vx - ((delta->vx * D_801F2B74->u.dolly.Distance) >> 12);
                D_801F2B74->Pos.vy = D_801F2B78->Pos.vy - ((delta->vy * D_801F2B74->u.dolly.Distance) >> 12);
                D_801F2B74->Pos.vz = D_801F2B78->Pos.vz - ((delta->vz * D_801F2B74->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801F2B74->u.ease.Progress += D_801F2B74->u.ease.ProgressStep;
                t = func_801B166C(t, D_801F2B74->Curve);
                D_801F2B74->Pos.vx = D_801F2B74->StartPos.vx + ((D_801F2B74->Step.vx * t) >> 12);
                D_801F2B74->Pos.vy = D_801F2B74->StartPos.vy + ((D_801F2B74->Step.vy * t) >> 12);
                D_801F2B74->Pos.vz = D_801F2B74->StartPos.vz + ((D_801F2B74->Step.vz * t) >> 12);
                break;
            }
            D_801F2B74->FramesLeft--;
            D_801F2B74 = &D_801F2B48;
            D_801F2B78 = &D_801F2B1C;
        }
    }
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801F2B1C.Opcode != 8) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801F2B1C.ActorIndex == -1) {
                RotTrans(&D_801F2B1C.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F2B1C.Pos, worldPos);
                if (D_801F2B1C.PartIndex != -1) {
                    BattleGetPartPosition(D_801F2B1C.ActorIndex, D_801F2B1C.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F2B1C.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F2B1C.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F2B1C.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801F2B48.Opcode != 8) {
            if (D_801F2B48.ActorIndex == -1) {
                RotTrans(&D_801F2B48.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801F2B48.Pos, worldPos);
                if (D_801F2B48.PartIndex != -1) {
                    BattleGetPartPosition(D_801F2B48.ActorIndex, D_801F2B48.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801F2B48.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801F2B48.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801F2B48.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801F2B1C.Opcode != 8) {
            g_BattleCameraPos = D_801F2B1C.Pos;
        }
        if (D_801F2B48.Opcode != 8) {
            g_BattleCameraTarget = D_801F2B48.Pos;
        }
    }
}

static void func_801B2778(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1758)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

static void func_801B27DC(void) {
    s32 i;
    s32* slot;

    for (i = 499, slot = (s32*)&D_801F7714[499]; i >= 0; i--, slot--) {
        *slot = 0;
    }
}

void* func_801B2800(OdinParticleCallback callback) {
    s32 i;
    OdinParticleCallback* slot;
    OdinParticle* entry;

    i = 0;
    entry = D_801F27EC;
    slot = D_801F7714;
    for (; i < 500; i++) {
        if (*slot == 0) {
            *slot = callback;
            entry->StartFrame = 0;
            entry->AnimationFrame = 0;
            return entry;
        }
        entry++;
        slot++;
    }
    return NULL;
}

void func_801B2854(void) {
    Choco0Data* cursorEffect;
    OdinParticleCallback* slot;
    s32 activeCount;
    s32 i;

    activeCount = 0;
    cursorEffect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 500; i++) {
        slot = &D_801F7714[i];
        if (*slot != NULL) {
            (*slot)(&D_801F27EC[i]);
            if (D_801F27EC[i].StartFrame == -1) {
                *slot = NULL;
            } else {
                activeCount++;
            }
        }
    }
    if (activeCount == 0 && g_BattleEffectCount < 2) {
        cursorEffect->StartFrame = -1;
    }
}

MATRIX* func_801B2944(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801F27F0.m[0][0] = D_801F27F0.m[1][1] = D_801F27F0.m[2][2] = scale;
    SetRotMatrix(&D_801F3554);
    SetTransMatrix(&D_801F3554);
    RotTrans(pos, (VECTOR*)D_801F27F0.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801F27F0.t, &normal);
        D_801F27F0.t[0] = ((depthBias * normal.vx) >> 12) + D_801F27F0.t[0];
        D_801F27F0.t[1] = ((depthBias * normal.vy) >> 12) + D_801F27F0.t[1];
        D_801F27F0.t[2] = ((depthBias * normal.vz) >> 12) + D_801F27F0.t[2];
    }
    SetRotMatrix(&D_801F27F0);
    SetTransMatrix(&D_801F27F0);
    return &D_801F27F0;
}

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ char padA[0x2];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
} OdinParticleData;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ char pad06[0x22];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
} OdinScratch;

typedef struct {
    /* 0x00 */ PRIM_TAG(tag);
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ s32 unk10;
} OdinPrimWords;

typedef struct {
    /* 0x00 */ SVECTOR rot;
    /* 0x08 */ char pad08[0x10];
    /* 0x18 */ MATRIX mat;
} OdinRotScratch;
extern OdinRotScratch* D_801F28D0;
extern OdinScratch* D_801F283C;

void func_801B2A60(OdinParticleData* particle) {
    OdinPrimWords* prim;

    D_801F283C->unk0 = particle->unk4 + particle->unkC;
    D_801F283C->unk2 = particle->unk6 + particle->unkE;
    D_801F283C->unk4 = particle->unk8 + particle->unk10;
    if (D_801F283C->unk2 > 0) {
        particle->StartFrame = -1;
        return;
    }
    SetRotMatrix(&D_801F3554);
    SetTransMatrix(&D_801F3554);
    prim = (OdinPrimWords*)D_80163C74;
    D_801F283C->unk28 = RotTransPers3(&particle->unk4, D_801F283C, D_801F283C, (u8*)&prim->unk8, (u8*)&prim->unk10,
                                      (u8*)&prim->unk10, &D_801F283C->unk2C, &D_801F283C->unk30);
    if (!(D_801F283C->unk30 & 0x60000)) {
        prim->tag = 0x04000000;
        PSYZ_TAG_WORD(prim, 0x04000000);
        prim->unk4 = 0x52000000;
        prim->unkC = 0x808080;
        AddPrim(&g_cDb->unk70[(s32)D_801F283C->unk28 >> 2], prim);
        D_80163C74 = (u8*)(prim + 1);
    }
    if (D_80062D98 == 0) {
        particle->unk6 = D_801F283C->unk2;
        particle->unk4 = D_801F283C->unk0;
        particle->unk8 = D_801F283C->unk4;
    }
}

extern s32 D_801F2840;
extern OdinParticleData D_801F7EE4[360];
void func_801B2854(void);

void func_801B2BE0(void) {
    Choco0Data* effect;
    OdinParticleData* spawnParticle;
    OdinParticleData* updateParticle;
    s32 frame;
    s32 intensity;
    s32 resetOffset;
    s32 byteOffset;
    s32 inactive;
    s32 i;
    s32 index;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            resetOffset = sizeof(D_801F7EE4[0]) * 359;
            while (resetOffset >= 0) {
                ((OdinParticleData*)((u8*)D_801F7EE4 + resetOffset))->StartFrame = -1;
                resetOffset -= sizeof(D_801F7EE4[0]);
            }
        }
        frame = effect->AnimationFrame;
        intensity = 0x80;
        if (frame >= 0x6E) {
            frame -= 0x6E;
            if (frame < 0xF) {
                intensity = (((frame << 12) / 15) * 0xE80 >> 12) + 0x80;
            } else {
                frame -= 0xF;
                if (frame < 0x78) {
                    intensity = 0xF00;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        intensity += (intensity * effect->AnimationFrame) & 0xFF;
        if (intensity >= 0x100) {
            do {
                index = D_801F2840;
                spawnParticle = &D_801F7EE4[index];
                spawnParticle->StartFrame = 0;
                spawnParticle->AnimationFrame = 0;
                D_801F2840 = (index + 1) % 360;
                intensity -= 0x100;
                spawnParticle->unk4 = (rand() % 9000) - 0x1194;
                spawnParticle->unk6 = (rand() % 500) - 0x1388;
                spawnParticle->unk8 = rand() % 5000;
                spawnParticle->unkE = 0x1F4;
                spawnParticle->unk10 = -0x32;
                spawnParticle->unkC = 0;
            } while (intensity >= 0x100);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
    }
    i = 0;
    inactive = -1;
    updateParticle = D_801F7EE4;
    byteOffset = 0;
    do {
        if (((OdinParticleData*)((u8*)D_801F7EE4 + byteOffset))->StartFrame != inactive) {
            func_801B2A60(updateParticle);
        }
        updateParticle++;
        byteOffset += sizeof(D_801F7EE4[0]);
        i++;
    } while (i < 360);
}

void func_801B2EC0(void) {
    KnightsData* effect;
    s32 frame;
    s32 amplitude;
    s32 fraction;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < effect->AttackFrames) {
        fraction = (frame << 12) / effect->AttackFrames;
        amplitude = (effect->Amplitude * fraction) >> 12;
    } else {
        frame -= effect->AttackFrames;
        if (frame < effect->HoldFrames) {
            amplitude = effect->Amplitude;
        } else {
            frame -= effect->HoldFrames;
            if (frame >= effect->DecayFrames) {
                effect->StartFrame = -1;
                g_BattleWorldView.u.sub.trans.vz = 0;
                return;
            }
            fraction = (frame << 12) / effect->DecayFrames;
            amplitude = (effect->Amplitude * (0x1000 - fraction)) >> 12;
        }
    }
    g_BattleWorldView.u.sub.trans.vz = (effect->AnimationFrame & 1) ? amplitude : -amplitude;
    effect->AnimationFrame++;
}

static void func_801B2FFC(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2EC0)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

void func_801B3070(OdinParticleData* particle) {
    s32 flag;
    s32 shade;
    s32 color;

    SetRotMatrix(&D_801F3554);
    SetTransMatrix(&D_801F3554);
    RotTrans((SVECTOR*)&particle->unk4, (VECTOR*)D_801F2850.t, &flag);
    if (D_801F2850.t[2] > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[D_801F2850.t[2] >> 4], 0x20);
    }
    SetRotMatrix(&D_801F2850);
    SetTransMatrix(&D_801F2850);
    shade = particle->AnimationFrame + particle->StartFrame;
    if (shade >= 0x50) {
        shade -= 0x50;
        color = ((-(((shade << 12) / 15) << 5)) >> 12) + 0x20;
        D_801F2844.color.b = color;
        D_801F2844.color.g = color;
        D_801F2844.color.r = color;
    } else {
        *(s32*)&D_801F2844.color = 0x2E202020;
    }
    D_801F2844.frameIndex = (particle->AnimationFrame * D_801DBDA0[0]) / 45;
    D_80163C74 = func_800D4D90(&D_801F2844, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        particle->AnimationFrame++;
        if (particle->AnimationFrame >= 0x2D || particle->AnimationFrame + particle->StartFrame >= 0x5F) {
            particle->StartFrame = -1;
            return;
        }
        particle->unk4 = particle->unk4 + particle->unkC;
        particle->unk6 = particle->unk6 + particle->unkE;
        particle->unk8 = particle->unk8 + particle->unk10;
        particle->unkC = ((s16)particle->unkC * 0xFF) >> 8;
        particle->unkE = ((s16)particle->unkE * 0xFF) >> 8;
        particle->unk10 = ((s16)particle->unk10 * 0x41) >> 6;
    }
}

void func_801B32BC(void) {
    Choco0Data* effect;
    OdinParticleData* particle;
    s32 start;
    s32 i;
    s16 group;
    s32 resetOffset;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (resetOffset = 14 * sizeof(OdinEmitter); resetOffset >= 0; resetOffset -= sizeof(OdinEmitter)) {
                ((OdinEmitter*)((u8*)D_801F2B80 + resetOffset))->countdown = 0;
            }
            func_801B27DC();
            BattleEffectRegister(func_801B2854);
        }
        if (effect->AnimationFrame < 80) {
            group = effect->AnimationFrame % 3;
            start = group * 5;
            for (i = start; i < start + 5; i++) {
                particle = PS1_NULL_SLOT((OdinParticleData*)func_801B2800((OdinParticleCallback)func_801B3070));
                particle->StartFrame = effect->AnimationFrame;
                particle->unk4 = (rand() % 200) - 100;
                particle->unk6 = (rand() % 200) - 2100;
                particle->unk8 = (rand() % 200) - 3100;
                if (--D_801F2B80[i].countdown == -1) {
                    angle = (rand() & 0x7FF) + 0x400;
                    D_801F2B80[i].rotation.vx = D_801F2B7C = angle + D_801F2B7C;
                    D_801F2B80[i].rotation.vy = 0x400;
                    D_801F2B80[i].rotation.vz = (rand() % 128) + 384;
                    D_801F2B80[i].speed = (rand() % 50) + 100;
                    D_801F2B80[i].countdown = (rand() % 2) + 3;
                }
                RotMatrixYXZ(&D_801F2B80[i].rotation, &D_801F2870->matrix);
                D_801F2870->input.vx = 0;
                D_801F2870->input.vy = D_801F2B80[i].speed;
                D_801F2870->input.vz = 0;
                ApplyMatrixSV(&D_801F2870->matrix, &D_801F2870->input, (SVECTOR*)&particle->unkC);
                D_801F2B80[i].rotation.vx += 0x100;
            }
        } else {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B3660(OdinParticle* particle) {
    s32 flag;
    u16 frame;
    u16* frameSlot;

    SetRotMatrix(&D_801F3554);
    SetTransMatrix(&D_801F3554);
    RotTrans(&particle->Pos, (VECTOR*)D_801F2880.t, &flag);
    if (D_801F2880.t[2] > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[D_801F2880.t[2] >> 4], 0x20);
    }
    SetRotMatrix(&D_801F2880);
    SetTransMatrix(&D_801F2880);
    frameSlot = &D_801F287C;
    *frameSlot = particle->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = particle->AnimationFrame;
        particle->AnimationFrame = frame + 1;
        if (particle->AnimationFrame >= D_801DBDA0[0]) {
            particle->StartFrame = -1;
            return;
        }
        // Original-code self-store.
        particle->Pos.vx = particle->Pos.vx;
        particle->Pos.vy -= 0x14;
        particle->Pos.vz -= 0x28;
    }
}

void func_801B379C(void) {
    Choco0Data* effect;
    OdinParticleData* particle;
    s16 frame;
    s32 index;
    s32 randomValue;
    s32 baseY;
    s32 count;
    VECTOR* origin;
    MATRIX* sceneMatrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        sceneMatrix = &D_801F3554;
        TransposeMatrix(sceneMatrix, &D_801F28A0->matrix);
        count = 0;
        origin = (VECTOR*)sceneMatrix->t;
        SetRotMatrix(&D_801F28A0->matrix);
        SetTransMatrix(&D_801F28A0->matrix);
        do {
            count += 1;
            particle = PS1_NULL_SLOT((OdinParticleData*)func_801B2800(func_801B3660));
            index = rand() % g_BattleModels[3].numBones;
            D_801F28A0->input.vx = g_BattleModels[3].boneTransforms[index].m.t[0] - origin->vx;
            D_801F28A0->input.vy = g_BattleModels[3].boneTransforms[index].m.t[1] - origin->vy;
            D_801F28A0->input.vz = g_BattleModels[3].boneTransforms[index].m.t[2] - origin->vz;
            ApplyRotMatrix(&D_801F28A0->input, &D_801F28A0->output);
            particle->unk4 = (s16)((D_801F28A0->output.vx + (rand() % 400)) - 0x4B0);
            randomValue = rand();
            baseY = (u16)D_801F28A0->output.vy - (s32)0xC8;
            particle->unk6 = (s16)(baseY + (randomValue % 400));
            particle->unk8 = (s16)(D_801F28A0->output.vz + (rand() % 400) + 0x12C);
        } while (count < 3);
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3A24(OdinParticle* particle) {
    s32 flag;
    u16 frame;
    u16* frameSlot;

    SetRotMatrix(&D_801F3554);
    SetTransMatrix(&D_801F3554);
    RotTrans(&particle->Pos, (VECTOR*)D_801F28B0.t, &flag);
    if (D_801F28B0.t[2] > 0) {
        BattleAddDrawModePrim(&g_cDb->unk70[D_801F28B0.t[2] >> 4], 0x20);
    }
    SetRotMatrix(&D_801F28B0);
    SetTransMatrix(&D_801F28B0);
    frameSlot = &D_801F28AC;
    *frameSlot = particle->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = particle->AnimationFrame;
        particle->AnimationFrame = frame + 1;
        if (particle->AnimationFrame >= D_801DBDA0[0]) {
            particle->StartFrame = -1;
            return;
        }
        particle->Pos.vx += particle->velocity.vx;
        particle->Pos.vy += particle->velocity.vy;
        particle->Pos.vz += particle->velocity.vz;
        particle->velocity.vx = (particle->velocity.vx * 0xF) >> 4;
        particle->velocity.vy = (particle->velocity.vy * 0x21) >> 5;
        particle->velocity.vz = (particle->velocity.vz * 0xF) >> 4;
    }
}

void func_801B3BAC(void) {
    KnightsData* effect;
    OdinParticleData* particle;
    s32 i;
    s32 angle;
    s32 sinValue;
    s32 cosValue;
    s32 roll;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    i = 0;
    do {
        particle = PS1_NULL_SLOT((OdinParticleData*)func_801B2800(func_801B3A24));
        D_801F28D0->rot.vx = (rand() % 256) + 256;
        D_801F28D0->rot.vy = (rand() % 1024) - 512;
        D_801F28D0->rot.vz = 0;
        angle = (rand() % 200) + 300;
        sinValue = rsin(D_801F28D0->rot.vy);
        particle->unk6 = 0;
        particle->unk4 = (angle * sinValue) >> 12;
        i++;
        cosValue = rcos(D_801F28D0->rot.vy);
        particle->unk8 = (angle * cosValue) >> 12;
        RotMatrixYXZ(&D_801F28D0->rot, &D_801F28D0->mat);
        D_801F28D0->rot.vx = 0;
        D_801F28D0->rot.vy = 0;
        roll = rand();
        D_801F28D0->rot.vz = (roll % 100) + 200;
        ApplyMatrixSV(&D_801F28D0->mat, &D_801F28D0->rot, (SVECTOR*)&particle->unkC);
    } while (i < 5);
    frame = (u16)effect->AnimationFrame + 1;
    effect->AnimationFrame = frame;
    if ((s16)frame >= 5) {
        effect->StartFrame = -1;
    }
}

extern POLY_G4 D_801F2C34[4][16];
extern ModelRenderDesc D_801F28D4;
extern ModelRenderDesc D_801F28E4;
extern MATRIX D_801F28F4;
extern MATRIX D_801F2914;
extern OdinPrim D_801F2934[2];
extern CVECTOR D_801F2954;
extern s32 D_801F295C;

void func_801B3DC0(void) {
    Choco0Data* effect;
    s32 page;
    s32 i;
    s32 frame;
    s32 fade;
    s32 progress;
    MATRIX* matrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (page = 0; page < 4; page++) {
                for (i = 0; i < 16; i++) {
                    D_801F2C34[page][i].tag = 0x08000000;
                    PSYZ_TAG_WORD(&D_801F2C34[page][i], 0x08000000);
                    *(u32*)&D_801F2C34[page][i].r0 = 0x3AFFC040;
                    *(u32*)&D_801F2C34[page][i].r1 = 0;
                    *(u32*)&D_801F2C34[page][i].r2 = 0x3AFFC040;
                    *(u32*)&D_801F2C34[page][i].r3 = 0;
                    if (i > 0) {
                        CatPrim(&D_801F2C34[page][i - 1], &D_801F2C34[page][i]);
                    }
                }
            }
        }
    }
    frame = effect->AnimationFrame;
    if (frame < 20) {
        D_801F28D4.color = D_801F28E4.color = 0xC00;
        D_801F2914.t[0] += 5;
    } else {
        frame -= 20;
        if (frame < 15) {
            // Dead store: the original computes the phase
            // progress and never reads it; the fade below shares its sign term.
            progress = (frame << 12) / 15;
            if (frame < 5) {
                fade = (frame << 12) / 5;
                D_801F28D4.color = D_801F28E4.color = ((-(fade * 0xC00)) >> 12) + 0xC00;
            } else {
                D_801F28D4.color = 0;
                D_801F28E4.color = 0;
            }
            if (D_80062D98 == 0) {
                RotMatrixY(8, &D_801F28F4);
                RotMatrixY(-8, &D_801F2914);
                *(s32*)&D_801F2954 = 0xFF8000;
                func_801B00F8(&D_801D6BC8, D_801DAE94, D_801F3578, D_801F76FC);
                func_801B00F8(&D_801D819C, D_801DB554, D_801F3C38, D_801F76FC);
            }
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    CompMatrix(&D_801F3554, &D_801F28F4, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801F28D4, g_cDb->unk70, 0xC, D_80163C74);
    CompMatrix(&D_801F3554, &D_801F2914, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801F28E4, g_cDb->unk70, 0xC, D_80163C74);
    D_801F2954.cd = 0x60;
    *(s32*)&D_801F2934[D_801F295C].unk04 = *(s32*)&D_801F2954;
    AddPrim(&g_cDb->unk70[4095], &D_801F2934[D_801F295C]);
    D_801F295C ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B41C4(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    VECTOR* scale;
    s32 frame;

    matrix = (MATRIX*)0x1F800000;
    scale = (VECTOR*)0x1F800020;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801F296A = (-(frame << 12)) / 5 + 0x1000;
    } else {
        frame -= 5;
        if (frame < 0) {
            D_801F296A = 0;
        } else if (frame < 5) {
            D_801F296A = (frame << 12) / 5;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = (effect->Scale * ((effect->AnimationFrame << 11) / 10 + 0x1000)) >> 12;
    RotMatrix((SVECTOR*)&effect->u.velocity, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&D_801F3554, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)&D_801F2960, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->u.stars.Angle = (u16)effect->u.stars.Angle + 0x80;
        effect->Pos.vy = (u16)effect->Pos.vy - 0x32;
    }
}

void func_801B43C4(void) {
    Choco0Data* effect;
    MATRIX* scratch;
    MATRIX* modelMatrix;
    s32 frame;
    s32 scale;

    scratch = (MATRIX*)0x1F800000;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801F297A = 0;
    } else {
        frame -= 5;
        if (frame < 0xA) {
            D_801F297A = (frame << 0xC) / 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = (effect->AnimationFrame << 12) / 15;
    scale = rsin(scale / 4) * 3;
    modelMatrix = (MATRIX*)&D_801F2980;
    modelMatrix->m[0][0] = D_801F2988 = D_801F2990 = scale;
    CompMatrix(&D_801F3554, modelMatrix, scratch);
    SetRotMatrix(scratch);
    SetTransMatrix(scratch);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)&D_801F2970, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4538(void) {
    Choco0Data* effect;
    s16 frame;
    s16 scale;
    s32 step;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801F29A0.color = 0;
        scale = (frame << 0xE) / 5;
    } else {
        step = frame - 5;
        if (step < 5) {
            D_801F29A0.color = (step << 0xC) / 5;
            scale = 0x4000;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->Pos, scale, 0);
    D_80163C74 = func_800D29D4(&D_801F29A0, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void* func_801B01C0(ModelRenderDesc* desc, u_long** ot, s32 otLen, void* prim);

void func_801B4654(void) {
    Choco0Data* effect;
    s32 scale;
    s32 frame;
    s32 q;
    MATRIX* modelMatrix;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        q = (frame << 12) / 15;
        scale = ((q * 3) << 10) >> 12;
    } else if ((frame -= 0xF) < 0x6E) {
        scale = 0xC00;
    } else if ((frame -= 0x6E) < 0x3C) {
        q = (frame << 12) / 60;
        scale = (((0x1000 - q) * 3) << 10) >> 12;
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801F29C8 = D_801F29D0 = scale;
    modelMatrix = (MATRIX*)&D_801F29C0;
    modelMatrix->m[0][0] = scale;
    CompMatrix(&D_801F3554, modelMatrix, D_801F29E0);
    SetRotMatrix(D_801F29E0);
    SetTransMatrix(D_801F29E0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_801B01C0(&D_801F29B0, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

typedef struct {
    /* 0x00 */ MATRIX mat;
    /* 0x20 */ VECTOR scale;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
} OdinMatrixBlock;
extern OdinMatrixBlock* D_801F2A04;
extern OdinMatrixBlock* D_801F2A20;
extern SVECTOR D_801F2A08[3];
extern SVECTOR D_801F29E4[];
extern s32 D_801F76F8;

void func_801B47E0(void) {
    Choco0Data* effect;
    u8* prim;
    s32 frame;
    s32 value;
    s32 q;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    prim = D_80163C74;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        q = (frame << 12) / 5;
        value = ((u32)(q * 255)) >> 12;
    } else {
        frame -= 5;
        if (frame >= 5) {
            effect->StartFrame = -1;
            return;
        }
        q = (frame << 12) / 5;
        value = ((q - (q << 8)) >> 12) - 1;
    }
    // a POLY_G4 built in the packet buffer; natively its tag has 8 bytes
    ((POLY_G4*)prim)->r3 = value;
    ((POLY_G4*)prim)->r2 = value;
    ((POLY_G4*)prim)->g3 = value;
    ((POLY_G4*)prim)->g2 = value;
    ((POLY_G4*)prim)->b3 = value;
    ((POLY_G4*)prim)->b2 = value;

    effect->u.velocity.vz = D_801F76F8;
    RotMatrixYXZ(&effect->u.velocity, &D_801F2A04->mat);
    D_801F2A04->mat.t[0] = effect->Pos.vx;
    D_801F2A04->mat.t[1] = effect->Pos.vy;
    D_801F2A04->mat.t[2] = effect->Pos.vz;
    D_801F2A04->scale.vx = D_801F2A04->scale.vy = D_801F2A04->scale.vz = effect->Scale;
    ScaleMatrix(&D_801F2A04->mat, &D_801F2A04->scale);
    CompMatrix(&D_801F3554, &D_801F2A04->mat, &D_801F2A04->mat);
    SetRotMatrix(&D_801F2A04->mat);
    SetTransMatrix(&D_801F2A04->mat);

    D_801F2A04->unk30 = RotAverage4(
        &D_801F29E4[0], &D_801F29E4[1], &D_801F29E4[2], &D_801F29E4[3], (long*)&((POLY_G4*)prim)->x0,
        (long*)&((POLY_G4*)prim)->x1, (long*)&((POLY_G4*)prim)->x2, (long*)&((POLY_G4*)prim)->x3, &D_801F2A04->unk34,
        &D_801F2A04->unk38);
    if (!(D_801F2A04->unk38 & 0x60000)) {
        OT_TYPE* ot;

        *(u32*)&((POLY_G4*)prim)->r1 = 0x3A000000;
        *(u32*)&((POLY_G4*)prim)->r0 = 0x3A000000;
        ot = &g_cDb->unk4080[1];
        *(u32*)prim = 0x08000000;
        PSYZ_TAG_WORD(prim, 0x08000000);
        AddPrim(ot, prim);
        D_80163C74 = prim + sizeof(POLY_G4);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if ((s16)effect->AnimationFrame + effect->StartFrame >= 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4A38(void) {
    OdinTrianglePrim* prim;
    Choco0Data* effect;
    s32 frame;
    s32 value;
    s32 q;
    s16* edgeZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    prim = (OdinTrianglePrim*)D_80163C74;
    if (frame < 5) {
        q = (frame << 12) / 5;
        value = ((q << 8) - q) >> 12;
    } else {
        frame -= 5;
        if (frame >= 5) {
            effect->StartFrame = -1;
            return;
        }
        q = (frame << 12) / 5;
        value = ((q - (q << 8)) >> 12) - 1;
    }
    prim->r0 = value;
    prim->g0 = value;
    prim->b0 = value;
    RotMatrixYXZ(&effect->u.velocity, &D_801F2A20->mat);
    D_801F2A20->mat.t[0] = effect->Pos.vx;
    D_801F2A20->mat.t[1] = effect->Pos.vy;
    D_801F2A20->mat.t[2] = effect->Pos.vz;
    D_801F2A20->scale.vx = D_801F2A20->scale.vy = D_801F2A20->scale.vz = effect->Scale;
    ScaleMatrix(&D_801F2A20->mat, &D_801F2A20->scale);
    CompMatrix(&D_801F3554, &D_801F2A20->mat, &D_801F2A20->mat);
    SetRotMatrix(&D_801F2A20->mat);
    SetTransMatrix(&D_801F2A20->mat);
    edgeZ = &D_801F2A08[1].vz;
    *edgeZ = -effect->unk16;
    D_801F2A08[2].vz = effect->unk16;
    D_801F2A20->unk30 =
        RotTransPers3((SVECTOR*)((u8*)edgeZ - 12), (SVECTOR*)((u8*)edgeZ - 4), (SVECTOR*)((u8*)edgeZ + 4),
                      (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, &D_801F2A20->unk34, &D_801F2A20->unk38);
    if (!(D_801F2A20->unk38 & 0x60000)) {
        prim->code = 0x32;
        *(u32*)&prim->color1 = 0x32000000;
        *(u32*)&prim->color2 = 0x32000000;
        prim->tag = 0x06000000;
        PSYZ_TAG_WORD(prim, 0x06000000);
        AddPrim(&g_cDb->unk4080[1], prim);
        D_80163C74 = (u8*)(prim + 1);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if ((s16)effect->AnimationFrame + effect->StartFrame < 0x19) {
            return;
        }
        effect->StartFrame = -1;
    }
}

void func_801B4C8C(void) {
    Choco0Data* effect;
    u16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B2944(&effect->Pos, effect->Scale, -(effect->Scale << 4) >> 9);
    frameSlot = &D_801F2A2C;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        effect->AnimationFrame = frame + 1;
        if (effect->AnimationFrame >= D_801DBF28[0]) {
            effect->StartFrame = -1;
            return;
        }
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vx = (effect->u.velocity.vx * 7) >> 3;
        effect->u.velocity.vy = effect->u.velocity.vy - 15;
        effect->u.velocity.vz = (effect->u.velocity.vz * 7) >> 3;
    }
}

void func_801B4DBC(void) {
    Choco0Data* effect;
    OdinPrim* prim;
    u8 value;
    s32 index;
    s16 slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    slot = D_801F2A30[effect->StartFrame];
    if (slot == -1) {
        if (D_801F2A64 == 0) {
            effect->StartFrame = -1;
            return;
        }
    } else if (effect->AnimationFrame == slot) {
        D_801F2A64 = 0xFFFF;
        effect->StartFrame = (u16)effect->StartFrame + 1;
    }
    if (D_801F2A64 != 0) {
        index = D_801F2A60;
        value = (u8)((u32)D_801F2A64 >> 8);
#ifdef PLATFORM_PSYZ
        // the two primitives are PS1 bytes in the file's data
        D_801F2A40[(index << 4) + 6] = value;
        D_801F2A40[(index << 4) + 5] = value;
        D_801F2A44[index << 4] = value;
        AddPrim(&g_cDb->unk4080[1], PS1_PRIM(D_801F2A40 + (D_801F2A60 << 4)));
#else
        prim = (OdinPrim*)D_801F2A40 + index;
        prim->unk06 = value;
        prim->unk05 = value;
        D_801F2A44[index << 4] = value;
        AddPrim(&g_cDb->unk4080[1], (OdinPrim*)D_801F2A40 + D_801F2A60);
#endif
        D_801F2A60 ^= 1;
        D_801F2A64 -= 0x8000;
        if (D_801F2A64 < 0) {
            D_801F2A64 = 0;
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4F30(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 15) {
        frame = (frame << 12) / 15;
        frame = (-(frame * 0x1FF0) >> 12) + 0xFF0;
    } else {
        frame -= 15;
        if (frame < 10) {
            frame = -0x1000;
        } else {
            frame -= 10;
            if (frame >= 40) {
                D_800F5B74 = 0;
                effect->StartFrame = -1;
                return;
            }
            frame = (frame << 12) / 40;
            frame = ((frame << 12) >> 12) - 0x1000;
        }
    }
    if (frame > 0) {
        D_800F5B70 = 0x10;
        D_800F5B71 = 0x10;
        D_800F5B72 = 0;
        D_800F5B74 = frame;
    } else {
        D_800F5B70 = 0xFF;
        D_800F5B71 = 0xFF;
        D_800F5B72 = 0xFF;
        D_800F5B74 = -frame;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5088(void) {
    Choco0Data* effect;
    s16 frame;
    s32 pos;
    SVECTOR unused;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    pos = effect->Pos.vx + (((effect->Pos.vy - effect->Pos.vx) * ((frame << 12) / effect->Pos.vz)) >> 12);
    D_80162084 = pos;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
        if (effect->AnimationFrame >= effect->Pos.vz) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5088(void);

static void func_801B5148(s16 x, s16 y, s16 z) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B5088)];
    effect->Pos.vx = x;
    effect->Pos.vy = y;
    effect->Pos.vz = z;
}

void func_801B51AC(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    MATRIX* initialMatrix;
    POLY_G4* prim;
    s32 frame;
    s16 initialFrame;
    s32 progress;
    s32 scale;
    s32 finalScale;
    s32 sinValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    initialFrame = effect->AnimationFrame;
    frame = initialFrame;
    initialMatrix = &D_80153ECC;
    if (frame < 162) {
        matrix = initialMatrix;
    } else {
        frame -= 162;
        if (frame < 18) {
            if (frame == 0) {
                BattleComputeRelativeMatrix(&D_801F3554, initialMatrix, &D_801F2A88);
                effect->Pos.vx = D_801F2A88.t[0];
                effect->Pos.vy = D_801F2A88.t[1];
                effect->Pos.vz = D_801F2A88.t[2];
                D_801F2AE0->rotation.vx = 0x7CB;
                D_801F2AE0->rotation.vy = 0;
                D_801F2AE0->rotation.vz = 0;
                RotMatrixYXZ(&D_801F2AE0->rotation, &D_801F2A88);
                effect->u.velocity.vx = 0;
                effect->u.velocity.vy = (u32)(rcos(0x7CB) * 1875) >> 8;
                effect->u.velocity.vz = (u32)(rsin(0x7CB) * 1875) >> 8;
            }
            if (D_80062D98 == 0) {
                progress = func_801B166C((frame << 12) / 18, -0x380);
                D_801F2A88.t[0] = effect->Pos.vx + ((effect->u.velocity.vx * progress) >> 12);
                D_801F2A88.t[1] = effect->Pos.vy + ((effect->u.velocity.vy * progress) >> 12);
                D_801F2A88.t[2] = effect->Pos.vz + ((effect->u.velocity.vz * progress) >> 12);
            }
            CompMatrix(&D_801F3554, &D_801F2A88, &D_801F2AE0->matrix);
            scale = ((func_801B166C((frame << 12) / 18, -0x280) << 13) >> 12) + 0x1000;
            D_801F2AE0->position.vx = D_801F2AE0->position.vy = D_801F2AE0->position.vz = scale;
            ScaleMatrix(&D_801F2AE0->matrix, &D_801F2AE0->position);
            D_801F2ADC = 0;
            matrix = &D_801F2AE0->matrix;
        } else {
            frame -= 18;
            if (frame < 35) {
                if (frame == 0) {
                    D_801F2AE0->rotation.vx = 0x540;
                    D_801F2AE0->rotation.vy = 0;
                    D_801F2AE0->rotation.vz = 0;
                    RotMatrixYXZ(&D_801F2AE0->rotation, &D_801F2A88);
                    effect->u.velocity.vx = 0;
                    effect->u.velocity.vy = (u32)(rcos(0x540) * 875) >> 9;
                    sinValue = rsin(0x540);
                    effect->Pos.vx = 0;
                    effect->u.velocity.vx = 0;
                    D_801F2ADC = 0;
                    effect->u.velocity.vz = (u32)(sinValue * 875) >> 9;
                    effect->Pos.vy = -20000 - effect->u.velocity.vy;
                    effect->Pos.vz = -effect->u.velocity.vz;
                    effect->u.velocity.vy = effect->u.velocity.vy * 35 / 20;
                    effect->u.velocity.vz = effect->u.velocity.vz * 35 / 20;
                }
                if (D_80062D98 == 0) {
                    progress = func_801B166C((frame << 12) / 35, 0x1FF);
                    D_801F2A88.t[0] = effect->Pos.vx + ((effect->u.velocity.vx * progress) >> 12);
                    D_801F2A88.t[1] = effect->Pos.vy + ((effect->u.velocity.vy * progress) >> 12);
                    D_801F2A88.t[2] = effect->Pos.vz + ((effect->u.velocity.vz * progress) >> 12);
                }
                CompMatrix(&D_801F3554, &D_801F2A88, &D_801F2AE0->matrix);
                progress = func_801B166C((frame << 12) / 35, 0x4FF);
                finalScale = (-(progress * 0xEE00) >> 12) + 0xF000;
                D_801F2AE0->position.vx = D_801F2AE0->position.vy = D_801F2AE0->position.vz = finalScale;
                ScaleMatrix(&D_801F2AE0->matrix, &D_801F2AE0->position);
                D_801F2AA8.t[1] = 0xA79 - ((D_801F2AE0->position.vy * 0xA79) >> 12);
                CompMatrix(&D_801F2AE0->matrix, &D_801F2AA8, &D_801F2AE0->matrix);
                matrix = &D_801F2AE0->matrix;
            } else {
                frame -= 35;
                if (frame < 45) {
                    if (D_80062D98 == 0) {
                        effect->AnimationFrame = initialFrame + 1;
                    }
                    return;
                }
                frame -= 45;
                if (frame < 35) {
                    if (frame == 0) {
                        D_801F2A88.t[0] = 0;
                        D_801F2A88.t[1] = -17700;
                        D_801F2A88.t[2] = 3400;
                        D_801F2AE0->rotation.vx = 0;
                        D_801F2AE0->rotation.vy = 0;
                        D_801F2AE0->rotation.vz = 0;
                        RotMatrixYXZ(&D_801F2AE0->rotation, &D_801F2A88);
                        D_801F2ADC = 0;
                    }
                    if (frame < 5 && D_80062D98 == 0) {
                        D_801F2A88.t[1] += 3000;
                    }
                    CompMatrix(&D_801F3554, &D_801F2A88, &D_801F2AE0->matrix);
                    matrix = &D_801F2AE0->matrix;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_80163C74 = func_800D29D4(&D_801F2A68, (u_long**)g_cDb->unk70, 12, D_80163C74);
    D_80163C74 = func_800D29D4(&D_801F2A78, (u_long**)&g_cDb->draw.dr_env.code[4], 12, D_80163C74);
    BattleComputeRelativeMatrix(&D_801F3554, matrix, &D_801F2AE0->matrix);
    SetRotMatrix(&D_801F2AE0->matrix);
    SetTransMatrix(&D_801F2AE0->matrix);
    RotTrans(&D_801F2AC8[0], &D_801F2AE0->position, &D_801F2AE0->flag);
    D_801F3534[D_801F2AD8][0].vx = D_801F2AE0->position.vx;
    D_801F3534[D_801F2AD8][0].vy = D_801F2AE0->position.vy;
    D_801F3534[D_801F2AD8][0].vz = D_801F2AE0->position.vz;
    RotTrans(&D_801F2AC8[1], &D_801F2AE0->position, &D_801F2AE0->flag);
    D_801F3534[D_801F2AD8][1].vx = D_801F2AE0->position.vx;
    D_801F3534[D_801F2AD8][1].vy = D_801F2AE0->position.vy;
    D_801F3534[D_801F2AD8][1].vz = D_801F2AE0->position.vz;
    D_801F2AD8 ^= 1;
    if (D_801F2ADC != 0) {
        SetRotMatrix(&D_801F3554);
        SetTransMatrix(&D_801F3554);
        prim = D_80163C74;
        D_801F2AE0->depth = RotAverage4(
            &D_801F3534[D_801F2AD8][0], &D_801F3534[D_801F2AD8][1], &D_801F3534[D_801F2AD8 ^ 1][0],
            &D_801F3534[D_801F2AD8 ^ 1][1], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
            (long*)&D_801F2AE0->perspective, (long*)&D_801F2AE0->flag);
        if (!(D_801F2AE0->flag & 0x60000)) {
            prim->tag = 0x08000000;
            PSYZ_TAG_WORD(prim, 0x08000000);
            *(u32*)&prim->r0 = *(u32*)&prim->r1 = 0x3A000000;
            *(u32*)&prim->r2 = *(u32*)&prim->r3 = 0x3A400080;
            AddPrim(&g_cDb->unk70[D_801F2AE0->depth >> 2], prim);
            D_80163C74 = prim + 1;
        }
    }
    D_801F2ADC = 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B5A74(void) {
    Choco0Data* effect;
    BattleModel* scene;
    OdinSpawnEvent* event;
    s32 frame;
    s32 angle;
    u32 shiftedAngle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scene = &g_BattleModels[3];
    if (D_80062D98 != 0) {
        return;
    }

    frame = effect->AnimationFrame;
    if (frame == 0) {
        event = (OdinSpawnEvent*)BattleEventQueuePush(1);
        ApplyMatrixSV(&D_801DD620, &D_801F2AE4, D_801F2AEC);
        event->Pos.vx = (u16)D_801DD620.t[0] + D_801F2AEC->vx;
        event->Pos.vy = (u16)D_801DD620.t[1] + D_801F2AEC->vy;
        event->Pos.vz = (u16)D_801DD620.t[2] + D_801F2AEC->vz;
        event->Angle = D_801DD618.vy + 0x800;
        scene->colorB = 0;
        scene->colorG = 0;
        scene->colorR = 0;
    }

    if (frame < 0x1E) {
        D_801F2AE4.vy = (u16)D_801F2AE4.vy + 0x21;
        D_801F2AE4.vz += 0x64;
        angle = ((frame + 1) << 12) / 30;
        shiftedAngle = (u32)angle << 12;
        scene->blendAlpha = ((s32)(0 - shiftedAngle) >> 12) + 0x1000;
    } else {
        frame -= 0x1E;
        if (frame >= 0x96) {
            frame -= 0x96;
            if (frame < 0x23) {
                if (frame == 0) {
                    scene->specialFlags |= 2;
                }
            } else {
                frame -= 0x23;
                if (frame < 0x28) {
                    if (frame == 0) {
                        scene->specialFlags &= 0xFD;
                    }
                    if (frame == 0x18) {
                        BattleEventQueuePush(2);
                        effect->StartFrame = -1;
                    }
                }
            }
        }
    }

    ApplyMatrixSV(&D_801DD620, &D_801F2AE4, D_801F2AEC);
    scene->rootTrans.vx = (u16)D_801DD620.t[0] + D_801F2AEC->vx;
    scene->rootTrans.vy = (u16)D_801DD620.t[1] + D_801F2AEC->vy;
    scene->rootTrans.vz = (u16)D_801DD620.t[2] + D_801F2AEC->vz;
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B5D14(void) {
    Choco0Data* effect;
    Choco0Data* spawned;
    OdinTextureEvent* event;
    s32 frame;
    s32 value;
    s32 progress;
    s32 random;
    s32 nextAngle;
    s32 angle;
    s32 speed;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801DD620, &D_801F3554);
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 5) {
    } else {
        frame -= 5;
        if (frame < 65) {
            if (frame == 0) {
                BattleEffectRegister(func_801B4654);
                BattleEffectRegister(func_801B2BE0);
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B4DBC)];
                spawned->StartFrame = 0;
            }
            if (frame == 15) {
                BattleEffectRegister(func_801B32BC);
                BattleFixedPointRampUpdateInit(0xFF0, 110);
                D_800F5B70 = 0x10;
                D_800F5B71 = 0x10;
                D_800F5B72 = 0;
            }
            if (frame == 0) {
                BattleAkaoCommand(0x22, 0x40, 0x253, 0x254, 0x255);
            }
        } else {
            frame -= 65;
            if (frame < 15) {
            } else {
                frame -= 15;
                if (frame < 15) {
                    if (frame == 14) {
                        BattleEffectRegister(func_801B5A74);
                    }
                } else {
                    frame -= 15;
                    if (frame < 15) {
                        if (frame == 0) {
                            BattleEffectRegister(func_801B51AC);
                            BattleEffectRegister(func_801B379C);
                        }
                    } else {
                        frame -= 15;
                        if (frame < 15) {
                        } else {
                            frame -= 15;
                            if (frame < 60) {
                                if (frame == 0) {
                                    BattleEffectRegister(func_801B3BAC);
                                    BattleAkaoCommand(0x21, 0x40, 0x256, 0x257);
                                }
                            } else {
                                frame -= 60;
                                if (frame < 15) {
                                    if (frame == 0) {
                                        BattleAkaoCommand(0x22, 0x40, 0x258, 0x259, 0x25A);
                                    }
                                } else {
                                    frame -= 15;
                                    if (frame < 25) {
                                    } else {
                                        frame -= 25;
                                        if (frame < 20) {
                                        } else {
                                            frame -= 20;
                                            if (frame < 12) {
                                                if (frame == 11) {
                                                    func_801B5148(0x80, 0x80, 18);
                                                }
                                            } else {
                                                frame -= 12;
                                                if (frame < 18) {
                                                    if (frame == 0) {
                                                        event = (OdinTextureEvent*)BattleEventQueuePush(7);
                                                        event->mode = 2;
                                                        event->texture = D_801B67C8;
                                                    }
                                                    if (frame == 17) {
                                                        BattleSetLoadTimToVram(D_801B67C8, 0, 0, 0);
                                                        D_80162084 = 0x200;
                                                    }
                                                } else {
                                                    frame -= 18;
                                                    if (frame < 20) {
                                                        if (frame == 0) {
                                                            BattleEffectRegister(func_801B3DC0);
                                                            D_801F76FC = 0;
                                                        }
                                                    } else {
                                                        frame -= 20;
                                                        if (frame < 15) {
                                                            progress = (frame << 12) / 15;
                                                            D_801F76FC = progress;
                                                            value = rsin(rsin(rsin(rsin(progress / 4) / 4) / 4) / 4);
                                                            D_801F76FC = value;
                                                            D_801F76F8 = (-(value << 8) >> 12) + 0x400;
                                                            spawned = &g_BattleEffectSlots[BattleEffectRegister(
                                                                func_801B47E0)];
                                                            spawned->StartFrame = frame;
                                                            spawned->Pos.vx = 0;
                                                            spawned->Pos.vy = -22000;
                                                            spawned->Pos.vz = 0;
                                                            spawned->u.velocity.vx = 0;
                                                            random = rand();
                                                            spawned->u.velocity.vz = 0x380;
                                                            spawned->Scale = 0x1000;
                                                            D_801F2B18 += 0x400 + (random & 0x7FF);
                                                            nextAngle = D_801F2B18;

                                                            spawned->u.velocity.vy = nextAngle;
                                                            spawned->unk16 = rand() % 200 + 100;
                                                            if (frame == 0) {
                                                                BattleAkaoCommand(0x22, 0x40, 0x25B, 0x25C, 0x25D);
                                                            }
                                                        } else {
                                                            frame -= 15;
                                                            if (frame < 25) {
                                                                if (frame == 0) {
                                                                    BattleEffectRegister(func_801B4F30);
                                                                }
                                                                spawned = &g_BattleEffectSlots[BattleEffectRegister(
                                                                    func_801B4A38)];
                                                                spawned->Pos.vy = -9000;
                                                                spawned->StartFrame = frame;
                                                                spawned->Pos.vx = 0;
                                                                spawned->Pos.vz = 3400;
                                                                spawned->u.velocity.vx = 0;
                                                                D_801F2B18 += 0x400 + (rand() & 0x7FF);
                                                                nextAngle = D_801F2B18;

                                                                spawned->u.velocity.vy = nextAngle;
                                                                spawned->u.velocity.vz = (rand() & 0x7F) + 0x280;
                                                                spawned->Scale = 0x4000;
                                                                spawned->unk16 = rand() % 200 + 100;
                                                                if (frame == 24) {
                                                                    func_801B5148(0x100, 0x100, 15);
                                                                }
                                                            } else {
                                                                frame -= 25;
                                                                if (frame < 15) {
                                                                    if (frame == 14) {
                                                                        D_80162084 = 0x200;
                                                                    }
                                                                } else {
                                                                    frame -= 15;
                                                                    if (frame < 10) {
                                                                        if (frame == 0) {
                                                                            for (i = 0; i < 4; i++) {
                                                                                spawned = &g_BattleEffectSlots
                                                                                              [BattleEffectRegister(
                                                                                                  func_801B41C4)];
                                                                                spawned->Pos = D_801F2AF0[i];
                                                                                spawned->u.velocity.vx = 0;
                                                                                spawned->u.velocity.vy = rand() & 0xFFF;
                                                                                spawned->u.velocity.vz = 0;
                                                                                spawned->Scale = D_801F2B10[i];
                                                                            }
                                                                        }
                                                                    } else {
                                                                        frame -= 10;
                                                                        if (frame < 30) {
                                                                            if (frame == 0) {
                                                                                BattleEffectRegister(func_801B43C4);
                                                                                g_BattleEffectSlots
                                                                                    [BattleEffectRegister(
                                                                                         func_801B4538)]
                                                                                        .Pos = effect->Pos;
                                                                                for (i = 0; i < 20; i++) {
                                                                                    spawned = &g_BattleEffectSlots
                                                                                                  [BattleEffectRegister(
                                                                                                      func_801B4C8C)];
                                                                                    spawned->Pos.vx = 0;
                                                                                    spawned->Pos.vy = 0;
                                                                                    spawned->Pos.vz = 3400;
                                                                                    angle =
                                                                                        ((i << 12) / 20) + rand() % 204;
                                                                                    speed = rand() % 200 + 200;
                                                                                    value = rsin(angle) * speed;
                                                                                    spawned->u.velocity.vy = 0;
                                                                                    spawned->u.velocity.vx =
                                                                                        value >> 12;
                                                                                    value = rcos(angle) * speed;
                                                                                    spawned->Scale = 0x4000;
                                                                                    spawned->u.velocity.vz =
                                                                                        value >> 12;
                                                                                }
                                                                                func_801B2FFC(200, 0, 0, 10);
                                                                                func_800D5774(D_801F3574);
                                                                                if (frame == 0) {
                                                                                    BattleAkaoCommand(0x22, 0x40, 0x25E,
                                                                                                      0x25F, 0x260);
                                                                                }
                                                                            }
                                                                        } else {
                                                                            frame -= 30;
                                                                            D_800F8380 = 0;
                                                                            effect->StartFrame = -1;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
}

void func_801B65A0(s32 targetMask, s32 callbackArg) {
    SVECTOR position;
    s32 target;
    s32 depth;
    s32 effectIndex;
    MATRIX* matrix;
    long* matrixX;

    BattleSetLoadTimToVram(D_801B67C8, 0, 0, 0);
    for (target = 0; target < 10; target++) {
        if ((targetMask >> target) & 1) {
            D_801F3574 = target;
            break;
        }
    }

    BattleGetPartPosition(D_801F3574, g_BattleModels[D_801F3574].boneIndices[0], &position);
    depth = position.vz;
    if (g_BattleModels[callbackArg].rootTrans.vz < depth) {
        D_801DD620.t[2] = depth - 0xD48;
    } else {
        D_801DD618.vy = 0x800;
        D_801DD620.t[2] = depth + 0xD48;
    }
    matrixX = &D_801DD620.t[0];
    matrix = (MATRIX*)((u8*)matrixX - 0x14);
    *matrixX = position.vx;
    RotMatrixYXZ(&D_801DD618, matrix);
    func_801B0068(&D_801D6BC8, D_801DAE94, D_801F3578);
    func_801B0068(&D_801D819C, D_801DB554, D_801F3C38);

    effectIndex = BattleEffectRegister(func_801B5D14);
    g_BattleEffectSlots[effectIndex].Pos = position;

    if (rand() & 0x100) {
        func_801B2778(D_801F2554, matrix, callbackArg);
    } else {
        func_801B2778(D_801F26A0, matrix, callbackArg);
    }
    D_800F8380 |= 8;
}
