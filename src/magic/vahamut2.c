//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

extern u8 D_801D8C2C[];
extern u16 D_801EF19C;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 Amplitude;
    s16 AttackFrames;
    s16 HoldFrames;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    void* unk1C;
} VahamutParticleData;
typedef struct {
    s32 pad[4];
    s16 unk10;
} VahamutTrailData;
extern VahamutTrailData* D_801EF45C;
extern VECTOR* D_801EF460;

typedef struct {
    SVECTOR rot;
    MATRIX matrix;
} VahamutRotMatrix;
extern ModelRenderDesc D_801EF160;
extern MATRIX D_801EF170;
extern VahamutRotMatrix* D_801EF190;
typedef struct {
    SVECTOR vertex[4];
    SVECTOR center;
    s32 depth;
    s32 pad2C;
    s32 flag;
} VahamutModelScratch;
extern VahamutModelScratch* D_801EEE68;

void func_801B2AAC(void);
void* func_801B0E54(ModelRenderDesc* model, u_long** orderingTable, s32 depthShift, void* packet, MATRIX* transforms);
typedef struct {
    MATRIX matrix;
    VECTOR scale;
    DVECTOR sxy[3];
    long p;
    long flag;
} VahamutGradientTransform;
extern TILE D_801EF2C8[2];
extern POLY_G4 D_801EF308[2];
extern POLY_G4 D_801EF350[2];
extern CVECTOR D_801EF398;
extern CVECTOR D_801EF39C;
extern s32 D_801EF3A0;
extern SVECTOR D_801EF3A4;
extern SVECTOR D_801EF3AC;
extern SVECTOR D_801EF3B4;
extern VahamutGradientTransform* D_801EF3BC;
extern s32 D_801CD0F0;
extern SVECTOR D_801CD0F4[];
extern SVECTOR* D_801EF1C0;
extern SVECTOR D_801EF49C;
extern BattleModel* D_801EF4A4;
extern SVECTOR* D_801EF4A8;
extern ModelRenderDesc D_801EF414;
extern MATRIX D_801EF424;
extern MATRIX* D_801EF444;
extern MATRIX D_801F1768;
extern MATRIX D_801EF2A4;
extern ModelRenderDesc D_801EF284;
extern ModelRenderDesc D_801EF294;
extern u16 D_801EF1A8;
extern s16 D_801EEFC0[];
extern s16 D_801EEE6C[];
void func_801B7340(void);
void func_801B7610(void);

extern u8 D_801D8DDC[];
void BattleFixedPointRampReconfigure(s32 amplitude);
void BattleFixedPointRampUpdateInit(s32 amplitude, s32 frames);
void func_800C610C(void);
void func_800D5138(s32 divisor);
void func_801B3028(void);
void func_801B3804(void);
void func_801B3B84(void);
void func_801B3F90(void);
void func_801B4AE4(void);
void func_801B4DD4(void);
void func_801B5D80(void);
void func_801B6334(void);
void func_801B66C8(void);
void func_801B6A2C(void);
void func_801B712C(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u8 D_800F8380;
extern u8 D_80154779;
extern u_long D_801B7DD4;
extern s32 D_801B7DD8[1];
extern s32 D_801B7DDC;
typedef struct {
    SVECTOR rotation;
    VECTOR scale;
    MATRIX matrix;
} VahamutEffectTransform;
extern VahamutEffectTransform* D_801EF2C4;
extern ModelRenderDesc D_801EF1F8;
extern ModelRenderDesc D_801EF208;
extern s32 D_801EF218;
extern TILE D_801EF21C[2];
extern VahamutEffectTransform* D_801EF23C;
// Two ordering tables of 0x440 entries: OT_TYPE gives them native storage
// (an entry is 8 bytes natively, docs/native/native-forms.md).
extern OT_TYPE D_801EF568[2][0x440];
typedef struct {
    /* 0x00 */ VECTOR scale;
    /* 0x10 */ MATRIX matrix;
    /* 0x30 */ DVECTOR sxy;
    /* 0x34 */ s32 depth;
    /* 0x38 */ long p;
    /* 0x3C */ long flag;
    /* 0x40 */ s32 offX;
    /* 0x44 */ s32 offY;
} VahamutProjectedTransform;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 Amplitude;
    s16 AttackFrames;
    s16 HoldFrames;
    s16 DecayFrames;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    char pad12[2];
    u8 rotationX, rotationY, rotationZ, pad17;
    s16 scale;
    s16 fade;
    s16 unk1C;
    u8 unk1E, unk1F;
} VahamutShadeData;
extern ModelRenderDesc D_801EF1AC;
extern VahamutEffectTransform* D_801EF1BC;
typedef struct {
    s16 StartFrame, AnimationFrame, Amplitude, AttackFrames, HoldFrames, DecayFrames;
    s16 unk0C, unk0E, unk10;
    char pad12[2];
    s32 unk14, unk18;
    VahamutEffectTransform* transform;
} VahamutBlueData;
extern ModelRenderDesc D_801EF448;
extern VahamutEffectTransform* D_801EF458;
extern ModelRenderDesc D_801EF270;
extern VahamutProjectedTransform* D_801EF280;
typedef struct {
    s16 framesLeft;
    s16 unk02;
    SVECTOR position;
    SVECTOR velocity;
    SVECTOR rotation;
} VahamutAnimationState;
extern VahamutAnimationState D_801F1B14[];
extern MATRIX D_801F4A8C[];
extern MATRIX* D_801EF15C;
extern VahamutEffectTransform* D_801EF48C;
extern ModelRenderDesc D_801EF47C;
extern u_long* D_801D8EA0[];
extern s16 D_801F1B00[2];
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
void func_801B286C(void);
extern KnightsData g_BattleEffectSlots[];
extern MATRIX D_801EEDD8;
extern SVECTOR D_801EEDD0;
extern MATRIX D_801EF114;
extern MATRIX D_801EF134;
extern RECT D_801EF154;
extern ModelRenderDesc D_801EF464;
extern SVECTOR D_801EF474;
extern s32 D_801EF498;
extern s32 D_801F1ABC;
extern u8 D_801F1AB0[];
extern u8 D_80151909[];
void func_801B0C44(MATRIX* matrix, RECT* rect);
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
} KnightsQuadTail; // POLY_FT4 from x1 onward
extern s32* D_8016209C;
extern ModelRenderDesc D_801EEE20;
extern DVECTOR D_801EEE3C;
extern KnightsQuadTail D_801EEE50;
extern DB g_db[2];
extern DR_ENV D_801EF4AC;
extern DR_AREA D_801EF4EC;
extern DR_OFFSET D_801EF4F8;
extern DVECTOR D_801EF504;
void func_801B6C18(void);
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
extern void* D_80163C74;
extern SVECTOR D_801EF3E4[3];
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
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ s32 unk1C;
} Choco0Data;
extern EffectModel D_801D8EAC;
extern MATRIX D_801EEE00;
extern MATRIX D_801F1AC0;
void func_801B7C4C(s32 targetMask, s32 callbackArg);
void func_801B17D4(void);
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
} PhoenixCameraPath; // size:0x2C
extern PhoenixCameraPath D_801EF508;
extern PhoenixCameraPath D_801EF534;
extern PhoenixCameraPath* D_801EF560;
extern PhoenixCameraPath* D_801EF564;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

EffectModel* func_801B0040(s32 targetMask, s32 callbackArg) {
    func_801B7C4C(targetMask, callbackArg);
    return &D_801D8EAC;
}

MATRIX* func_801B0068(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EEE00.m[0][0] = D_801EEE00.m[1][1] = D_801EEE00.m[2][2] = scale;
    SetRotMatrix(&D_801F1AC0);
    SetTransMatrix(&D_801F1AC0);
    RotTrans(pos, (VECTOR*)D_801EEE00.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EEE00.t, &normal);
        D_801EEE00.t[0] = ((depthBias * normal.vx) >> 12) + D_801EEE00.t[0];
        D_801EEE00.t[1] = ((depthBias * normal.vy) >> 12) + D_801EEE00.t[1];
        D_801EEE00.t[2] = ((depthBias * normal.vz) >> 12) + D_801EEE00.t[2];
    }
    SetRotMatrix(&D_801EEE00);
    SetTransMatrix(&D_801EEE00);
    return &D_801EEE00;
}

void* func_801B0184(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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

void func_801B0C44(MATRIX* matrix, RECT* rect) {
    s32 savedX;
    s32 savedY;

    // The split symbols name interior fields of the two GPU primitives.
    SetDrawEnv(&D_801EF4AC, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801EF4AC);
    D_801EEE50.x1 = D_801EEE50.x3 = rect->w;
    D_801EEE50.y2 = D_801EEE50.y3 = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((POLY_FT4*)((u8*)&D_801EEE50 - 0x10)));
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EEE20.model = D_8016209C;
    D_80163C74 = func_801B0184(&D_801EEE20, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(savedX, savedY);
    D_801EEE3C.vx = rect->w;
    D_801EEE3C.vy = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)&D_801EEE3C - 0xC)));
    SetDrawArea(&D_801EF4EC, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801EF4EC);
    D_801EF504.vx = rect->x;
    D_801EF504.vy = rect->y;
    SetDrawOffset(&D_801EF4F8, &D_801EF504);
    AddPrim(&g_cDb->unk4080[1], &D_801EF4F8);
}

void* func_801B0E54(ModelRenderDesc* model, u_long** orderingTable, s32 depthShift, void* packet, MATRIX* transforms) {
    u8* cursor;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    SVECTOR* fourth;
    s32 count;
    s32 i;
    u16 tpage;
    s32 brightness;
    u32 color;
    s32 nextThird;

    SetFarColor(0, 0, 0);
    cursor = packet;
    vertices = (u8*)(model->model + 1);
    entry = vertices + model->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (u16)model->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    {
        POLY_FT3* poly = cursor;
        for (i = 0; i < count; i++) {
            D_801EEE68->center.vx = (first->vx + second->vx + third->vx) / 3;
            D_801EEE68->center.vy = (first->vy + second->vy + third->vy) / 3;
            D_801EEE68->center.vz = (first->vz + second->vz + third->vz) / 3;
            D_801EEE68->vertex[0].vx = first->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[0].vy = first->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[0].vz = first->vz - D_801EEE68->center.vz;
            D_801EEE68->vertex[1].vx = second->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[1].vy = second->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[1].vz = second->vz - D_801EEE68->center.vz;
            D_801EEE68->vertex[2].vx = third->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[2].vy = third->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[2].vz = third->vz - D_801EEE68->center.vz;
            gte_SetRotMatrix(transforms);
            gte_SetTransMatrix(transforms);
            transforms++;
            gte_ldv3(&D_801EEE68->vertex[0], &D_801EEE68->vertex[1], &D_801EEE68->vertex[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
            second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
            gte_stflg(&D_801EEE68->flag);
            if (!(D_801EEE68->flag & 0x60000)) {
                gte_avsz3();
                ((POLY_FT3*)cursor)->tag = 0x07000000;
                PSYZ_TAG_WORD(cursor, 0x07000000);
                gte_stotz(&D_801EEE68->depth);
                addPrim(OT_ENTRY(orderingTable, D_801EEE68->depth >> (14 - depthShift)), cursor);
                gte_stsxy3(&((POLY_FT3*)cursor)->x0, &((POLY_FT3*)cursor)->x1, &((POLY_FT3*)cursor)->x2);
                poly->tpage = tpage;
                brightness = ((ModelTexTri*)entry)->brightness;
                color = brightness | brightness << 8 | brightness << 16;
                *(u32*)&poly->r0 = 0x24000000 | color;
                *(u32*)&poly->u0 = ((ModelTexTri*)entry)->uv0Clut;
                *(u16*)&poly->u1 = ((ModelTexTri*)entry)->uv1;
                *(u16*)&poly->u2 = ((ModelTexTri*)entry)->uv2;
                cursor = (u8*)cursor + sizeof(POLY_FT3);
                poly++;
            }
            entry += sizeof(ModelTexTri);
        }
    }
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    fourth = (SVECTOR*)(vertices + ((s16*)entry)[3]);
    {
        POLY_FT4* poly = cursor;
        for (i = 0; i < count; i++) {
            D_801EEE68->center.vx = (first->vx + second->vx + third->vx + fourth->vx) / 4;
            D_801EEE68->center.vy = (first->vy + second->vy + third->vy + fourth->vy) / 4;
            D_801EEE68->center.vz = (first->vz + second->vz + third->vz + fourth->vz) / 4;
            D_801EEE68->vertex[0].vx = first->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[0].vy = first->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[0].vz = first->vz - D_801EEE68->center.vz;
            D_801EEE68->vertex[1].vx = second->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[1].vy = second->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[1].vz = second->vz - D_801EEE68->center.vz;
            D_801EEE68->vertex[2].vx = third->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[2].vy = third->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[2].vz = third->vz - D_801EEE68->center.vz;
            D_801EEE68->vertex[3].vx = fourth->vx - D_801EEE68->center.vx;
            D_801EEE68->vertex[3].vy = fourth->vy - D_801EEE68->center.vy;
            D_801EEE68->vertex[3].vz = fourth->vz - D_801EEE68->center.vz;
            gte_SetRotMatrix(transforms);
            gte_SetTransMatrix(transforms);
            transforms++;
            gte_ldv3(&D_801EEE68->vertex[0], &D_801EEE68->vertex[1], &D_801EEE68->vertex[2]);
            gte_rtpt();
            first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
            nextThird = ((ModelTexQuad*)entry)[1].vertex[2];
            second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
            third = (SVECTOR*)(vertices + nextThird);
            fourth = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[3]);
            gte_stflg(&D_801EEE68->flag);
            if (!(D_801EEE68->flag & 0x60000)) {
                gte_stsxy3(&((POLY_FT4*)cursor)->x0, &((POLY_FT4*)cursor)->x1, &((POLY_FT4*)cursor)->x2);
                gte_ldv0(&D_801EEE68->vertex[3]);
                gte_rtps();
                ((POLY_FT4*)cursor)->tag = 0x09000000;
                PSYZ_TAG_WORD(cursor, 0x09000000);
                poly->tpage = tpage;
                brightness = ((ModelTexQuad*)entry)->brightness;
                color = brightness | brightness << 8 | brightness << 16;
                *(u32*)&poly->r0 = 0x2C000000 | color;
                *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                gte_stsxy(&poly->x3);
                gte_avsz4();
                gte_stotz(&D_801EEE68->depth);
                addPrim(OT_ENTRY(orderingTable, D_801EEE68->depth >> (14 - depthShift)), cursor);
                poly++;
                cursor = (u8*)cursor + sizeof(POLY_FT4);
            }
            entry += sizeof(ModelTexQuad);
        }
    }
    return cursor;
}

static s32 func_801B16A8(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801F1B00[-word - 1];
    }
    return word;
}

static s32 func_801B16E4(s32 value, s32 curve) {
    const s32 original = value;
    s32 iterations;
    s32 i;

    if (curve > 0) {
        iterations = curve >> 8;
        for (i = 0; i < iterations; i++) {
            value = rsin(value / 4);
        }
    } else {
        curve = -curve;
        iterations = curve >> 8;
        value = 0x1000 - value;
        for (i = 0; i < iterations; i++) {
            value = rsin(value / 4);
        }
        value = 0x1000 - value;
    }
    iterations = (curve & 0xFF) + 1;
    value = (value * iterations + original * (0x100 - iterations)) >> 8;
    return value;
}

void func_801B17D4(void) {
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
            D_801EF508.ActorIndex = -1;
            D_801EF534.ActorIndex = -1;
            D_801EF508.FramesLeft = 0;
            D_801EF534.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801EF508.FramesLeft == 0 || D_801EF534.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801EF560 = &D_801EF508;
                D_801EF564 = &D_801EF534;
            } else {
                D_801EF560 = &D_801EF534;
                D_801EF564 = &D_801EF508;
            }
            D_801EF560->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801EF560->Opcode) {
            case CAM_OP_SET_POS:
                D_801EF560->Pos.vx = *effect->u.camera.Script++;
                D_801EF560->Pos.vy = *effect->u.camera.Script++;
                D_801EF560->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801EF560->FramesLeft = func_801B16A8(&effect->u.camera.Script);
                D_801EF560->Step.vx = (*effect->u.camera.Script++ - D_801EF560->Pos.vx) / D_801EF560->FramesLeft;
                D_801EF560->Step.vy = (*effect->u.camera.Script++ - D_801EF560->Pos.vy) / D_801EF560->FramesLeft;
                D_801EF560->Step.vz = (*effect->u.camera.Script++ - D_801EF560->Pos.vz) / D_801EF560->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801EF564->Pos.vx - D_801EF560->Pos.vx;
                delta->vy = D_801EF564->Pos.vy - D_801EF560->Pos.vy;
                delta->vz = D_801EF564->Pos.vz - D_801EF560->Pos.vz;
                D_801EF560->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801EF560->StartPos = D_801EF560->Pos;
                D_801EF560->FramesLeft = func_801B16A8(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801EF560->Step.vx = (delta->vx - D_801EF560->Pos.vx) / D_801EF560->FramesLeft;
                D_801EF560->Step.vy = (delta->vy - D_801EF560->Pos.vy) / D_801EF560->FramesLeft;
                D_801EF560->Step.vz = (delta->vz - D_801EF560->Pos.vz) / D_801EF560->FramesLeft;
                if (D_801EF564->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801EF564->Pos.vx + D_801EF564->Step.vx * D_801EF564->FramesLeft;
                    otherEnd->vy = D_801EF564->Pos.vy + D_801EF564->Step.vy * D_801EF564->FramesLeft;
                    otherEnd->vz = D_801EF564->Pos.vz + D_801EF564->Step.vz * D_801EF564->FramesLeft;
                } else {
                    otherEnd->vx = D_801EF564->Pos.vx;
                    otherEnd->vy = D_801EF564->Pos.vy;
                    otherEnd->vz = D_801EF564->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801EF560->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801EF560->u.dolly.Distance) /
                    D_801EF560->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801EF560->FramesLeft = func_801B16A8(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801EF560->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801EF560->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801EF560->Pos.vz;
                D_801EF560->StartPos.vx = ((delta->vx - D_801EF560->Step.vx * D_801EF560->FramesLeft) * 2) /
                                          (D_801EF560->FramesLeft * D_801EF560->FramesLeft);
                D_801EF560->StartPos.vy = ((delta->vy - D_801EF560->Step.vy * D_801EF560->FramesLeft) * 2) /
                                          (D_801EF560->FramesLeft * D_801EF560->FramesLeft);
                D_801EF560->StartPos.vz = ((delta->vz - D_801EF560->Step.vz * D_801EF560->FramesLeft) * 2) /
                                          (D_801EF560->FramesLeft * D_801EF560->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801EF560->FramesLeft = func_801B16A8(&effect->u.camera.Script);
                D_801EF560->Curve = *effect->u.camera.Script++;
                D_801EF560->u.ease.Progress = 0;
                D_801EF560->StartPos.vx = D_801EF560->Pos.vx;
                D_801EF560->StartPos.vy = D_801EF560->Pos.vy;
                D_801EF560->StartPos.vz = D_801EF560->Pos.vz;
                D_801EF560->u.ease.ProgressStep = 0x1000 / D_801EF560->FramesLeft;
                D_801EF560->Step.vx = *effect->u.camera.Script++ - D_801EF560->Pos.vx;
                D_801EF560->Step.vy = *effect->u.camera.Script++ - D_801EF560->Pos.vy;
                D_801EF560->Step.vz = *effect->u.camera.Script++ - D_801EF560->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801EF560->ActorIndex = *effect->u.camera.Script++;
                if (D_801EF560->ActorIndex == 0) {
                    D_801EF560->ActorIndex = effect->Scale;
                }
                D_801EF560->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801EF560->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801EF560->FramesLeft = func_801B16A8(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801EF560 = &D_801EF508;
        D_801EF564 = &D_801EF534;
        for (i = 0; i < 2; i++) {
            switch (D_801EF560->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801EF560->Step.vx += D_801EF560->StartPos.vx;
                D_801EF560->Step.vy += D_801EF560->StartPos.vy;
                D_801EF560->Step.vz += D_801EF560->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801EF560->Pos.vx += D_801EF560->Step.vx;
                D_801EF560->Pos.vy += D_801EF560->Step.vy;
                D_801EF560->Pos.vz += D_801EF560->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801EF560->StartPos.vx += D_801EF560->Step.vx;
                D_801EF560->StartPos.vy += D_801EF560->Step.vy;
                D_801EF560->StartPos.vz += D_801EF560->Step.vz;
                D_801EF560->u.dolly.Distance += D_801EF560->u.dolly.DistanceStep;
                worldPos->vx = D_801EF564->Pos.vx - D_801EF560->StartPos.vx;
                worldPos->vy = D_801EF564->Pos.vy - D_801EF560->StartPos.vy;
                worldPos->vz = D_801EF564->Pos.vz - D_801EF560->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801EF560->Pos.vx = D_801EF564->Pos.vx - ((delta->vx * D_801EF560->u.dolly.Distance) >> 12);
                D_801EF560->Pos.vy = D_801EF564->Pos.vy - ((delta->vy * D_801EF560->u.dolly.Distance) >> 12);
                D_801EF560->Pos.vz = D_801EF564->Pos.vz - ((delta->vz * D_801EF560->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801EF560->u.ease.Progress += D_801EF560->u.ease.ProgressStep;
                t = func_801B16E4(t, D_801EF560->Curve);
                D_801EF560->Pos.vx = D_801EF560->StartPos.vx + ((D_801EF560->Step.vx * t) >> 12);
                D_801EF560->Pos.vy = D_801EF560->StartPos.vy + ((D_801EF560->Step.vy * t) >> 12);
                D_801EF560->Pos.vz = D_801EF560->StartPos.vz + ((D_801EF560->Step.vz * t) >> 12);
                break;
            }
            D_801EF560->FramesLeft--;
            D_801EF560 = &D_801EF534;
            D_801EF564 = &D_801EF508;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801EF508.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801EF508.ActorIndex == -1) {
                RotTrans(&D_801EF508.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EF508.Pos, worldPos);
                if (D_801EF508.PartIndex != -1) {
                    BattleGetPartPosition(D_801EF508.ActorIndex, D_801EF508.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EF508.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EF508.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EF508.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801EF534.Opcode != 9) {
            if (D_801EF534.ActorIndex == -1) {
                RotTrans(&D_801EF534.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801EF534.Pos, worldPos);
                if (D_801EF534.PartIndex != -1) {
                    BattleGetPartPosition(D_801EF534.ActorIndex, D_801EF534.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801EF534.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801EF534.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801EF534.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801EF508.Opcode != 9) {
            g_BattleCameraPos = D_801EF508.Pos;
        }
        if (D_801EF534.Opcode != 9) {
            g_BattleCameraTarget = D_801EF534.Pos;
        }
    }
}

static void func_801B2808(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B17D4)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

void func_801B286C(void) {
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

static void func_801B29A8(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B286C)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

static void func_801B2A1C(void) {
    MATRIX matrix;

    D_801EF134.m[0][0] = D_801EF134.m[2][2] = D_801EEDD8.m[0][0];
    if (D_801EEDD0.vy != 0) {
        D_801EF134.t[2] = D_801EEDD8.t[2];
    } else {
        D_801EF134.t[2] = -D_801EEDD8.t[2];
    }
    CompMatrix(&D_801EF114, &D_801EF134, &matrix);
    func_801B0C44(&matrix, &D_801EF154);
}

void func_801B2AAC(void) {
    VahamutAnimationState* state;
    s16* faces;
    u8* model;
    s32 offset;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    SVECTOR* fourth;
    s32 count;
    s32 i;
    s32 speed;

    offset = D_801CD0F0;
    state = D_801F1B14;
    i = 0;
    model = (u8*)D_801CD0F4;
    faces = (s16*)(model + offset);
    count = *faces;
    faces += 2;
    for (; i < count; i++) {
        first = (SVECTOR*)(model + faces[0]);
        second = (SVECTOR*)(model + faces[1]);
        third = (SVECTOR*)(model + faces[2]);
        state->position.vx = (first->vx + second->vx + third->vx) / 3;
        state->position.vy = (first->vy + second->vy + third->vy) / 3;
        state->position.vz = (first->vz + second->vz + third->vz) / 3;
        speed = (rand() % 256) + 512;
        state->velocity.vx = (state->position.vx * speed) >> 12;
        state->velocity.vy = ((state->position.vy - 1000) * speed) >> 12;
        state->velocity.vz = rand() % 100;
        state->framesLeft = (state->position.vz + 4500) / 200;
        state->unk02 = 0;
        state->rotation.vx = 0;
        state->rotation.vy = 0;
        state->rotation.vz = 0;
        state++;
        faces += sizeof(ModelTexTri) / sizeof(s16);
    }
    count = *faces;
    faces += 2;
    for (i = 0; i < count; i++) {
        first = (SVECTOR*)(model + faces[0]);
        second = (SVECTOR*)(model + faces[1]);
        third = (SVECTOR*)(model + faces[2]);
        fourth = (SVECTOR*)(model + faces[3]);
        state->position.vx = (first->vx + second->vx + third->vx + fourth->vx) / 4;
        state->position.vy = (first->vy + second->vy + third->vy + fourth->vy) / 4;
        state->position.vz = (first->vz + second->vz + third->vz + fourth->vz) / 4;
        speed = (rand() % 256) + 512;
        state->velocity.vx = (state->position.vx * speed) >> 12;
        state->velocity.vy = ((state->position.vy - 1000) * speed) >> 12;
        state->velocity.vz = rand() % 100;
        state->framesLeft = (state->position.vz + 4500) / 200;
        state->unk02 = 0;
        state->rotation.vx = 0;
        state->rotation.vy = 0;
        state->rotation.vz = 0;
        state++;
        faces += sizeof(ModelTexQuad) / sizeof(s16);
    }
}

void func_801B2E54(MATRIX* base) {
    VahamutAnimationState* state;
    MATRIX* output;
    s32 i;

    state = D_801F1B14;
    output = D_801F4A8C;
    for (i = 0; i < 0x1B2; i++) {
        if (D_80062D98 == 0) {
            if (state->framesLeft > 0) {
                state->framesLeft--;
            } else if (state->position.vz >= 0x61A8) {
                state++;
                output->m[2][2] = 0;
                output->m[2][1] = 0;
                output->m[2][0] = 0;
                output->m[1][2] = 0;
                output->m[1][1] = 0;
                output->m[1][0] = 0;
                output->m[0][2] = 0;
                output->m[0][1] = 0;
                output->m[0][0] = 0;
                output++;
                continue;
            } else {
                state->position.vx = (u16)state->position.vx + (u16)state->velocity.vx;
                state->position.vy = (u16)state->position.vy + (u16)state->velocity.vy;
                state->position.vz = (u16)state->position.vz + (u16)state->velocity.vz;
                state->velocity.vx = (state->velocity.vx * 31) >> 5;
                state->velocity.vy = (state->velocity.vy * 31) >> 5;
                state->velocity.vz = ((state->velocity.vz * 31) >> 5) + 0x32;
                state->rotation.vx = (u16)state->rotation.vx + 0x12;
                state->rotation.vy = (u16)state->rotation.vy + 0x234;
                state->rotation.vz = (u16)state->rotation.vz + 0x456;
            }
        }
        RotMatrixYXZ(&state->rotation, D_801EF15C);
        D_801EF15C->t[0] = state->position.vx;
        D_801EF15C->t[1] = state->position.vy;
        D_801EF15C->t[2] = state->position.vz;
        CompMatrix(base, D_801EF15C, output);
        state++;
        output++;
    }
}

void func_801B3028(void) {
    KnightsData* effect;
    s32 frame;
    s32 fraction;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 465) {
        if (frame < 45) {
            fraction = (frame << 12) / 45;
            D_801EF160.color = D_800F5B74 + ((-D_800F5B74 * fraction) >> 12);
            if (D_80062D98 == 0) {
                D_801EF170.t[1] -= 111;
            }
        } else {
            frame -= 45;
            if (frame < 100) {
                if (frame == 0) {
                    D_801EF170.t[1] = 0;
                    D_801EF160.color = 0;
                }
                if (D_80062D98 == 0) {
                    D_801EF170.t[1] -= 200;
                }
            } else {
                frame -= 100;
                if (frame < 320) {
                    if (frame == 0) {
                        D_801EF170.t[1] = 0;
                    }
                    if (frame >= 275) {
                        D_801EF170.t[0] = (frame & 1) ? 30 : -30;
                    }
                }
            }
        }
        CompMatrix(&D_801F1AC0, &D_801EF170, &D_801EF190->matrix);
        SetRotMatrix(&D_801EF190->matrix);
        SetTransMatrix(&D_801EF190->matrix);
        SetFarColor((u8)D_800F5B70, (u8)D_800F5B71, (u8)D_800F5B72);
        D_80163C74 = func_800D29D4(&D_801EF160, (u_long**)g_cDb->unk70, 12, D_80163C74);
    } else {
        frame -= 465;
        if (frame < 75) {
            if (frame == 0) {
                func_801B2AAC();
            }
            if (frame < 30) {
                fraction = (frame << 12) / 30;
                D_801EF190->rot.vx = (-64 * fraction) >> 12;
                D_801EF190->rot.vy = 0;
                D_801EF190->rot.vz = (128 * fraction) >> 12;
                RotMatrixYXZ(&D_801EF190->rot, &D_801EF190->matrix);
                D_801EF190->matrix.t[0] = (frame & 1) ? 50 : -50;
                D_801EF190->matrix.t[1] = D_801EF190->matrix.t[2] = frame * 30;
                CompMatrix(&D_801F1AC0, &D_801EF190->matrix, &D_801EF190->matrix);
            } else {
                if (frame == 30) {
                    D_801EF170.m[0][0] = D_801EF170.m[1][1] = D_801EF170.m[2][2] = 256;
                    D_801EF170.t[0] = -5000;
                    D_801EF170.t[1] = -20000;
                    D_801EF170.t[2] = 0;
                }
                CompMatrix(&D_801F1AC0, &D_801EF170, &D_801EF190->matrix);
            }
            func_801B2E54(&D_801EF190->matrix);
            D_80163C74 = func_801B0E54(&D_801EF160, (u_long**)g_cDb->unk70, 12, D_80163C74, D_801F4A8C);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B33C0(void) {
    KnightsData* effect;
    MATRIX* matrix;
    s32 depth;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = func_801B0068((SVECTOR*)&effect->Amplitude, (s16)effect->unk18, -1000);
    depth = matrix->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        frameSlot = &D_801EF19C;
        desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
        *frameSlot = effect->AnimationFrame;
        D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame >= D_801D8C2C[0] || effect->AnimationFrame + effect->StartFrame >= 0x2D) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B34C8(SVECTOR* position) {
    u8* base;
    SVECTOR* first;
    SVECTOR* second;
    s32 index;
    s32 next;
    s32 firstOffset;
    s32 secondOffset;
    s32 complement;

    index = rand() % 24;
    base = (u8*)D_801CD0F4;
    firstOffset = index * 8 + 0x188;
    first = (SVECTOR*)(base + firstOffset);
    next = index + 1;
    next %= 24;
    secondOffset = next * 8 + 0x188;
    second = (SVECTOR*)(base + secondOffset);
    index = rand() & 0xFFF;
    complement = 0x1000 - index;
    position->vx = (first->vx * index + second->vx * complement) >> 12;
    position->vy = (first->vy * index + second->vy * complement) >> 12;
    position->vz = (first->vz * index + second->vz * complement) >> 12;
}

void func_801B33C0(void);
void func_801B34C8(SVECTOR* position);

void func_801B3600(void) {
    KnightsData* effect;
    KnightsData* slot;
    s32 scale;
    s32 frame;
    s32 idx;
    s32 r;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x14) {
            scale = ((((frame << 12) / 20) << 7) >> 12) + 0x80;
        } else {
            frame -= 0x14;
            if (frame < 0x19) {
                scale = 0x100;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
        scale += (u8)(scale * effect->AnimationFrame);
        if (scale >= 0x100) {
            do {
                idx = BattleEffectRegister(func_801B33C0);
                slot = &g_BattleEffectSlots[idx];
                slot->StartFrame = (u16)effect->AnimationFrame;
                func_801B34C8((SVECTOR*)&slot->Amplitude);
                r = rand();
                *(s16*)&slot->unk18 = r % 4096 + 0x3000;
                scale -= 0x100;
            } while (scale >= 0x100);
        }
        effect->AnimationFrame++;
    }
}

void func_801B3754(void) {
    KnightsData* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0068((SVECTOR*)&effect->Amplitude, (s16)effect->unk18, 0);
    frameSlot = &D_801EF1A8;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    *frameSlot = (u16)effect->AnimationFrame | 0x8000;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    effect->AnimationFrame++;
    if (effect->AnimationFrame >= D_801D8DDC[0]) {
        effect->StartFrame = -1;
    }
}

void func_801B3804(void) {
    KnightsData* effect;
    KnightsData* dust;
    s32 remain;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        // Fixed-point emission rate with the fractional-frame remainder.
        remain = ((0x400 * effect->AnimationFrame) & 0xFF) + 0x400;
        if (remain >= 0x100) {
            do {
                remain -= 0x100;
                dust = &g_BattleEffectSlots[BattleEffectRegister(func_801B3754)];
                func_801B34C8((SVECTOR*)&dust->Amplitude);
                *(s16*)&dust->unk18 = (s16)((rand() % 0x3000) + 0x5000);
            } while (remain >= 0x100);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3904(void) {
    VahamutShadeData* effect;
    MATRIX* matrix;
    s16 fade;
    s16 nextAttackFrame;
    s16 animationFrame;
    s16 scale;
    s32 frame;
    s32 fraction;
    ModelRenderDesc* desc;

    effect = (VahamutShadeData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    animationFrame = effect->AnimationFrame;
    if (animationFrame < 0x14) {
        D_801EF1AC.flags = MODEL_DEPTH_CUE;
        D_801EF1AC.color = 0;
    } else {
        frame = animationFrame - 0x14;
        if (frame >= 5) {
            effect->StartFrame = -1;
            return;
        }
        D_801EF1AC.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        fraction = (frame << 12) / 5;
        D_801EF1AC.color = fraction;
    }
    fade = effect->fade;
    if (fade != 0) {
        s16* color;

        color = &D_801EF1AC.color;
        fraction = 0x1000 - *color;
        *color = 0x1000 - ((fraction * (0x1000 - fade)) >> 12);
    }
    D_801EF1BC->rotation.vx = effect->rotationX;
    D_801EF1BC->rotation.vy = effect->rotationY;
    D_801EF1BC->rotation.vz = effect->rotationZ;
    RotMatrixYXZ(&D_801EF1BC->rotation, &D_801EF1BC->matrix);
    D_801EF1BC->matrix.t[0] = effect->Amplitude;
    D_801EF1BC->matrix.t[1] = effect->AttackFrames;
    D_801EF1BC->matrix.t[2] = effect->HoldFrames;
    scale = effect->scale;
    D_801EF1BC->scale.vz = scale;
    D_801EF1BC->scale.vy = scale;
    D_801EF1BC->scale.vx = scale;
    ScaleMatrix(&D_801EF1BC->matrix, &D_801EF1BC->scale);
    matrix = &D_801EF1BC->matrix;
    CompMatrix(&D_801F1AC0, matrix, matrix);
    SetRotMatrix(&D_801EF1BC->matrix);
    SetTransMatrix(&D_801EF1BC->matrix);
    SetFarColor(0, 0, 0);
    desc = &D_801EF1AC;
    desc->model = (s32*)D_801D8EA0[effect->StartFrame];
    D_80163C74 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Amplitude = (u16)effect->Amplitude + (u16)effect->unk0C;
        nextAttackFrame = (u16)effect->AttackFrames + (u16)effect->unk0E;
        effect->AttackFrames = nextAttackFrame;
        if (nextAttackFrame > 0) {
            effect->StartFrame = -1;
        } else {
            effect->HoldFrames = (u16)effect->HoldFrames + (u16)effect->unk10;
            effect->unk0E = (u16)effect->unk0E + 0x32;
            effect->rotationX += 8;
            effect->rotationY += 0x20;
            effect->rotationZ += 0x30;
        }
    }
}

void func_801B3B84(void) {
    VahamutShadeData* particle;
    KnightsData* effect;
    s16 nextFrame;
    s32 frame;
    s32 baseAttack;
    s32 particleCount;
    s32 fade;
    s32 i;
    s32 angle;
    s32 speed;
    s32 scratch[2]; // Preserve the original eight-byte local stack area.

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x19) {
            baseAttack = frame * -0x6F;
            particleCount = 5;
            fade = 0;
        } else {
            frame -= 0x19;
            if (frame < 0x14) {
                nextFrame = (u16)effect->AnimationFrame + 1;
                effect->AnimationFrame = nextFrame;
                return;
            }
            frame -= 0x14;
            if (frame >= 0x4B) {
                effect->StartFrame = -1;
                return;
            }
            baseAttack = -(frame * 0xC8);
            particleCount = 1;
            fade = 0x200;
        }
        i = 0;
        if (particleCount != 0) {
            do {
                particle = (VahamutShadeData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3904)];
                particle->StartFrame = rand() % 3;
                angle = rand() & 0xFFF;
                D_801EF1C0->vx = (s16)((u32)(rsin(angle) * 0x7D) >> 7);
                D_801EF1C0->vz = (s16)((u32)(rcos(angle) * 0x7D) >> 7);
                angle = rand();
                angle &= 0xFFF;
                particle->Amplitude = (s32)(D_801EF1C0->vx * angle) >> 12;
                particle->AttackFrames = baseAttack + (((0x1000 - angle) * 0xFA0) >> 12);
                particle->HoldFrames = (s32)(D_801EF1C0->vz * angle) >> 12;
                speed = rand() % 100;
                particle->unk0C = (speed * rsin(angle)) >> 12;
                particle->unk0E = 0;
                particle->unk10 = (speed * rcos(angle)) >> 12;
                particle->scale = (rand() % 0x100) + 0x100;
                *(s32*)&particle->rotationX = rand() & 0xFFFFFF;
                particle->fade = fade;
                i++;
            } while (i < particleCount);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern MATRIX D_801EF1D4;
extern u8* D_801EF1F4;
extern ModelRenderDesc D_801EF1C4;
void func_801B3E50(void) {
    KnightsData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xF) {
        D_801EF1C4.color = 0;
    } else if (frame - 0xF < 0x1E) {
        D_801EF1C4.color = ((frame - 0xF) << 0xC) / 30;
    } else {
        effect->StartFrame = -1;
        return;
    }
    CompMatrix(&D_801F1AC0, &D_801EF1D4, (MATRIX*)(D_801EF1F4 + 0x10));
    SetRotMatrix((MATRIX*)(D_801EF1F4 + 0x10));
    SetTransMatrix((MATRIX*)(D_801EF1F4 + 0x10));
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF1C4, (u_long**)&g_cDb->unk70[0xFFD], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3F90(void) {
    Choco0Data* effect;
    s32 frame;

    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0) {
        D_801EF1F8.color = 0x1000;
    } else if (frame < 30) {
        frame = (frame << 12) / 30;
        D_801EF1F8.color = 0x1000 - frame;
    } else {
        frame -= 30;
        if (frame < 55) {
            D_801EF1F8.color = 0;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    frame = effect->AnimationFrame;
    if (frame < 0) {
        D_801EF208.color = 0x1000;
    } else if (frame < 30) {
        frame = (frame << 12) / 30;
        D_801EF208.color = 0x1000 - frame;
    } else {
        D_801EF208.color = 0;
    }
    if (effect->AnimationFrame == 15) {
        D_801EF21C[1].x0 = 0;
        D_801EF21C[0].x0 = 0;
        D_801EF21C[1].w = 320;
        D_801EF21C[0].w = 320;
    }
    effect->Pos.vx = ((func_801B16E4((effect->AnimationFrame << 12) / 85, 0x1C0) * 20400) >> 12) + 9600;
    ClearOTagR(D_801EF568[D_801EF218], 0x440);
    SetFarColor(0, 0, 0);
    D_801EF23C->rotation.vy = 0;
    D_801EF23C->rotation.vx = 0;
    D_801EF23C->rotation.vz = effect->AnimationFrame * 24;
    RotMatrixYXZ(&D_801EF23C->rotation, &D_801EF23C->matrix);
    D_801EF23C->matrix.t[0] = effect->Pos.vx;
    D_801EF23C->matrix.t[1] = effect->Pos.vy;
    D_801EF23C->matrix.t[2] = effect->Pos.vz;
    D_801EF23C->scale.vx = D_801EF23C->scale.vy = D_801EF23C->scale.vz = effect->unk18;
    ScaleMatrix(&D_801EF23C->matrix, &D_801EF23C->scale);
    CompMatrix(&D_801F1AC0, &D_801EF23C->matrix, &D_801EF23C->matrix);
    SetRotMatrix(&D_801EF23C->matrix);
    SetTransMatrix(&D_801EF23C->matrix);
    D_80163C74 = func_800D29D4(&D_801EF1F8, (u_long**)&D_801EF568[D_801EF218][0x40], 10, D_80163C74);
    D_801EF23C->rotation.vz = -D_801EF23C->rotation.vz;
    RotMatrixYXZ(&D_801EF23C->rotation, &D_801EF23C->matrix);
    D_801EF23C->matrix.t[0] = -effect->Pos.vx;
    D_801EF23C->matrix.t[1] = effect->Pos.vy;
    D_801EF23C->matrix.t[2] = effect->Pos.vz;
    D_801EF23C->scale.vx = D_801EF23C->scale.vy = D_801EF23C->scale.vz = effect->unk18;
    ScaleMatrix(&D_801EF23C->matrix, &D_801EF23C->scale);
    CompMatrix(&D_801F1AC0, &D_801EF23C->matrix, &D_801EF23C->matrix);
    SetRotMatrix(&D_801EF23C->matrix);
    SetTransMatrix(&D_801EF23C->matrix);
    D_80163C74 = func_800D29D4(&D_801EF1F8, (u_long**)&D_801EF568[D_801EF218][0x40], 10, D_80163C74);
    D_801EF23C->rotation.vz = effect->AnimationFrame * 64;
    RotMatrixYXZ(&D_801EF23C->rotation, &D_801EF23C->matrix);
    D_801EF23C->matrix.t[0] = effect->Pos.vx;
    D_801EF23C->matrix.t[1] = effect->Pos.vy;
    D_801EF23C->matrix.t[2] = effect->Pos.vz;
    D_801EF23C->scale.vx = D_801EF23C->scale.vy = D_801EF23C->scale.vz = 0x2000;
    ScaleMatrix(&D_801EF23C->matrix, &D_801EF23C->scale);
    CompMatrix(&D_801F1AC0, &D_801EF23C->matrix, &D_801EF23C->matrix);
    SetRotMatrix(&D_801EF23C->matrix);
    SetTransMatrix(&D_801EF23C->matrix);
    D_80163C74 = func_800D29D4(&D_801EF208, (u_long**)D_801EF568[D_801EF218], 10, D_80163C74);
    D_801EF23C->rotation.vz = -D_801EF23C->rotation.vz;
    RotMatrixYXZ(&D_801EF23C->rotation, &D_801EF23C->matrix);
    D_801EF23C->matrix.t[0] = -effect->Pos.vx;
    D_801EF23C->matrix.t[1] = effect->Pos.vy;
    D_801EF23C->matrix.t[2] = effect->Pos.vz;
    D_801EF23C->scale.vx = D_801EF23C->scale.vy = D_801EF23C->scale.vz = 0x2000;
    ScaleMatrix(&D_801EF23C->matrix, &D_801EF23C->scale);
    CompMatrix(&D_801F1AC0, &D_801EF23C->matrix, &D_801EF23C->matrix);
    SetRotMatrix(&D_801EF23C->matrix);
    SetTransMatrix(&D_801EF23C->matrix);
    D_80163C74 = func_800D29D4(&D_801EF208, (u_long**)D_801EF568[D_801EF218], 10, D_80163C74);
    AddPrims(&g_cDb->unk70[0xFFE], &D_801EF568[D_801EF218][0x43F], D_801EF568[D_801EF218]);
    AddPrim(&g_cDb->unk70[0xFFF], &D_801EF21C[D_801EF218]);
    D_801EF218 ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern MATRIX D_801EF250;
extern ModelRenderDesc D_801EF240;
void BattleAddDrawModePrim(u32* ot, s32 mode);
void func_801B4570(void) {
    KnightsData* effect;
    s32 frame;
    s32 scale;
    s32 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801EF250.m[2][1] = 0xF00;
        D_801EF250.m[0][0] = 0xF00;
        D_801EF250.m[1][2] = -0x7D0;
    } else {
        frame -= 0xA;
        if (frame < 0x5A) {
            scale = (frame << 0xC) / 0x5A;
            value = ((scale * 0x780) >> 0xC) + 0xF00;
            D_801EF250.m[2][1] = value;
            D_801EF250.m[0][0] = value;
            D_801EF250.m[1][2] = -(((scale * 0x3E8) >> 0xC) + 0x7D0);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801EF250);
    SetTransMatrix(&D_801EF250);
    BattleAddDrawModePrim(&g_cDb->unk4080[1], 0x20);
    D_80163C74 = func_800D29D4(&D_801EF240, (u_long**)&g_cDb->unk4080[1], 0, D_80163C74);
    BattleAddDrawModePrim(&g_cDb->unk4080[1], 0x40);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4708(void) {
    s32 frame;
    s32 fraction;
    Choco0Data* effect;

    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        fraction = (frame << 12) / 10;
        D_801EF270.color = 0x1000 - fraction;
    } else {
        frame -= 10;
        if (frame < 5) {
            D_801EF270.color = 0;
        } else {
            frame -= 5;
            if (frame < 10) {
                fraction = (frame << 12) / 10;
                D_801EF270.color = fraction;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801EF280->matrix);
    D_801EF280->matrix.t[0] = effect->Pos.vx;
    D_801EF280->matrix.t[1] = effect->Pos.vy;
    D_801EF280->matrix.t[2] = effect->Pos.vz;
    D_801EF280->scale.vx = effect->unk18;
    D_801EF280->scale.vz = 0x2000;
    D_801EF280->scale.vy = 0x2000;
    ScaleMatrix(&D_801EF280->matrix, &D_801EF280->scale);
    CompMatrix(&D_801F1AC0, &D_801EF280->matrix, &D_801EF280->matrix);
    SetRotMatrix(&D_801EF280->matrix);
    SetTransMatrix(&D_801EF280->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF270, (u_long**)&g_cDb->unk70[0], 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame + effect->StartFrame >= 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4708(void);

void func_801B48E8(void) {
    Choco0Data* particle;
    KnightsData* effect;
    s32 count;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        count = (((effect->AnimationFrame * 3) << 5) & 0xFF) + 0x60;
        if (count >= 0x100) {
            do {
                particle = (Choco0Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4708)];
                particle->StartFrame = (u16)effect->AnimationFrame;
                particle->Pos.vx = (rand() % 1000) + 0x1388;
                particle->Pos.vy = -0x4E20;
                particle->Pos.vz = (rand() % 20000) - 0x2710;
                particle->u.velocity.vx = (rand() % 64) + 0x40;
                if (rand() & 0x1000) {
                    particle->Pos.vx = -particle->Pos.vx;
                    particle->u.velocity.vx = -particle->u.velocity.vx;
                }
                count -= 0x100;
                particle->u.velocity.vy = 0x400;
                particle->u.velocity.vz = 0;
                particle->unk18 = (rand() % 12288) + 0x5000;
            } while (count >= 0x100);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4AE4(void) {
    KnightsData* effect;
    s32 frame;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        D_801EF2C4->rotation.vx = 0;
        D_801EF2C4->rotation.vy = 0x400;
        D_801EF2C4->rotation.vz = 0;
        RotMatrixYXZ(&D_801EF2C4->rotation, &D_801F1768);
        D_801F1768.t[0] = 0x3E8;
        D_801F1768.t[1] = 0x1388;
        D_801F1768.t[2] = 0;
        D_801EF2C4->scale.vz = 0x3800;
        D_801EF2C4->scale.vy = 0x3800;
        D_801EF2C4->scale.vx = 0x3800;
        ScaleMatrix(&D_801F1768, &D_801EF2C4->scale);
    }
    frame = effect->AnimationFrame;
    if (frame < 0xDA) {
        D_801EF284.color = 0;
    } else {
        frame -= 0xDA;
        if (frame < 0x2A) {
            progress = (frame << 12) / 42;
            D_801EF284.color = (u32)(progress * 3) >> 2;
        } else {
            frame -= 0x2A;
            // Preserve the target's dead negative-frame branch.
            if (frame < 0) {
                progress = 0x1000 - ((frame << 12) / 42);
                D_801EF284.color = (u32)(progress * 3) >> 2;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    CompMatrix(&D_801F1AC0, &D_801F1768, &D_801EF2C4->matrix);
    SetRotMatrix(&D_801EF2C4->matrix);
    SetTransMatrix(&D_801EF2C4->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF284, (u_long**)&g_cDb->unk70[0xFFE], 0, D_80163C74);
    CompMatrix(&D_801F1AC0, &D_801EF2A4, &D_801EF2C4->matrix);
    SetRotMatrix(&D_801EF2C4->matrix);
    SetTransMatrix(&D_801EF2C4->matrix);
    BattleAddDrawModePrim(&g_cDb->unk70[0xFFD], 0x20);
    D_80163C74 = func_800D29D4(&D_801EF294, (u_long**)&g_cDb->unk70[0xFFD], 0, D_80163C74);
    BattleAddDrawModePrim(&g_cDb->unk70[0xFFD], 0x40);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        progress = (effect->AnimationFrame << 12) / 260;
        D_801F1768.t[1] = 0x1388;
        D_801F1768.t[2] = 0;
        D_801F1768.t[0] = (-(progress * 0x7D0) >> 12) + 0x3E8;
    }
}

void func_801B4DD4(void) {
    CVECTOR colors[2];
    KnightsData* effect;
    s32 frame;
    s32 fraction;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 218) {
        frame -= 218;
        if (frame < 42) {
            fraction = (frame << 12) / 42;
            fraction = (fraction * 3072) >> 12;
            SetFarColor(0, 0, 0);
            DpqColor(&D_801EF398, fraction, &colors[0]);
            DpqColor(&D_801EF39C, fraction, &colors[1]);
            *(u32*)&D_801EF2C8[D_801EF3A0].r0 = (*(u32*)&colors[0] & 0xFFFFFF) | 0x60000000;
            *(u32*)&D_801EF308[D_801EF3A0].r2 = *(u32*)&D_801EF308[D_801EF3A0].r3 = *(u32*)&D_801EF350[D_801EF3A0].r0 =
                *(u32*)&D_801EF350[D_801EF3A0].r1 = (*(u32*)&colors[1] & 0xFFFFFF) | 0x3A000000;
        } else {
            frame -= 42;
            if (frame < 15) {
                fraction = 4096 - (frame << 12) / 15;
                fraction = (fraction * 3072) >> 12;
                SetFarColor(0, 0, 0);
                DpqColor(&D_801EF398, fraction, &colors[0]);
                DpqColor(&D_801EF39C, fraction, &colors[1]);
                *(u32*)&D_801EF2C8[D_801EF3A0].r0 = (*(u32*)&colors[0] & 0xFFFFFF) | 0x60000000;
                *(u32*)&D_801EF308[D_801EF3A0].r2 = *(u32*)&D_801EF308[D_801EF3A0].r3 =
                    *(u32*)&D_801EF350[D_801EF3A0].r0 = *(u32*)&D_801EF350[D_801EF3A0].r1 =
                        (*(u32*)&colors[1] & 0xFFFFFF) | 0x3A000000;
            } else {
                frame -= 15;
                if (frame < 95) {
                    if (frame == 0) {
                        for (i = 0; i < 2; i++) {
                            *(u32*)&D_801EF2C8[i].r0 = *(u32*)&D_801EF398 | 0x60000000;
                            *(u32*)&D_801EF308[i].r2 = *(u32*)&D_801EF308[i].r3 = *(u32*)&D_801EF350[i].r0 =
                                *(u32*)&D_801EF350[i].r1 = *(u32*)&D_801EF39C | 0x3A000000;
                        }
                    }
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
    }
    AddPrim(&g_cDb->unk70[0xFFF], &D_801EF2C8[D_801EF3A0]);
    D_801EF3BC->matrix = D_801F1AC0;
    BattleMatrixOrthonormalize(&D_801EF3BC->matrix);
    D_801EF3BC->scale.vx = D_801EF3BC->scale.vy = D_801EF3BC->scale.vz = 0x3800;
    ScaleMatrix(&D_801EF3BC->matrix, &D_801EF3BC->scale);
    SetRotMatrix(&D_801EF3BC->matrix);
    SetTransMatrix(&D_801EF3BC->matrix);
    RotTransPers3(&D_801EF3A4, &D_801EF3AC, &D_801EF3B4, &D_801EF3BC->sxy[0], &D_801EF3BC->sxy[1], &D_801EF3BC->sxy[2],
                  &D_801EF3BC->p, &D_801EF3BC->flag);
    D_801EF308[D_801EF3A0].y0 = D_801EF308[D_801EF3A0].y1 = D_801EF3BC->sxy[1].vy;
    D_801EF308[D_801EF3A0].y2 = D_801EF308[D_801EF3A0].y3 = D_801EF3BC->sxy[0].vy;
    D_801EF350[D_801EF3A0].y0 = D_801EF350[D_801EF3A0].y1 = D_801EF3BC->sxy[0].vy;
    D_801EF350[D_801EF3A0].y2 = D_801EF350[D_801EF3A0].y3 = D_801EF3BC->sxy[2].vy;
    AddPrim(&g_cDb->unk70[0xFFC], &D_801EF308[D_801EF3A0]);
    AddPrim(&g_cDb->unk70[0xFFC], &D_801EF350[D_801EF3A0]);
    D_801EF3A0 ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern SpriteRenderDesc D_801EF3C0;
extern u32 D_801EF3CC;
void func_801B5238(void) {
    KnightsData* effect;
    s32 frame;
    s32 t;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 10) {
        t = (frame << 12) / 10;
        SetFarColor(0, 0, 0);
        DpqColor(&D_801EF3CC, 0x1000 - t, &D_801EF3C0.color);
    } else {
        frame -= 10;
        if (frame < 10) {
            *(u32*)&D_801EF3C0.color = 0x2E808080;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    func_801B0068((SVECTOR*)&effect->Amplitude, (s16)effect->unk18, 0);
    D_80163C74 = func_800D4D90(&D_801EF3C0, (u_long**)&g_cDb->unk70[0], 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame += 1;
        effect->Amplitude += effect->unk0C;
        effect->AttackFrames += effect->unk0E;
        effect->HoldFrames += effect->unk10;
    }
}

extern VahamutRotMatrix* D_801EF3D0;
extern SVECTOR D_801EEDF8;

void func_801B5390(void) {
    KnightsData* effect;
    KnightsData* slot;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 3; i++) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B5238)];
            D_801EF3D0->rot.vx = rand() & 0xFFF;
            D_801EF3D0->rot.vy = -0x400;
            D_801EF3D0->rot.vz = rand() % 768;
            RotMatrixYXZ(&D_801EF3D0->rot, &D_801EF3D0->matrix);
            D_801EF3D0->rot.vx = rand() % 2000 + 3000;
            D_801EF3D0->rot.vy = 0;
            D_801EF3D0->rot.vz = 0;
            ApplyMatrixSV(&D_801EF3D0->matrix, &D_801EF3D0->rot, &D_801EF3D0->rot);
            slot->Amplitude = (u16)D_801EEDF8.vx + (u16)D_801EF3D0->rot.vx;
            slot->AttackFrames = (u16)D_801EEDF8.vy + (u16)D_801EF3D0->rot.vy;
            slot->HoldFrames = (u16)D_801EEDF8.vz + (u16)D_801EF3D0->rot.vz;
            slot->unk0C = -D_801EF3D0->rot.vx / 20;
            slot->unk0E = -D_801EF3D0->rot.vy / 20;
            slot->unk10 = -D_801EF3D0->rot.vz / 20;
            *(s16*)&slot->unk18 = rand() % 768 + 768;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 22) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801EEDF8;
extern ModelRenderDesc D_801EF3D4;
void func_801B5604(void) {
    KnightsData* effect;
    s32 frame;
    s32 scale;
    s32 t;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 37) {
        t = (frame << 0xC) / 37;
        scale = (t << 0xB) >> 0xC;
    } else {
        frame -= 37;
        if (frame < 10) {
            t = (frame << 0xC) / 10;
            scale = (((t * 3) << 0xB) >> 0xC) + 0x800;
        } else {
            frame -= 10;
            if (frame < 15) {
                t = (frame << 0xC) / 15;
                scale = (-((t * 3) << 0xB) >> 0xC) + 0x2000;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    func_801B0068(&D_801EEDF8, (s16)scale, 0);
    D_80163C74 = func_800D29D4(&D_801EF3D4, (u_long**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

POLY_G3* func_801B577C(void) {
    s32 p;
    s32 flag;
    POLY_G3* packet;

    packet = D_80163C74;
    RotTransPers3(&D_801EF3E4[0], &D_801EF3E4[1], &D_801EF3E4[2], &packet->x0, &packet->x1, &packet->x2, &p, &flag);
    packet->tag = 0x06000000;
    PSYZ_TAG_WORD(packet, 0x06000000);
    D_80163C74 = packet + 1;
    return packet;
}

extern VahamutProjectedTransform* D_801EF3FC;
extern VahamutProjectedTransform* D_801EF494;

void func_801B57F4(void) {
    Choco0Data* effect;
    POLY_G3* packet;
    s32 frame;
    s32 index;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        progress = (frame << 0xC) / 5;
        D_801EF3FC->scale.vx = (effect->unk18 * progress) >> 0xC;
    } else {
        frame -= 5;
        if (frame < 5) {
            D_801EF3FC->scale.vx = effect->unk18;
        } else {
            frame -= 5;
            if (frame < 5) {
                progress = (frame << 0xC) / 5;
                D_801EF3FC->scale.vx = (effect->unk18 * (0x1000 - progress)) >> 0xC;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    SetRotMatrix(&D_801F1AC0);
    SetTransMatrix(&D_801F1AC0);
    D_801EF3FC->depth = RotTransPers(&effect->Pos, (long*)&D_801EF3FC->sxy, &D_801EF3FC->p, &D_801EF3FC->flag);
    RotMatrixYXZ(&effect->u.velocity, &D_801EF3FC->matrix);
    ReadGeomOffset(&D_801EF3FC->offX, &D_801EF3FC->offY);
    D_801EF3FC->matrix.t[0] = D_801EF3FC->sxy.vx - D_801EF3FC->offX;
    D_801EF3FC->matrix.t[1] = D_801EF3FC->sxy.vy - D_801EF3FC->offY;
    D_801EF3FC->matrix.t[2] = ReadGeomScreen();
    D_801EF3FC->scale.vz = 0x1000;
    D_801EF3FC->scale.vy = 0x1000;
    ScaleMatrix(&D_801EF3FC->matrix, &D_801EF3FC->scale);
    SetRotMatrix(&D_801EF3FC->matrix);
    SetTransMatrix(&D_801EF3FC->matrix);
    packet = func_801B577C();
    *(u32*)&packet->r0 = 0x32808080;
    *(u32*)&packet->r2 = 0x32808040;
    *(u32*)&packet->r1 = 0x32808040;
    index = D_801EF3FC->depth >> 2;
    AddPrim(&g_cDb->unk70[index - 0x20], packet);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->u.velocity.vz = (u16)effect->u.velocity.vz + effect->unk1A;
    }
}

extern s32 D_801F1788;
void func_801B5A48(void) {
    Choco0Data* effect;
    Choco0Data* particle;
    s32 count;
    s32 velocity;
    s16 frame;
    s32 c;
    s32 unused[2];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        c = (effect->AnimationFrame << 7) & 0xFF;
        count = c + 0x80;
        if (c) {
            do {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B57F4)];
                particle->StartFrame = (u16)effect->AnimationFrame;
                particle->Pos = D_801EEDF8;
                particle->u.velocity.vy = 0;
                particle->u.velocity.vx = 0;
                velocity = (rand() & 0x7FF) + 0x400;
                velocity += D_801F1788;
                D_801F1788 = velocity;
                particle->u.velocity.vz = velocity;
                particle->unk1A = (rand() % 32) + 0x20;
                if (rand() & 0x800) {
                    particle->unk1A = -(u16)particle->unk1A;
                }
                particle->unk18 = (rand() % 4096) + 0x800;
                count -= 0x100;
            } while (count >= 0x100);
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x1B) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801EF400;
extern VahamutProjectedTransform* D_801EF410;
extern MATRIX D_801F1AE0;

void func_801B5BD8(void) {
    Choco0Data* effect;
    s32 angle;
    s32 scale;
    s32 posVz;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 10) {
        angle = func_801B16E4((effect->AnimationFrame << 0xC) / 10, 0x1FF);
        scale = ((angle << 0xA) >> 0xC) + 0x400;
        D_801EF410->scale.vz = scale;
        D_801EF410->scale.vy = scale;
        D_801EF410->scale.vx = scale;
        D_801EF400.color = angle;
    } else {
        effect->StartFrame = -1;
        return;
    }
    RotMatrixYXZ(&effect->u.velocity, &D_801EF410->matrix);
    D_801EF410->matrix.t[0] = effect->Pos.vx;
    D_801EF410->matrix.t[1] = effect->Pos.vy;
    posVz = effect->Pos.vz;
    D_801EF410->matrix.t[2] = posVz;
    ScaleMatrix(&D_801EF410->matrix, &D_801EF410->scale);
    CompMatrix(&D_801F1AE0, &D_801EF410->matrix, &D_801EF410->matrix);
    CompMatrix(&D_801F1AC0, &D_801EF410->matrix, &D_801EF410->matrix);
    SetRotMatrix(&D_801EF410->matrix);
    SetTransMatrix(&D_801EF410->matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF400, (u_long**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->u.velocity.vz = (u16)effect->u.velocity.vz + 0x80;
    }
}

void func_801B5D80(void) {
    MATRIX* matrix;
    KnightsData* effect;
    KnightsData* particle;
    u_long** primitiveList;
    s32 frame;
    s32 fraction;
    s32 progress;
    s32 scale;
    s32 offset;
    s32 remaining;
    s32 offsetStep;
    s32 primitiveCount;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 4) {
        fraction = (frame << 12) / 4;
        progress = (fraction * 0x7B0C) >> 12;
        D_801EF424.m[2][2] = -(progress << 12) / 9000;
        if (D_80062D98 == 0) {
            // Fixed-point emission rate with the fractional-frame remainder.
            remaining = ((0x200 * frame) & 0xFF) + 0x200;
            offset = progress - 0x1F4;
            offsetStep = 0xF61;
            while (remaining >= 0x100) {
                remaining -= 0x100;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B5BD8)];
                particle->Amplitude = 0;
                particle->AttackFrames = 0;
                particle->HoldFrames = offset;
                particle->unk0C = 0;
                particle->unk0E = 0;
                particle->unk10 = rand() & 0xFFF;
                offset -= offsetStep;
            }
        }
        primitiveCount = 0xC;
        primitiveList = g_cDb->unk70;
    } else {
        frame -= 4;
        if (frame < 0x23) {
            primitiveCount = 0xC;
            primitiveList = g_cDb->unk70;
        } else {
            frame -= 0x23;
            if (frame < 0x28) {
                fraction = func_801B16E4((frame << 12) / 40, 0x180);
                scale = ((fraction * 0x2B00) >> 12) + 0x500;
                D_801EF424.m[1][1] = scale;
                D_801EF424.m[0][0] = -scale;
                primitiveCount = 0;
                primitiveList = &g_cDb->unk70[2];
            } else {
                frame -= 0x28;
                if (frame >= 0x1E) {
                    effect->StartFrame = -1;
                    return;
                }
                primitiveCount = 0;
                primitiveList = &g_cDb->unk70[2];
            }
        }
    }
    CompMatrix(&D_801F1AE0, &D_801EF424, D_801EF444);
    matrix = D_801EF444;
    matrix->t[0] += D_801EEDF8.vx;
    matrix->t[1] = matrix->t[1] + (D_801EEDF8.vy + 0x5DC);
    matrix->t[2] = matrix->t[2] + (D_801EEDF8.vz + 0x1D4C);
    CompMatrix(&D_801F1AC0, matrix, matrix);
    SetRotMatrix(D_801EF444);
    SetTransMatrix(D_801EF444);
    D_80163C74 = func_800D29D4(&D_801EF414, primitiveList, primitiveCount, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B606C(void) {
    VahamutBlueData* effect;
    ModelRenderDesc* desc;
    MATRIX* matrix;
    SVECTOR* rotation;
    SVECTOR* rotationY;
    SVECTOR* rotationZ;
    s16 frame;
    s16 scale;
    s32 elapsed;
    s32 angle;

    effect = (VahamutBlueData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0x14) {
        D_801EF448.color = 0;
    } else {
        elapsed = frame - 0x14;
        if (elapsed < 10) {
            angle = (elapsed << 12) / 10;
            D_801EF448.color = angle;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->transform->rotation, &D_801EF458->matrix);
    D_801EF458->matrix.t[0] = effect->Amplitude;
    D_801EF458->matrix.t[1] = effect->AttackFrames;
    D_801EF458->matrix.t[2] = effect->HoldFrames;
    scale = effect->transform->scale.vz;
    D_801EF458->scale.vz = scale;
    D_801EF458->scale.vy = scale;
    D_801EF458->scale.vx = scale;
    ScaleMatrix(&D_801EF458->matrix, &D_801EF458->scale);
    matrix = &D_801EF458->matrix;
    CompMatrix(&D_801F1AC0, matrix, matrix);
    SetRotMatrix(&D_801EF458->matrix);
    SetTransMatrix(&D_801EF458->matrix);
    SetFarColor(0, 0, 0);
    desc = &D_801EF448;
    desc->model = (s32*)D_801D8EA0[effect->StartFrame];
    D_80163C74 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Amplitude = (u16)effect->Amplitude + (u16)effect->unk0C;
        effect->AttackFrames = (u16)effect->AttackFrames + (u16)effect->unk0E;
        effect->HoldFrames = (u16)effect->HoldFrames + (u16)effect->unk10;
        effect->unk0C = ((effect->unk0C * 0x1F) >> 5) + effect->unk14;
        effect->unk0E = (s16)((effect->unk0E * 0x1F) >> 5);
        effect->unk10 = ((effect->unk10 * 0x1F) >> 5) + effect->unk18;
        angle = func_801B16E4((effect->AnimationFrame << 12) / 30, -0x2E0);
        rotation = &effect->transform->rotation;
        rotation->vx = (u16)rotation->vx + ((angle * 0x312) >> 12);
        // Preserve the target's self-store of the Y rotation.
        rotationY = &effect->transform->rotation;
        rotationY->vy = (s16)(u16)rotationY->vy;
        rotationZ = &effect->transform->rotation;
        rotationZ->vz = (u16)rotationZ->vz + ((angle * 0x25) >> 12);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B6334(void) {
    KnightsData* effect;
    VahamutParticleData* particle;
    VahamutTrailData* trail;
    s32 i;
    s32 randomValue;
    s32 speed;
    s32 color;
    s32 colorResult;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        i = 0;
        do {
            particle = (VahamutParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B606C)];
            particle->StartFrame = rand() % 3;
            randomValue = rand();
            particle->AttackFrames = 0;
            particle->Amplitude = (randomValue % 6000) - 0xBB8;
            particle->HoldFrames = (rand() % 6000) - 0xBB8;
            D_801EF460->vx = D_801EEDF8.vx - particle->Amplitude;
            D_801EF460->vy = D_801EEDF8.vy - particle->AttackFrames;
            D_801EF460->vz = D_801EEDF8.vz - particle->HoldFrames;
            while (((u32)(D_801EF460->vx + 0x4000) > 0x8000U) || ((u32)(D_801EF460->vy + 0x4000) > 0x8000U) ||
                   ((u32)(D_801EF460->vz + 0x4000) > 0x8000U)) {
                D_801EF460->vx >>= 1;
                D_801EF460->vy >>= 1;
                D_801EF460->vz >>= 1;
            }
            VectorNormal(D_801EF460, D_801EF460);
            speed = (rand() % 200) + 0x12C;
            particle->unk0C = (speed * D_801EF460->vx) >> 12;
            particle->unk0E = (speed * D_801EF460->vy) >> 12;
            particle->unk10 = (speed * D_801EF460->vz) >> 12;
            speed = (rand() % 30) + 0x46;
            particle->unk14 = (-D_801EF460->vx * speed) >> 12;
            particle->unk16 = 0;
            particle->unk18 = (-D_801EF460->vz * speed) >> 12;
            color = rand();
            trail = D_801EF45C;
            colorResult = color % 0x100;
            i++;
            trail->unk10 = colorResult + 0x20;
            particle->unk1C = trail;
        } while (i <= 0);
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B66C8(void) {
    KnightsData* effect;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 0xF) {
        D_801EF464.color = 0;
    } else if (effect->AnimationFrame - 0xF < 0xF) {
        D_801EF464.color = ((effect->AnimationFrame - 0xF) << 0xC) / 15;
    } else {
        effect->StartFrame = -1;
        return;
    }
    angle = func_801B16E4((effect->AnimationFrame << 0xC) / 30, -0x210);
    func_801B0068(&D_801EF474, (s16)((((angle * 75) << 8) >> 12) + 0x500), 0);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EF464, (u_long**)&g_cDb->unk70[0xFFC], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

s32 func_801B6828(s32 arg0) {
    s32 n = -(arg0 * 5000);
    return n / -20000;
}

void func_801B6868(void) {
    KnightsData* effect;
    u8* rotationBytes;
    s16 scale;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EF48C->rotation.vx = ((u8*)&effect->unk14)[0] << 4;
    D_801EF48C->rotation.vy = ((u8*)&effect->unk14)[1] << 4;
    D_801EF48C->rotation.vz = ((u8*)&effect->unk14)[2] << 4;
    RotMatrixYXZ(&D_801EF48C->rotation, &D_801EF48C->matrix);
    D_801EF48C->matrix.t[0] = effect->Amplitude + func_801B6828(effect->AttackFrames);
    D_801EF48C->matrix.t[1] = effect->AttackFrames;
    D_801EF48C->matrix.t[2] = effect->HoldFrames;
    scale = effect->unk18;
    D_801EF48C->scale.vz = scale;
    D_801EF48C->scale.vy = scale;
    D_801EF48C->scale.vx = scale;
    ScaleMatrix(&D_801EF48C->matrix, &D_801EF48C->scale);
    CompMatrix(&D_801F1AC0, &D_801EF48C->matrix, &D_801EF48C->matrix);
    SetRotMatrix(&D_801EF48C->matrix);
    SetTransMatrix(&D_801EF48C->matrix);
    D_801EF47C.model = D_801D8EA0[effect->StartFrame];
    D_80163C74 = func_800D29D4(&D_801EF47C, (u_long**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AttackFrames = (u16)effect->AttackFrames + (u16)effect->unk0E;
        if (effect->AttackFrames >= 0) {
            effect->StartFrame = -1;
        } else {
            nextFrame = (u16)effect->AnimationFrame + 1;
            effect->unk0E = ((effect->unk0E * 63) >> 6) + 0x3C;
            effect->AnimationFrame = nextFrame;
            rotationBytes = (u8*)&effect->unk14;
            rotationBytes[0] += 1;
            rotationBytes[1] += 8;
            rotationBytes[2] += 0x10;
        }
    }
}

void func_801B6868(void);
void func_801B6A2C(void) {
    KnightsData* effect;
    KnightsData* child;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        for (i = 0; i < 6; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B6868)];
            child->StartFrame = rand() % 3;
            child->Amplitude = rand() % 4000 - 2000;
            child->AttackFrames = -20000;
            child->HoldFrames = rand() % 4000 - 2000;
            child->unk0E = rand() % 100;
            *(s16*)&child->unk18 = rand() % 496 + 80;
            child->unk14 = rand() & 0xFFFFFF;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame >= 10) {
            effect->StartFrame = -1;
        }
    }
}

// 8 bytes with alignment 1: a copy of one compiles to lwl/lwr pairs
typedef struct {
    u8 bytes[8];
} Block;

extern SVECTOR* D_801EF490;

void func_801B6C18(void) {
    KnightsData* effect;
    BattleModel* model;
    s32 frame;
    s32 t;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[effect->StartFrame];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            effect->Amplitude = (u16)model->rootTrans.vx;
            effect->AttackFrames = (u16)model->rootTrans.vy;
            effect->HoldFrames = (u16)model->rootTrans.vz;
        }
        frame = effect->AnimationFrame;
        if (frame < 45) {
            t = (frame << 12) / 45;
            model->rootTrans.vy = (-(t * 5000)) >> 12;
        } else {
            frame -= 45;
            if (frame < 100) {
                t = (frame << 12) / 100;
                model->rootTrans.vy = (-(t * 20000)) >> 12;
            } else {
                frame -= 100;
                if (frame < 320) {
                    if (frame == 0) {
                        model->rootTrans.vy = 0;
                    }
                } else {
                    frame -= 320;
                    if (frame >= 30) {
                        frame -= 30;
                        if (frame < 40) {
                            if (frame == 0) {
                                effect->unk0E = 0;
                                model->rootTrans.vy -= 20000;
                            }
                            if (model->rootTrans.vy >= 0) {
                                model->rootTrans.vy = 0;
                            } else {
                                model->rootTrans.vy += effect->unk0E;
                                effect->unk0E = (effect->unk0E * 63 >> 6) + 60;
                                D_801EF490->vx = func_801B6828(model->rootTrans.vy);
                                D_801EF490->vy = 0;
                                D_801EF490->vz = 0;
                                ApplyMatrixSV(&D_801EEDD8, D_801EF490, D_801EF490);
                                model->rootTrans.vx = (u16)effect->Amplitude + D_801EF490->vx;
                                model->rootTrans.vz = (u16)effect->HoldFrames + D_801EF490->vz;
                            }
                        } else {
                            *(Block*)&model->rootTrans = *(Block*)&effect->Amplitude;
                            effect->StartFrame = -1;
                            return;
                        }
                    }
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B6EAC(s32 target, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(func_801B6C18)].StartFrame = target;
}

void func_801B6EF4(void) {
    KnightsData* effect;
    POLY_G3* packet;
    s32 frame;
    s32 progress;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        s32 amplitude = *(s16*)&effect->unk18;

        progress = (frame << 12) / 5;
        D_801EF494->scale.vx = (amplitude * progress) >> 12;
    } else {
        frame -= 5;
        // Keep the target's dead negative-frame if.
        if (frame < 0) {
            D_801EF494->scale.vx = *(s16*)&effect->unk18;
        } else if (frame < 5) {
            s32 amplitude = *(s16*)&effect->unk18;

            progress = (frame << 12) / 5;
            D_801EF494->scale.vx = (amplitude * (0x1000 - progress)) >> 12;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801F1AC0);
    SetTransMatrix(&D_801F1AC0);
    D_801EF494->depth =
        RotTransPers((SVECTOR*)&effect->Amplitude, (long*)&D_801EF494->sxy, &D_801EF494->p, &D_801EF494->flag);
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, &D_801EF494->matrix);
    ReadGeomOffset(&D_801EF494->offX, &D_801EF494->offY);
    D_801EF494->matrix.t[0] = D_801EF494->sxy.vx - D_801EF494->offX;
    D_801EF494->matrix.t[1] = D_801EF494->sxy.vy - D_801EF494->offY;
    D_801EF494->matrix.t[2] = ReadGeomScreen();
    D_801EF494->scale.vz = 0x1000;
    D_801EF494->scale.vy = 0x1000;
    ScaleMatrix(&D_801EF494->matrix, &D_801EF494->scale);
    SetRotMatrix(&D_801EF494->matrix);
    SetTransMatrix(&D_801EF494->matrix);
    packet = func_801B577C();
    *(u32*)&packet->r0 = 0x32808080;
    *(u32*)&packet->r2 = 0x32208080;
    *(u32*)&packet->r1 = 0x32208080;
    AddPrim(&g_cDb->unk70[0xFFD], packet);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame + effect->StartFrame >= 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B712C(void) {
    s32 count;
    KnightsData* effect;
    KnightsData* particle;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        // Fixed-point emission rate with the fractional-frame remainder.
        count = ((0x100 * effect->AnimationFrame) & 0xFF) + 0x100;
        if (count >= 0x100) {
            do {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B6EF4)];
                particle->StartFrame = effect->AnimationFrame;
                particle->Amplitude = -5000;
                particle->AttackFrames = -20000;
                particle->HoldFrames = 0;
                particle->unk0E = 0;
                particle->unk0C = 0;
                particle->unk10 = (rand() % 2048) - 0x200;
                *(s16*)&particle->unk18 = (rand() % 4096) + 0x800;
                count -= 0x100;
            } while (count >= 0x100);
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7254(void) {
    s32 i;
    s32 off;
    u8* p;

    i = 0;
    if (D_801EF498 == 0) {
        p = D_80151909;
        for (; i < 10; i++) {
            if ((D_801F1ABC >> i) & 1) {
                D_801F1AB0[i] = *p;
                *p |= 0x10;
            }
            p += 0xB9C;
        }
    } else {
        off = 0;
        for (; i < 10; i++) {
            if ((D_801F1ABC >> i) & 1) {
                D_80151909[off] = D_801F1AB0[i];
            }
            off += 0xB9C;
        }
    }
    D_801EF498 ^= 1;
}

void func_801B7340(void) {
    KnightsData* effect;
    BattleModel* model;
    s16* event;
    s32 frame;
    s32 progress;
    s32 displacement;
    s16 positionZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0xCF) {
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
            return;
        }
        frame -= 0xCF;
        if (frame < 0x6E) {
            if (frame == 0) {
                event = BattleEventQueuePush(1);
                ApplyMatrixSV(&D_801EEDD8, &D_801EF49C, D_801EF4A8);
                event[2] = (s16)((u16)D_801EF4A8->vx + (u16)D_801EEDD8.t[0]);
                event[3] = (s16)((u16)D_801EF4A8->vy + (u16)D_801EEDD8.t[1]);
                event[4] = (s16)((u16)D_801EF4A8->vz + (u16)D_801EEDD8.t[2]);
                event[8] = D_801EEDD0.vy + 0x800;
            }
            progress = func_801B16E4((frame << 12) / 110, 0x3E0);
            D_801EF49C.vy = ((progress * 0x2BC0) >> 12) - 0x2710;
        } else {
            frame -= 0x6E;
            if (frame >= 0x70) {
                frame -= 0x70;
                if (frame < 0xF) {
                    progress = func_801B16E4((frame << 12) / 15, 0x1C0);
                    displacement = -(progress * 0x1F40) >> 12;
                    positionZ = displacement - 0x2710;
                    D_801EF49C.vy = 0x4B0;
                    D_801EF49C.vx = 0;
                    D_801EEDF8.vx = 0;
                    D_801EEDF8.vy = -0x5DC;
                    D_801EF49C.vz = positionZ;
                    D_801EEDF8.vz = displacement - 0x1D4C;
                } else {
                    frame -= 0xF;
                    if (frame < 0x4B) {
                        if (frame == 0x4A) {
                            BattleEventQueuePush(2);
                        }
                    } else {
                        effect->StartFrame = -1;
                        return;
                    }
                }
            }
        }
        ApplyMatrixSV(&D_801EEDD8, &D_801EF49C, D_801EF4A8);
        model = D_801EF4A4;
        model->rootTrans.vx = (s16)((u16)D_801EF4A8->vx + (u16)D_801EEDD8.t[0]);
        model->rootTrans.vy = (s16)((u16)D_801EF4A8->vy + (u16)D_801EEDD8.t[1]);
        model->rootTrans.vz = (s16)((u16)D_801EF4A8->vz + (u16)D_801EEDD8.t[2]);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B7610(void) {
    KnightsData* effect;
    KnightsData* child;
    s16* event;
    s32 frame;
    s32 targetIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801EEDD8, &D_801F1AC0);
    if (D_80062D98 != 0) {
        return;
    }
    frame = effect->AnimationFrame;
    if (frame < 5) {
        if (frame == 0) {
            D_800F5B74 = 0;
        }
        if (frame == 4) {
            func_801B2A1C();
        }
    } else if ((frame -= 5) < 10) {
        if (frame == 0) {
            BattleEffectRegister(func_801B3600);
            event = BattleEventQueuePush(7);
            event[8] = 5;
            ((u32*)event)[3] = (u32)&D_801B7DD4;
            func_801B29A8(0x32, 0, 0x14, 0);
        }
        if (frame == 5) {
            D_800F5B70 = 0;
            D_800F5B71 = 0;
            D_800F5B72 = 0;
            BattleFixedPointRampUpdateInit(0x800, 0x19);
        }
        if (frame == 0) {
            BattleAkaoCommand(0x22, 0x40, 0x288, 0x289, 0x28A);
        }
    } else if ((frame -= 10) < 10) {
        if (frame == 9) {
            MagicAnimationRegister(0x3F0, 0, 0, func_801B6EAC);
            func_801B7254();
        }
    } else if ((frame -= 10) < 0x19) {
        if (frame == 0) {
            BattleEffectRegister(func_801B3028);
            BattleEffectRegister(func_801B3804);
            BattleEffectRegister(func_801B3B84);
            func_801B29A8(0x64, 0, 0x2D, 0);
        }
    } else if ((frame -= 0x19) < 0x14) {
        if (frame == 0x12) {
            func_800C610C();
            BattleSetLoadTimToVram(&D_801B7DD4, 0, 0, 0);
            D_800F8380 |= 7;
        }
    } else if ((frame -= 0x14) < 0x64) {
        if (frame == 0) {
            BattleEffectRegister(func_801B3E50);
            BattleEffectRegister(func_801B4570);
            event = BattleEventQueuePush(7);
            event[8] = 6;
            ((u32*)event)[3] = (u32)&D_801B7DD4;
        }
        if (frame == 0xF) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3F90)];
            child->Amplitude = 0x2580;
            child->AttackFrames = -0x4E20;
            child->HoldFrames = 0;
            child->unk10 = 0;
            child->unk0E = 0;
            child->unk0C = 0;
            *(s16*)&child->unk18 = 0x1F00;
        }
        if (frame == 0x1E) {
            BattleEffectRegister(func_801B48E8);
        }
        if (frame == 0x50) {
            func_800D5138(0xA);
        }
        if (frame == 0x5A) {
            D_800F5B74 = 0;
            D_800F8380 |= 7;
        }
        if (frame == 0x62) {
            func_800C610C();
            BattleSetLoadTimToVram((u_long*)(D_801B7DD8 - 1 + D_801B7DD8[0]), 0, 0, 0);
            BattleSetLoadTimToVram((u_long*)(D_801B7DD8 - 1 + D_801B7DDC), 0, 0, 0);
        }
    } else if ((frame -= 0x64) < 0x37) {
        if (frame == 0) {
            BattleFixedPointRampReconfigure(0xF);
            BattleEffectRegister(func_801B4AE4);
            BattleEffectRegister(func_801B4DD4);
            BattleAkaoCommand(0x22, 0x40, 0x28B, 0x28C, 0x28D);
        }
    } else {
        frame -= 0x37;
        if (frame >= 0xA3) {
            frame -= 0xA3;
            if (frame < 0x2A) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B5390);
                    BattleEffectRegister(func_801B5604);
                    BattleEffectRegister(func_801B5A48);
                    BattleAkaoCommand(0x22, 0x40, 0x28E, 0x28F, 0x290);
                }
            } else if ((frame -= 0x2A) < 0xF) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B5D80);
                }
            } else if ((frame -= 0xF) < 0x2D) {
                if (frame == 0) {
                    BattleEffectRegister(func_801B6334);
                }
            } else {
                frame -= 0x2D;
                if (frame >= 0x1E) {
                    frame -= 0x1E;
                    if (frame < 0x28) {
                        if (frame == 0) {
                            BattleEffectRegister(func_801B66C8);
                            BattleEffectRegister(func_801B6A2C);
                            BattleEffectRegister(func_801B712C);
                        }
                        if (frame == 0x14) {
                            func_800D5138(0xA);
                        }
                        if (frame == 0x27) {
                            D_800F8380 &= 0xF8;
                            func_801B7254();
                        }
                        if (frame == 0) {
                            BattleAkaoCommand(0x22, 0x40, 0x291, 0x292, 0x293);
                        }
                    } else if ((frame -= 0x28) <= 0) {
                        if (frame == 0) {
                            BattleFixedPointRampReconfigure(0xA);
                        }
                    } else {
                        targetIndex = 0;
                        ((void (*)(u8))func_8001C3C4)(D_80154779);
                        do {
                            if (((s32)D_801F1ABC >> targetIndex) & 1) {
                                func_800D5774(targetIndex);
                            }
                            targetIndex++;
                        } while (targetIndex < 0xA);
                        D_800F8380 = 0;
                        effect->StartFrame = -1;
                        return;
                    }
                }
            }
        }
    }
    effect->AnimationFrame++;
}
void func_801B7C4C(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    MATRIX* sceneMatrix;

    BattleSetLoadTimToVram(&D_801B7DD4, 0, 0, 0);
    D_801F1ABC = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801EEDD0.vy = 0x800;
    }
    sceneMatrix = &D_801EEDD8;
    RotMatrixYXZ(&D_801EEDD0, sceneMatrix);
    D_801EEDD8.t[2] = center.vz;
    center.vx = -0x15;
    center.vz = 0;
    center.vy = 0;
    RotMatrixYXZ(&center, &D_801F1AE0);
    D_801F1AE0.t[0] = D_801EEDF8.vx;
    D_801F1AE0.t[1] = D_801EEDF8.vy;
    D_801F1AE0.t[2] = D_801EEDF8.vz;
    BattleEffectRegister(func_801B7340);
    if (rand() & 0x100) {
        func_801B2808(D_801EEE6C, sceneMatrix, callbackArg);
    } else {
        func_801B2808(D_801EEFC0, sceneMatrix, callbackArg);
    }
    BattleEffectRegister(func_801B7610);
    D_800F8380 |= 8;
    ((void (*)(s32))func_8001C3C4)(D_80154779);
}
