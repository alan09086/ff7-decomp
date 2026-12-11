//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>

typedef struct {
    s16 Mode;
    s16 Frames;
    s32 Progress;
    s32 Step;
    s16 Actor;
    s16 Bone;
    SVECTOR Pos;
    SVECTOR Start;
    SVECTOR Velocity;
    s16 Ease;
    s16 Amplitude;
} KnightsCameraState; // size:0x2C

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    char pad04[8];
    s16* Script;
    MATRIX* Matrix;
    char pad14[12];
} KnightsCameraEffect;

typedef struct {
    DVECTOR DrawOffset;
    KnightsCameraState Camera;
} KnightsCameraConfig;

extern u8 D_801517F0[0x4E];
extern s32 D_801EC930;

extern KnightsCameraConfig D_801ED180;
extern KnightsCameraState D_801ED1B0;
extern KnightsCameraState* D_801ED1DC;
extern KnightsCameraState* D_801ED1E0;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;
extern u16 D_80162084;

typedef struct {
    SVECTOR Rot;
    VECTOR Scale;
    MATRIX Matrix;
} KnightsLevitateTransform;

void BattleAddDrawModePrim(u32* ot, s32 mode);
s32 func_801B40F4(s32 distance);
extern s32 D_801EC8C0;
extern ModelRenderDesc D_801EC8C4;
extern KnightsLevitateTransform* D_801EC8D4;
extern s16 D_801EE9D4;
extern u8 D_801FA73C[];

typedef struct {
    /* 0x00 */ SVECTOR Pos;
    /* 0x08 */ SVECTOR Velocity;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ MATRIX Matrix;
} KnightsParticleMotion;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ union {
        SVECTOR Velocity;
        SVECTOR Rot;
    } u;
    /* 0x14 */ char pad14[0xC];
} KnightsSpawnData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 Scale;
    /* 0x04 */ s16 ScaleStep;
    /* 0x06 */ s16 pad06;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Velocity;
    /* 0x18 */ SVECTOR Rot;
    /* 0x20 */ SVECTOR RotStep;
} KnightsFragment; // size:0x28

typedef struct {
    KnightsFragment fragment[273];
    MATRIX matrix[273];
    u32 color[273];
} KnightsFragmentBuffer;

typedef struct {
    s16 vertexOffset[3];
    char pad06[10];
} KnightsTriangle;

typedef struct {
    /* 0x00 */ s16 Scale;
    /* 0x02 */ s16 pad02[2];
    /* 0x06 */ SVECTOR Pos;
    /* 0x0E */ SVECTOR Velocity;
    /* 0x16 */ SVECTOR Rot;
    /* 0x1E */ SVECTOR RotStep;
    /* 0x26 */ s16 NextDelay;
} KnightsShard; // size:0x28; delay for this shard precedes Scale

extern KnightsFragmentBuffer D_801DDB24;
extern KnightsFragment* D_801FA784;
extern MATRIX* D_801FA788;
extern u32* D_801FA78C;
extern ModelRenderDesc D_801ECB20;
extern SVECTOR D_801ECB30;
extern u32* D_801FA790;
#ifdef PLATFORM_PSYZ
// Knights' two ordering tables of 4096 entries. The PS1 keeps them after the
// fragment buffer (D_801DDB24.color[273] on); natively an entry is 8 bytes
// and they do not fit there.
static OT_TYPE s_KnightsOt[2 * 4096];
#define KNIGHTS_OT_TOP ((u32*)OT_ENTRY(D_801FA790, D_801ED0F8 * 4096 + 4094))
#else
#define KNIGHTS_OT_TOP ((u32*)((D_801ED0F8 << 14) + (u8*)D_801FA790 + 0x3FF8))
#endif
extern s32 D_801C76B0;
extern u8 D_801C76B4[];

extern KnightsParticleMotion* D_801ECA28;
extern SVECTOR D_801ECA08[4];
void func_801B72AC(void);

typedef struct {
    SVECTOR* vertex[4];
    POLY_GT4 poly[2];
} KnightsVertexSet;

typedef struct {
    SVECTOR vertex[17][32];
    KnightsVertexSet face[16][32];
    u32 color[17];
} KnightsRingModel;
extern KnightsRingModel* D_801EC834;

extern s32 D_801C3CE8;
extern s32 D_801C52EC;
extern ModelRenderDesc D_801ECEFC;
extern ModelRenderDesc D_801ECBFC;
extern s32 D_801ECEA8;
extern s32 D_801ECEC0;
extern ModelRenderDesc D_801ECEC4;
extern ModelRenderDesc D_801ECD74;
extern MATRIX D_801ECD84;

typedef struct {
    /* 0x00 */ VECTOR Scale;
    /* 0x10 */ MATRIX Matrix;
} KnightsModelTransform;

extern KnightsModelTransform* D_801ECED4;
extern KnightsModelTransform* D_801ED0E0;
extern KnightsModelTransform* D_801ED0E4;
typedef struct {
    /* 0x00 */ SVECTOR Rot;
    /* 0x08 */ MATRIX Composed;
    /* 0x28 */ MATRIX Matrix;
} KnightsGrowthTransform;

extern KnightsGrowthTransform* D_801EC8B8;
extern ModelRenderDesc D_801EC888;
extern s16 D_801EC8A0;
void* func_801B0DA8(ModelRenderDesc* desc, u_long** ot, s32 depth, void* buffer, s32 offset, s32 flip);

void func_801BB8C4(void);

typedef struct {
    SVECTOR Rot;
    SVECTOR RotStep;
    s16 AttackFrames;
    s16 HoldFrames;
    s16 DecayFrames;
    s16 Kind;
} KnightsRotation;

extern ModelRenderDesc D_801ECED8;
extern ModelRenderDesc D_801ECEE8;
extern ModelRenderDesc* D_801ED200;
extern KnightsModelTransform* D_801ECEF8;

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s16 Duration;
    /* 0x06 */ s16 StartScale;
    /* 0x08 */ s16 EndScale;
    /* 0x0A */ s16 ScaleEase;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 FadeEase;
    /* 0x10 */ s16 Rotation;
    /* 0x12 */ s16 RotationEase;
    /* 0x14 */ SVECTOR Rot;
    /* 0x1C */ s32 unk1C;
} KnightsParticleConfig; // size:0x20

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
} KnightsData; // size:0x20

typedef struct {
    /* 0x00 */ SVECTOR Rot;
    /* 0x08 */ VECTOR Scale;
    /* 0x18 */ MATRIX Matrix;
} KnightsTransform; // size:0x38

extern SpriteRenderDesc D_801EC9F8;
extern KnightsTransform* D_801ECA04;

typedef struct {
    SVECTOR Rot;
    MATRIX Matrix;
} KnightsRotationMatrix;
extern KnightsRotationMatrix* D_801EC9D4;

extern KnightsTransform* D_801ECF0C;
extern ModelRenderDesc D_801ED0E8;
extern s32 D_801ED0F8;
extern TILE D_801ED0FC[2];
extern KnightsTransform* D_801ED11C;
extern s16 D_801EE9D0;
extern u8 D_801FA730[];
void func_801BCF1C(MATRIX* parent, s32 startFrame);
void func_801BD080(MATRIX* matrix, s32 frame, s32 scale);
void* func_801B1244(ModelRenderDesc* desc, u32* ot, s32 depth, void* buffer, MATRIX* matrices, u32* colors);

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ char pad02[0xA];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s16 unk10;
} KnightsQueueEvent;

typedef struct {
    /* 0x00 */ s16 Amplitude;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ s16 AttackFrames;
    /* 0x06 */ s16 HoldFrames;
    /* 0x08 */ s16 DecayFrames;
} KnightsShakeData; // size:0xA

typedef struct {
    /* 0x00 */ CVECTOR Color;
    /* 0x04 */ SVECTOR Rot;
    /* 0x0C */ SVECTOR RotStep;
    /* 0x14 */ VECTOR Scale;
    /* 0x24 */ s16 AttackFrames;
    /* 0x26 */ s16 HoldFrames;
    /* 0x28 */ s16 DecayFrames;
    /* 0x2A */ s16 Depth;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
} KnightsLightConfig; // size:0x34

typedef struct {
    /* 0x00 */ CVECTOR color;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ MATRIX matrix;
    /* 0x2C */ s32 geomOffsetX;
    /* 0x30 */ s32 geomOffsetY;
} KnightsLightState; // size:0x34

typedef struct {
    /* 0x00 */ DVECTOR Pos;
    /* 0x04 */ s16 U;
    /* 0x06 */ s16 V;
    /* 0x08 */ DVECTOR Size;
    /* 0x0C */ CVECTOR Color;
    /* 0x10 */ u16 Tpage;
    /* 0x12 */ u16 Clut;
} KnightsSpriteConfig; // size:0x14

typedef struct {
    /* 0x00 */ SVECTOR Rot;
    /* 0x08 */ VECTOR Scale;
    /* 0x18 */ MATRIX Matrix;
    /* 0x38 */ MATRIX Composed;
} KnightsEffectTransform; // size:0x58

typedef struct {
    /* 0x00 */ MATRIX matrix;
    /* 0x20 */ s32 depth;
    /* 0x24 */ s32 perspective;
    /* 0x28 */ s32 flag;
} KnightsLineTransform;

typedef struct {
    SVECTOR Direction;
    VECTOR Scale;
    MATRIX Matrix;
    MATRIX Composed;
} KnightsAnimTransform;

extern KnightsAnimTransform* D_801EC928;
extern ModelRenderDesc D_801EC918;
void func_801B4BF8(void);

extern KnightsLineTransform* D_801EC8F0;
extern s16 D_801EC8DA[8];
extern s16 D_801EC8EA;

extern KnightsEffectTransform* D_801EC950;
extern ModelRenderDesc D_801EC940;

extern KnightsSpriteConfig D_801ECEAC;
extern SVECTOR D_801ECB4C;
extern KnightsTransform* D_801ECB7C;
void func_801B8924(void);

typedef struct {
    SPRT Sprite;
    DR_MODE DrawMode;
} KnightsSpritePacket; // size:0x20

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

typedef struct {
    /* 0x000 */ s16 Active;
    /* 0x002 */ char pad02[0x22];
    /* 0x024 */ SVECTOR Rot;
    /* 0x02C */ SVECTOR Pos;
    /* 0x034 */ char pad34[4];
    /* 0x038 */ SVECTOR RelativePos;
    /* 0x040 */ BattleModelSub animSub[50];
    /* 0xA68 */ SVECTOR RootRot;
    /* 0xA70 */ u16 unkA70[50];
    /* 0xAD4 */ u8* unkAD4[50];
    /* 0xB9C */ u8* animStream;
    /* 0xBA0 */ s32 animOffset;
    /* 0xBA4 */ s16 animItems;
    /* 0xBA6 */ s16 Scale;
    /* 0xBA8 */ s16 unkBA8;
    /* 0xBAA */ s16 unkBAA;
    /* 0xBAC */ void* Model;
    /* 0xBB0 */ u16 unkBB0;
    /* 0xBB2 */ char padBB2[2];
    /* 0xBB4 */ MATRIX Matrix;
} KnightsAnimModel;

typedef struct {
    s16 index;
    u16 unk02;
    u32 offset;
} KnightsAnimRef;

typedef struct {
    ModelRenderDesc Model;
    SVECTOR* Vertices;
} KnightsVertexModel;

typedef struct {
    CVECTOR Color;
    SVECTOR Rot;
    SVECTOR RotStep;
    MATRIX Matrix;
} KnightsBeamTransform;

extern KnightsBeamTransform D_801ECE08;
extern KnightsVertexModel D_801ECE3C;
extern KnightsVertexModel D_801ECE50;
extern KnightsVertexModel D_801ECE64;
extern SVECTOR D_801F9E30[288];
extern void* D_801F9E28;
extern s32 D_801F9E2C;
void* func_800D7D3C(KnightsVertexModel* model, u_long** ot, s32 depth, void* buffer);
void* func_801B15E8(KnightsVertexModel* model, u_long** ot, s32 depth, void* buffer);

typedef struct {
    SVECTOR Start;
    SVECTOR End;
    CVECTOR Color;
} KnightsBeamConfig;
extern KnightsBeamConfig D_801ECB54;
extern KnightsBeamConfig D_801ECB68;
extern KnightsBeamConfig D_801EC974;
extern KnightsBeamConfig D_801ECA78;
extern KnightsBeamConfig D_801ECA2C;
extern KnightsBeamConfig D_801ECA40;
extern KnightsBeamConfig D_801ECAB0;
extern KnightsBeamConfig D_801ECB08;
extern KnightsRotationMatrix* D_801ECB1C;
extern KnightsBeamConfig D_801ECBA0;
extern KnightsBeamConfig D_801ECBB4;
extern SVECTOR D_801ECBC8;
extern KnightsTransform* D_801ECBD0;
extern KnightsBeamConfig D_801ECCFC;
extern SVECTOR* D_801ECD10;
extern SVECTOR D_801ECC0C;
extern KnightsBeamConfig D_801ECC14;
extern KnightsBeamConfig D_801ECC28;
extern KnightsTransform* D_801ECC3C;
extern SVECTOR D_801ECC60;
extern KnightsBeamConfig D_801ECC68;
extern KnightsBeamConfig D_801ECC7C;
extern KnightsTransform* D_801ECC90;
extern SVECTOR D_801ECD54;
extern KnightsBeamConfig D_801ECD5C;
extern KnightsTransform* D_801ECD70;
extern SVECTOR D_801ECBE8;
extern SVECTOR D_801ECBF0;
extern SVECTOR* D_801ECBF8;
typedef struct {
    MATRIX matrices[2];
    s32 flags;
} KnightsBillboardMatrices;
extern ModelRenderDesc D_801ECDC4;
extern SVECTOR D_801ECDD4;
extern SVECTOR D_801ECDDC;
extern MATRIX D_801ECDE4;
extern KnightsBillboardMatrices* D_801ECE04;
extern KnightsGrowthTransform* D_801ECA54;
extern s32 D_801ED1EC;
extern s32 D_801ED1F0;
extern KnightsRotationMatrix* D_801ECA8C;
extern s32 D_801ED1F4;
extern s32 D_801ED1F8;
extern KnightsBeamConfig D_801EC9AC;
extern KnightsBeamConfig D_801EC9C0;
extern KnightsTransform* D_801EC988;
extern s32 D_801ED1E4;
extern s32 D_801ED1E8;
void func_801B56D4(KnightsAnimModel* model);
void func_801B5E4C(void);

s32 BattleDetachedRegister(void (*callback)(void));
void BattleFadeInAfterSummon(void);
void BattleFixedPointRampUpdateInit(s32 amount, s32 frames);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u8 D_800F8380;
extern u_long D_801CBB24[];
extern s32* D_801EC324[2];
extern s32 D_801ED120;
extern s32 D_801ED124;
extern KnightsAnimModel D_801ED204[2];
extern u8 D_801EEA28[2][0x5A00];

void func_801B3890(void);
void func_801B440C(void);
void func_801B6CAC(void);
s32 func_801B786C(void);
s32 func_801B7C84(void);
s32 func_801B8070(void);
s32 func_801B8388(void);
s32 func_801B8A00(void);
s32 func_801B8EB0(void);
void func_801B9408(void);
s32 func_801B9AA0(void);
s32 func_801B9E4C(void);
s32 func_801BA2E8(void);
s32 func_801BA604(void);
void func_801BA964(void);
void func_801BAB58(void);
s32 func_801BAD78(void);

extern ModelRenderDesc D_801EC4A0;
extern DVECTOR D_801EC4BC;
extern KnightsQuadTail D_801EC4D0;
extern DR_ENV D_801ED128;
extern DR_AREA D_801ED168;
extern DR_OFFSET D_801ED174;
extern DB g_db[2];
extern s32* D_8016209C;
extern void* D_80163C74;
extern KnightsLightConfig D_801ECF10[];
extern KnightsLightConfig D_801ECF78[];
extern KnightsData g_BattleEffectSlots[];
extern u16 D_801EC9E0[2];
extern u8 D_801C8DEC[4];
extern u8 D_801C8F74[4];
extern u16 D_801EC93C;
extern SVECTOR D_801EC32C;
extern MATRIX D_801EC334;
extern u16 D_801EC354[];
extern void* D_801EC370[];
extern SVECTOR D_801EC3A4[][2];
extern s32 D_801EC92C;
extern VECTOR D_800E7D10;
void BattleLookAt(MATRIX* matrix, SVECTOR* eye, SVECTOR* target, VECTOR* up);
void func_800C610C(void);
extern MATRIX D_801EC474;
extern MATRIX D_801EC838;
extern MATRIX D_801EC858;
extern RECT D_801EC878;
extern KnightsParticleConfig D_801EC954;
extern KnightsParticleConfig D_801EC98C;
extern KnightsParticleConfig D_801ECB80;
extern KnightsParticleConfig D_801ECA58;
extern KnightsParticleConfig D_801ECA90;
extern KnightsParticleConfig D_801ECAC8;
extern KnightsParticleConfig D_801ECAE8;
extern KnightsParticleConfig D_801ECC40;
extern KnightsParticleConfig D_801ECC94;
extern KnightsParticleConfig D_801ECCB4;
extern KnightsParticleConfig D_801ECCD4;
extern SVECTOR D_801ECCF4;
extern KnightsParticleConfig D_801ECD14;
extern KnightsParticleConfig D_801ECD34;
extern KnightsParticleConfig D_801ECDA4;
extern MATRIX D_801EE9AC;
typedef struct {
    s32 otz;
    s32 p;
    s32 flag;
} KnightsProjection;
typedef struct {
    SVECTOR Points[3];
    KnightsProjection Projection;
} KnightsRingContext;
extern KnightsRingContext* D_801EC884;
extern s32 D_801EC880;
void func_801B3748(s32 radius, s32 green, s32 blue);

extern KnightsProjection* D_801EC8BC;
extern s16 D_801EE9CC;
extern SVECTOR D_801EE9D8[];
extern KnightsData* D_801FA748[];
extern s16 D_801FA770[2];

void func_801B1C30(MATRIX* matrix, RECT* rect);
void func_801B31A0(void);
void func_801BD758(void);
void func_801B6624(KnightsParticleConfig* config, SVECTOR* pos);
void func_801BE87C(s32 targetMask, s32 callbackArg);
void func_801BB500(KnightsLightConfig* config);
void func_801BB6EC(void);
void* func_801B02E8(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim);

static void func_801B0050(s32 targetMask, s32 callbackArg) { func_801BE87C(targetMask, callbackArg); }

MATRIX* func_801B0070(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR normal;
    s32 flag;

    D_801EC474.m[0][0] = D_801EC474.m[1][1] = D_801EC474.m[2][2] = scale;
    SetRotMatrix(&D_801EE9AC);
    SetTransMatrix(&D_801EE9AC);
    RotTrans(pos, (VECTOR*)D_801EC474.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)D_801EC474.t, &normal);
        D_801EC474.t[0] = ((depthBias * normal.vx) >> 12) + D_801EC474.t[0];
        D_801EC474.t[1] = ((depthBias * normal.vy) >> 12) + D_801EC474.t[1];
        D_801EC474.t[2] = ((depthBias * normal.vz) >> 12) + D_801EC474.t[2];
    }
    SetRotMatrix(&D_801EC474);
    SetTransMatrix(&D_801EC474);
    return &D_801EC474;
}

void func_801B018C(s32 actor, s32 bone, SVECTOR* pos) {
    MATRIX inverse;

    pos->vx = g_BattleModels[actor].boneTransforms[bone].m.t[0] - D_801EE9AC.t[0];
    pos->vy = g_BattleModels[actor].boneTransforms[bone].m.t[1] - D_801EE9AC.t[1];
    pos->vz = g_BattleModels[actor].boneTransforms[bone].m.t[2] - D_801EE9AC.t[2];
    TransposeMatrix(&D_801EE9AC, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

static void func_801B0264(MATRIX* m, SVECTOR* pos) {
    MATRIX inverse;

    pos->vx = m->t[0] - D_801EE9AC.t[0];
    pos->vy = m->t[1] - D_801EE9AC.t[1];
    pos->vz = m->t[2] - D_801EE9AC.t[2];
    TransposeMatrix(&D_801EE9AC, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

// Vertex indices are byte offsets into the model's SVECTOR block.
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

// Draws the model's textured triangles, textured quads, Gouraud triangles and
// Gouraud quads into ot and returns the next free packet. entry walks the face
// lists; prim and poly both point at the packet being written.
void* func_801B02E8(ModelRenderDesc* desc, u_long* ot, s32 otLen, void* prim) {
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

extern SVECTOR* D_801EC494;

void* func_801B0DA8(ModelRenderDesc* desc, u_long** ot, s32 depth, void* buffer, s32 offset, s32 flip) {
    s32 flag;
    s32 opz;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    u16 tpage;
    u32 color;
    POLY_FT4* prim = buffer;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    entry += 2;
    tpage = (u16)desc->tpage | (*(u16*)entry & 0x19F);
    entry += 2;
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    for (i = 0; i < count; i++) {
        D_801EC494[0].vx = first->vx;
        D_801EC494[0].vy = first->vy + offset;
        D_801EC494[0].vz = first->vz;
        D_801EC494[1].vx = second->vx;
        D_801EC494[1].vy = second->vy + offset;
        D_801EC494[1].vz = second->vz;
        D_801EC494[2].vx = third->vx;
        D_801EC494[2].vy = third->vy + offset;
        D_801EC494[2].vz = third->vz;
        gte_ldv3(&D_801EC494[0], &D_801EC494[1], &D_801EC494[2]);
        gte_rtpt();
        if (D_801EC494[0].vy > 0 || D_801EC494[1].vy > 0 || D_801EC494[2].vy > 0) {
            ot = (u_long**)g_cDb->unk4078;
        } else {
            ot = (u_long**)&g_cDb->unk4080[1];
        }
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
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                D_801EC494[3].vx = ((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]))->vx;
                D_801EC494[3].vy = ((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]))->vy + offset;
                D_801EC494[3].vz = ((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]))->vz;
                gte_ldv0(&D_801EC494[3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                prim->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
                addPrim(ot, prim);
                *(u32*)&prim->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                *(u16*)&prim->u1 = ((ModelTexQuad*)entry)->uv1;
                *(u16*)&prim->u2 = ((ModelTexQuad*)entry)->uv2;
                *(u16*)&prim->u3 = ((ModelTexQuad*)entry)->uv3;
                if (flip) {
                    prim->v0 = ~(prim->v0 + 2);
                    prim->v1 = ~(prim->v1 + 2);
                    prim->v2 = ~(prim->v2 + 2);
                    prim->v3 = ~(prim->v3 + 2);
                }
                prim->tpage = tpage;
                if (desc->flags & MODEL_DEPTH_CUE) {
                    s32 brightness = ((ModelTexQuad*)entry)->brightness;

                    color = brightness | (0x2C000000 | brightness << 16 | brightness << 8);
                    if (desc->color != 0) {
                        gte_ldrgb(&color);
                        gte_lddp((u16)desc->color);
                        gte_dpcs();
                        gte_strgb(&prim->r0);
                        prim->code = 0x2C;
                    } else {
                        *(u32*)&prim->r0 = color;
                    }
                } else {
                    color = (u8)desc->color;
                    *(u32*)&prim->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                }
                if (desc->flags & MODEL_SEMI_TRANS) {
                    prim->code |= 2;
                }
                prim++;
            }
        }
        entry += sizeof(ModelTexQuad);
    }
    return prim;
}

typedef struct {
    /* 0x00 */ SVECTOR Local[3];
    /* 0x18 */ char pad18[8];
    /* 0x20 */ SVECTOR Center;
} KnightsFaceScratch;
extern KnightsFaceScratch* D_801EC498;

void* func_801B1244(ModelRenderDesc* desc, u32* ot, s32 depth, void* buffer, MATRIX* matrices, u32* colors) {
    s32 flag;
    s32 opz;
    s32 otz;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    POLY_F3* prim = buffer;

    vertices = (u8*)(desc->model + 1);
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    for (i = 0; i < count; i++) {
        D_801EC498->Center.vx = (first->vx + second->vx + third->vx) / 3;
        D_801EC498->Center.vy = (first->vy + second->vy + third->vy) / 3;
        D_801EC498->Center.vz = (first->vz + second->vz + third->vz) / 3;
        D_801EC498->Local[0].vx = first->vx - D_801EC498->Center.vx;
        D_801EC498->Local[0].vy = first->vy - D_801EC498->Center.vy;
        D_801EC498->Local[0].vz = first->vz - D_801EC498->Center.vz;
        D_801EC498->Local[1].vx = second->vx - D_801EC498->Center.vx;
        D_801EC498->Local[1].vy = second->vy - D_801EC498->Center.vy;
        D_801EC498->Local[1].vz = second->vz - D_801EC498->Center.vz;
        D_801EC498->Local[2].vx = third->vx - D_801EC498->Center.vx;
        D_801EC498->Local[2].vy = third->vy - D_801EC498->Center.vy;
        D_801EC498->Local[2].vz = third->vz - D_801EC498->Center.vz;
        gte_SetRotMatrix(matrices);
        gte_SetTransMatrix(matrices);
        matrices++;
        gte_ldv3(&D_801EC498->Local[0], &D_801EC498->Local[1], &D_801EC498->Local[2]);
        gte_rtpt();
        first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[0]);
        second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[1]);
        third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)[1].vertex[2]);
        gte_stflg(&flag);
        if (!(flag & 0x60000)) {
            gte_nclip();
            gte_stopz(&opz);
            if (opz > 0) {
                gte_avsz3();
                *(u32*)&prim->tag = 0x04000000;
                PSYZ_TAG_WORD(prim, 0x04000000);
                gte_stotz(&otz);
                addPrim(OT_ENTRY(ot, otz >> (14 - depth)), prim);
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                *(u32*)&prim->r0 = *colors;
                prim++;
            }
        }
        entry += sizeof(ModelTexTri);
        colors++;
    }
    return prim;
}

typedef struct {
    /* 0x00 */ SVECTOR Local[4];
    /* 0x20 */ DVECTOR Screen[4];
} KnightsQuadScratch;
extern KnightsQuadScratch* D_801EC49C;

void* func_801B15E8(KnightsVertexModel* model, u_long** ot, s32 depth, void* buffer) {
    SVECTOR unused[4];
    s32 flag;
    s32 opz;
    s32 otz;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    s32 count;
    s32 i;
    u16 offset;
    u32 color;
    POLY_FT4* poly = buffer;

    vertices = (u8*)(model->Model.model + 1);
    entry = vertices + model->Model.model[0];
    entry += 4;
    count = *(s16*)entry;
    entry += 4;
    first = (SVECTOR*)(vertices + ((s16*)entry)[0]);
    second = (SVECTOR*)(vertices + ((s16*)entry)[1]);
    third = (SVECTOR*)(vertices + ((s16*)entry)[2]);
    offset = model->Vertices->vz;
    for (i = 0; i < count; i++) {
        D_801EC49C->Local[0].vx = first->vx;
        D_801EC49C->Local[0].vy = first->vy;
        D_801EC49C->Local[0].vz = offset + first->vz;
        D_801EC49C->Local[1].vx = second->vx;
        D_801EC49C->Local[1].vy = second->vy;
        D_801EC49C->Local[1].vz = offset + second->vz;
        D_801EC49C->Local[2].vx = third->vx;
        D_801EC49C->Local[2].vy = third->vy;
        D_801EC49C->Local[2].vz = offset + third->vz;
        gte_ldv3(&D_801EC49C->Local[0], &D_801EC49C->Local[1], &D_801EC49C->Local[2]);
        gte_rtpt();
        first = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[0]);
        second = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[1]);
        third = (SVECTOR*)(vertices + ((ModelTexQuad*)entry)[1].vertex[2]);
        gte_stflg(&flag);
        if (flag & 0x60000) {
            entry += sizeof(ModelTexQuad);
            continue;
        }
        if (model->Model.flags & MODEL_NO_CULL) {
            opz = 1;
        } else {
            gte_nclip();
            gte_stopz(&opz);
        }
        if (opz >= 0) {
            gte_stsxy3(&D_801EC49C->Screen[0], &D_801EC49C->Screen[1], &D_801EC49C->Screen[2]);
            D_801EC49C->Local[3].vx = ((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]))->vx;
            D_801EC49C->Local[3].vy = ((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]))->vy;
            D_801EC49C->Local[3].vz = offset + ((SVECTOR*)(vertices + ((ModelTexQuad*)entry)->vertex[3]))->vz;
            gte_ldv0(&D_801EC49C->Local[3]);
            gte_rtps();
            gte_stsxy(&D_801EC49C->Screen[3]);
            if ((D_801EC49C->Screen[0].vx >= 0 || D_801EC49C->Screen[1].vx >= 0 || D_801EC49C->Screen[2].vx >= 0 ||
                 D_801EC49C->Screen[3].vx >= 0) &&
                (D_801EC49C->Screen[0].vx <= 320 || D_801EC49C->Screen[1].vx <= 320 ||
                 D_801EC49C->Screen[2].vx <= 320 || D_801EC49C->Screen[3].vx <= 320) &&
                (D_801EC49C->Screen[0].vy >= 0 || D_801EC49C->Screen[1].vy >= 0 || D_801EC49C->Screen[2].vy >= 0 ||
                 D_801EC49C->Screen[3].vy >= 0) &&
                (D_801EC49C->Screen[0].vy <= 166 || D_801EC49C->Screen[1].vy <= 166 ||
                 D_801EC49C->Screen[2].vy <= 166 || D_801EC49C->Screen[3].vy <= 166)) {
                *(s32*)&poly->x0 = *(s32*)&D_801EC49C->Screen[0];
                *(s32*)&poly->x1 = *(s32*)&D_801EC49C->Screen[1];
                *(s32*)&poly->x2 = *(s32*)&D_801EC49C->Screen[2];
                *(s32*)&poly->x3 = *(s32*)&D_801EC49C->Screen[3];
                gte_avsz4();
                gte_stotz(&otz);
                ((POLY_FT4*)buffer)->tag = 0x09000000;
                PSYZ_TAG_WORD(buffer, 0x09000000);
                addPrim(OT_ENTRY(ot, otz >> (14 - depth)), buffer);
                *(u32*)&poly->u0 = ((ModelTexQuad*)entry)->uv0Clut;
                *(u16*)&poly->u1 = ((ModelTexQuad*)entry)->uv1;
                *(u16*)&poly->u2 = ((ModelTexQuad*)entry)->uv2;
                *(u16*)&poly->u3 = ((ModelTexQuad*)entry)->uv3;
                poly->u0 *= 2;
                poly->u1 *= 2;
                poly->u2 *= 2;
                poly->u3 *= 2;
                if (model->Model.flags & 0x200) {
                    poly->v0 = ~(poly->v0 + 2);
                    poly->v1 = ~(poly->v1 + 2);
                    poly->v2 = ~(poly->v2 + 2);
                    poly->v3 = ~(poly->v3 + 2);
                }
                poly->tpage = 0x2C;
                if (model->Model.flags & MODEL_DEPTH_CUE) {
                    s32 brightness = ((ModelTexQuad*)entry)->brightness;

                    color = brightness | (0x2C000000 | brightness << 16 | brightness << 8);
                    if (model->Model.color != 0) {
                        gte_ldrgb(&color);
                        gte_lddp((u16)model->Model.color);
                        gte_dpcs();
                        gte_strgb(&((POLY_FT4*)buffer)->r0);
                        poly->code = 0x2C;
                    } else {
                        *(u32*)&poly->r0 = color;
                    }
                } else {
                    color = (u8)model->Model.color;
                    *(u32*)&poly->r0 = 0x2C000000 | color << 16 | color << 8 | color;
                }
                if (model->Model.flags & MODEL_SEMI_TRANS) {
                    poly->code |= 2;
                }
                poly++;
                buffer = (u8*)buffer + sizeof(POLY_FT4);
            }
        }
        entry += sizeof(ModelTexQuad);
    }
    return buffer;
}

void func_801B1C30(MATRIX* matrix, RECT* rect) {
    s32 savedX;
    s32 savedY;

    // The split symbols name interior fields of the two GPU primitives.
    SetDrawEnv(&D_801ED128, &g_db[g_dbIndex ^ 1].draw);
    AddPrim(&g_cDb->unk4080[1], &D_801ED128);
    D_801EC4D0.x1 = D_801EC4D0.x3 = rect->w;
    D_801EC4D0.y2 = D_801EC4D0.y3 = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((POLY_FT4*)((u8*)&D_801EC4D0 - 0x10)));
    ReadGeomOffset(&savedX, &savedY);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801EC4A0.model = D_8016209C;
    D_80163C74 = func_801B02E8(&D_801EC4A0, &g_cDb->unk4080[1], 0, D_80163C74);
    SetGeomOffset(savedX, savedY);
    D_801EC4BC.vx = rect->w;
    D_801EC4BC.vy = rect->h;
    AddPrim(&g_cDb->unk4080[1], PS1_PRIM((TILE*)((u8*)&D_801EC4BC - 0xC)));
    SetDrawArea(&D_801ED168, rect);
    AddPrim(&g_cDb->unk4080[1], &D_801ED168);
    D_801ED180.DrawOffset.vx = rect->x;
    D_801ED180.DrawOffset.vy = rect->y;
    SetDrawOffset(&D_801ED174, &D_801ED180.DrawOffset);
    AddPrim(&g_cDb->unk4080[1], &D_801ED174);
}

static s32 func_801B1E40(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801FA770[-word - 1];
    }
    return word;
}

// Eases value (0..0x1000) through rsin: the high byte of ease counts whole passes and the
// low byte blends in one more. A negative ease runs the curve from the other end.
static s32 func_801B1E7C(s32 value, s32 ease) {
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

void func_801B1F74(s32 actor, s32 bone, s32 unused, SVECTOR* pos) {
    MATRIX inverse;

    if (bone != -1) {
        func_801B0264(&D_801ED204[actor].animSub[bone].m, pos);
    } else {
        pos->vx = D_801ED204[actor].RelativePos.vx;
        pos->vy = D_801ED204[actor].RelativePos.vy;
        pos->vz = D_801ED204[actor].RelativePos.vz;
    }
}

void func_801B2048(void) {
    u8 workspace[0x100];
    s32 flag;
    s32 amplitude;
    KnightsCameraEffect* effect;
    SVECTOR* delta;
    SVECTOR* predicted = (SVECTOR*)0x1F800008;
    VECTOR* transformed = (VECTOR*)0x1F800010;
    SVECTOR* pos;
    s32 i;
    s16 command;
    s32 fraction;

    effect = (KnightsCameraEffect*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801ED180.Camera.Actor = -1;
            D_801ED1B0.Actor = -1;
            D_801ED180.Camera.Frames = 0;
            D_801ED1B0.Frames = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801ED180.Camera.Frames == 0 || D_801ED1B0.Frames == 0) {
            command = *effect->Script++;
            if (command & 0x40) {
                D_801ED1DC = &D_801ED180.Camera;
                D_801ED1E0 = &D_801ED1B0;
            } else {
                D_801ED1DC = &D_801ED1B0;
                D_801ED1E0 = &D_801ED180.Camera;
            }
            D_801ED1DC->Mode = command & 0xFF3F;
            switch (D_801ED1DC->Mode) {
            case 1:
                D_801ED1DC->Pos.vx = *effect->Script++;
                D_801ED1DC->Pos.vy = *effect->Script++;
                D_801ED1DC->Pos.vz = *effect->Script++;
                break;
            case 2:
                D_801ED1DC->Frames = func_801B1E40(&effect->Script);
                D_801ED1DC->Velocity.vx = (*effect->Script++ - D_801ED1DC->Pos.vx) / D_801ED1DC->Frames;
                D_801ED1DC->Velocity.vy = (*effect->Script++ - D_801ED1DC->Pos.vy) / D_801ED1DC->Frames;
                D_801ED1DC->Velocity.vz = (*effect->Script++ - D_801ED1DC->Pos.vz) / D_801ED1DC->Frames;
                break;
            case 3:
                delta->vx = D_801ED1E0->Pos.vx - D_801ED1DC->Pos.vx;
                delta->vy = D_801ED1E0->Pos.vy - D_801ED1DC->Pos.vy;
                delta->vz = D_801ED1E0->Pos.vz - D_801ED1DC->Pos.vz;
                D_801ED1DC->Progress =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801ED1DC->Start = D_801ED1DC->Pos;
                D_801ED1DC->Frames = func_801B1E40(&effect->Script);
                delta->vx = *effect->Script++;
                delta->vy = *effect->Script++;
                delta->vz = *effect->Script++;
                D_801ED1DC->Velocity.vx = (delta->vx - D_801ED1DC->Pos.vx) / D_801ED1DC->Frames;
                D_801ED1DC->Velocity.vy = (delta->vy - D_801ED1DC->Pos.vy) / D_801ED1DC->Frames;
                D_801ED1DC->Velocity.vz = (delta->vz - D_801ED1DC->Pos.vz) / D_801ED1DC->Frames;
                if (D_801ED1E0->Mode == 2) {
                    predicted->vx = D_801ED1E0->Pos.vx + D_801ED1E0->Velocity.vx * D_801ED1DC->Frames;
                    predicted->vy = D_801ED1E0->Pos.vy + D_801ED1E0->Velocity.vy * D_801ED1DC->Frames;
                    predicted->vz = D_801ED1E0->Pos.vz + D_801ED1E0->Velocity.vz * D_801ED1DC->Frames;
                } else {
                    predicted->vx = D_801ED1E0->Pos.vx;
                    predicted->vy = D_801ED1E0->Pos.vy;
                    predicted->vz = D_801ED1E0->Pos.vz;
                }
                delta->vx -= predicted->vx;
                delta->vy -= predicted->vy;
                delta->vz -= predicted->vz;
                D_801ED1DC->Step = (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                                    D_801ED1DC->Progress) /
                                   D_801ED1DC->Frames;
                break;
            case 4:
                D_801ED1DC->Frames = func_801B1E40(&effect->Script);
                delta->vx = *effect->Script++ - D_801ED1DC->Pos.vx;
                delta->vy = *effect->Script++ - D_801ED1DC->Pos.vy;
                delta->vz = *effect->Script++ - D_801ED1DC->Pos.vz;
                D_801ED1DC->Start.vx = ((delta->vx - D_801ED1DC->Velocity.vx * D_801ED1DC->Frames) * 2) /
                                       (D_801ED1DC->Frames * D_801ED1DC->Frames);
                D_801ED1DC->Start.vy = ((delta->vy - D_801ED1DC->Velocity.vy * D_801ED1DC->Frames) * 2) /
                                       (D_801ED1DC->Frames * D_801ED1DC->Frames);
                D_801ED1DC->Start.vz = ((delta->vz - D_801ED1DC->Velocity.vz * D_801ED1DC->Frames) * 2) /
                                       (D_801ED1DC->Frames * D_801ED1DC->Frames);
                break;
            case 5:
                D_801ED1DC->Frames = func_801B1E40(&effect->Script);
                D_801ED1DC->Ease = *effect->Script++;
                D_801ED1DC->Progress = 0;
                D_801ED1DC->Step = 0x1000 / D_801ED1DC->Frames;
                D_801ED1DC->Start.vx = D_801ED1DC->Pos.vx;
                D_801ED1DC->Start.vy = D_801ED1DC->Pos.vy;
                D_801ED1DC->Start.vz = D_801ED1DC->Pos.vz;
                D_801ED1DC->Velocity.vx = *effect->Script++ - D_801ED1DC->Pos.vx;
                D_801ED1DC->Velocity.vy = *effect->Script++ - D_801ED1DC->Pos.vy;
                D_801ED1DC->Velocity.vz = *effect->Script++ - D_801ED1DC->Pos.vz;
                break;
            case 6:
            case 7:
                D_801ED1DC->Frames = func_801B1E40(&effect->Script);
                D_801ED1DC->Ease = *effect->Script++;
                D_801ED1DC->Amplitude = *effect->Script++;
                D_801ED1DC->Progress = 0;
                D_801ED1DC->Step = 0x1000 / D_801ED1DC->Frames;
                D_801ED1DC->Start.vx = D_801ED1DC->Pos.vx;
                D_801ED1DC->Start.vy = D_801ED1DC->Pos.vy;
                D_801ED1DC->Start.vz = D_801ED1DC->Pos.vz;
                D_801ED1DC->Velocity.vx = *effect->Script++ - D_801ED1DC->Pos.vx;
                D_801ED1DC->Velocity.vy = *effect->Script++ - D_801ED1DC->Pos.vy;
                D_801ED1DC->Velocity.vz = *effect->Script++ - D_801ED1DC->Pos.vz;
                break;
            case 8:
                D_801ED1DC->Actor = *effect->Script++;
                D_801ED1DC->Bone = *effect->Script++;
                func_801B1F74(D_801ED1DC->Actor, D_801ED1DC->Bone, (s32)effect->Matrix, delta);
                D_801ED1DC->Pos.vx -= delta->vx;
                D_801ED1DC->Pos.vy -= delta->vy;
                D_801ED1DC->Pos.vz -= delta->vz;
                break;
            case 9:
                func_801B1F74(D_801ED1DC->Actor, D_801ED1DC->Bone, (s32)effect->Matrix, delta);
                D_801ED1DC->Pos.vx += delta->vx;
                D_801ED1DC->Pos.vy += delta->vy;
                D_801ED1DC->Pos.vz += delta->vz;
                D_801ED1DC->Actor = -1;
                break;
            case 0:
            case 11:
                D_801ED1DC->Frames = func_801B1E40(&effect->Script);
                break;
            case 10:
                D_80162084 = *effect->Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801ED1DC = &D_801ED180.Camera;
        D_801ED1E0 = &D_801ED1B0;
        for (i = 0; i < 2; i++) {
            switch (D_801ED1DC->Mode) {
            case 0:
            case 1:
                break;
            case 4:
                D_801ED1DC->Velocity.vx += D_801ED1DC->Start.vx;
                D_801ED1DC->Velocity.vy += D_801ED1DC->Start.vy;
                D_801ED1DC->Velocity.vz += D_801ED1DC->Start.vz;
                // fallthrough
            case 2:
                D_801ED1DC->Pos.vx += D_801ED1DC->Velocity.vx;
                D_801ED1DC->Pos.vy += D_801ED1DC->Velocity.vy;
                D_801ED1DC->Pos.vz += D_801ED1DC->Velocity.vz;
                break;
            case 3:
                D_801ED1DC->Start.vx += D_801ED1DC->Velocity.vx;
                D_801ED1DC->Start.vy += D_801ED1DC->Velocity.vy;
                D_801ED1DC->Start.vz += D_801ED1DC->Velocity.vz;
                D_801ED1DC->Progress += D_801ED1DC->Step;
                transformed->vx = D_801ED1E0->Pos.vx - D_801ED1DC->Start.vx;
                transformed->vy = D_801ED1E0->Pos.vy - D_801ED1DC->Start.vy;
                transformed->vz = D_801ED1E0->Pos.vz - D_801ED1DC->Start.vz;
                VectorNormalS(transformed, delta);
                D_801ED1DC->Pos.vx = D_801ED1E0->Pos.vx - ((delta->vx * D_801ED1DC->Progress) >> 12);
                D_801ED1DC->Pos.vy = D_801ED1E0->Pos.vy - ((delta->vy * D_801ED1DC->Progress) >> 12);
                D_801ED1DC->Pos.vz = D_801ED1E0->Pos.vz - ((delta->vz * D_801ED1DC->Progress) >> 12);
                break;
            case 5:
                D_801ED1DC->Progress += D_801ED1DC->Step;
                fraction = func_801B1E7C(D_801ED1DC->Progress, D_801ED1DC->Ease);
                D_801ED1DC->Pos.vx = D_801ED1DC->Start.vx + ((D_801ED1DC->Velocity.vx * fraction) >> 12);
                D_801ED1DC->Pos.vy = D_801ED1DC->Start.vy + ((D_801ED1DC->Velocity.vy * fraction) >> 12);
                D_801ED1DC->Pos.vz = D_801ED1DC->Start.vz + ((D_801ED1DC->Velocity.vz * fraction) >> 12);
                break;
            case 6:
                fraction = (D_801ED1DC->Progress += D_801ED1DC->Step);
                amplitude = func_801B1E7C(fraction, D_801ED1DC->Ease);
                amplitude = (rsin(amplitude / 2) * D_801ED1DC->Amplitude) >> 12;
                fraction = func_801B1E7C(fraction, D_801ED1DC->Ease);
                D_801ED1DC->Pos.vx = D_801ED1DC->Start.vx + ((D_801ED1DC->Velocity.vx * fraction) >> 12) -
                                     ((D_801ED1DC->Velocity.vz * amplitude) >> 12);
                D_801ED1DC->Pos.vy = D_801ED1DC->Start.vy + ((D_801ED1DC->Velocity.vy * fraction) >> 12);
                D_801ED1DC->Pos.vz = D_801ED1DC->Start.vz + ((D_801ED1DC->Velocity.vz * fraction) >> 12) +
                                     ((D_801ED1DC->Velocity.vx * amplitude) >> 12);
                break;
            case 7:
                fraction = (D_801ED1DC->Progress += D_801ED1DC->Step);
                amplitude = func_801B1E7C(fraction, -D_801ED1DC->Ease);
                amplitude = (rsin(amplitude / 2) * D_801ED1DC->Amplitude) >> 12;
                fraction = func_801B1E7C(fraction, D_801ED1DC->Ease);
                D_801ED1DC->Pos.vx = D_801ED1DC->Start.vx + ((D_801ED1DC->Velocity.vx * fraction) >> 12) -
                                     ((D_801ED1DC->Velocity.vz * amplitude) >> 12);
                D_801ED1DC->Pos.vy = D_801ED1DC->Start.vy + ((D_801ED1DC->Velocity.vy * fraction) >> 12);
                D_801ED1DC->Pos.vz = D_801ED1DC->Start.vz + ((D_801ED1DC->Velocity.vz * fraction) >> 12) +
                                     ((D_801ED1DC->Velocity.vx * amplitude) >> 12);
                break;
            }
            D_801ED1DC->Frames--;
            D_801ED1DC = &D_801ED1B0;
            D_801ED1E0 = &D_801ED180.Camera;
        }
    }
    if (effect->Matrix != NULL) {
        if (D_801ED180.Camera.Mode != 11) {
            SetRotMatrix(effect->Matrix);
            SetTransMatrix(effect->Matrix);
            if (D_801ED180.Camera.Actor == -1) {
                pos = &D_801ED180.Camera.Pos;
            } else {
                func_801B1F74(D_801ED180.Camera.Actor, D_801ED180.Camera.Bone, (s32)effect->Matrix, delta);
                delta->vx += D_801ED180.Camera.Pos.vx;
                delta->vy += D_801ED180.Camera.Pos.vy;
                delta->vz += D_801ED180.Camera.Pos.vz;
                SetRotMatrix(effect->Matrix);
                SetTransMatrix(effect->Matrix);
                pos = delta;
            }
            RotTrans(pos, transformed, &flag);
            g_BattleCameraPos.vx = transformed->vx;
            g_BattleCameraPos.vy = transformed->vy;
            g_BattleCameraPos.vz = transformed->vz;
        }
        if (D_801ED1B0.Mode != 11) {
            if (D_801ED1B0.Actor == -1) {
                pos = &D_801ED1B0.Pos;
            } else {
                func_801B1F74(D_801ED1B0.Actor, D_801ED1B0.Bone, (s32)effect->Matrix, delta);
                delta->vx += D_801ED1B0.Pos.vx;
                delta->vy += D_801ED1B0.Pos.vy;
                delta->vz += D_801ED1B0.Pos.vz;
                SetRotMatrix(effect->Matrix);
                SetTransMatrix(effect->Matrix);
                pos = delta;
            }
            RotTrans(pos, transformed, &flag);
            g_BattleCameraTarget.vx = transformed->vx;
            g_BattleCameraTarget.vy = transformed->vy;
            g_BattleCameraTarget.vz = transformed->vz;
        }
    } else {
        if (D_801ED180.Camera.Mode != 11) {
            g_BattleCameraPos = D_801ED180.Camera.Pos;
        }
        if (D_801ED1B0.Mode != 11) {
            g_BattleCameraTarget = D_801ED1B0.Pos;
        }
    }
}

extern void (*D_8016207C)(void);
extern s16 D_801635D8;
extern s32 D_801635E4;
extern s32 D_801635E8;
extern s16 D_801635EC;
void func_801B2048(void);

void func_801B3154(s32 arg0, s32 arg1, s32 arg2) {
    D_8016207C = func_801B2048;
    D_801635D8 = 0;
    D_801635E4 = arg0;
    D_801635E8 = arg1;
    D_801635EC = arg2;
    g_BattleEffectCount = (u16)g_BattleEffectCount + 1;
}

void func_801B31A0(void) {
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
                g_BattleWorldView.u.sub.trans.vy = 0;
                return;
            }
            fraction = (frame << 12) / effect->DecayFrames;
            amplitude = (effect->Amplitude * (0x1000 - fraction)) >> 12;
        }
    }
    g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) ? amplitude : -amplitude;
    effect->AnimationFrame++;
}

static void func_801B32DC(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B31A0)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

static void func_801B3350(void) {
    MATRIX matrix;

    D_801EC858.m[0][0] = D_801EC858.m[2][2] = D_801EC334.m[0][0];
    if (D_801EC32C.vy != 0) {
        D_801EC858.t[2] = D_801EC334.t[2];
    } else {
        D_801EC858.t[2] = -D_801EC334.t[2];
    }
    CompMatrix(&D_801EC838, &D_801EC858, &matrix);
    func_801B1C30(&matrix, &D_801EC878);
}

void func_801B33E0(void) {
    s32 ring;
    s32 segment;
    s32 page;
    s32 innerRadius;
    s32 outerRadius;
    KnightsVertexSet* face;
    s32 bright;
    s32 dim;
    s32 angle;
    s32 nextAngle;

    for (ring = 0; ring < 16; ring++) {
        bright = 0x3C808080;
        dim = 0x3C202020;
        innerRadius = ring * 6;
        outerRadius = innerRadius + 6;
        if (outerRadius >= 96) {
            outerRadius = 95;
        }
        for (segment = 0; segment < 32; segment++) {
            face = &D_801EC834->face[ring][segment];
            face->vertex[0] = &D_801EC834->vertex[ring][segment];
            face->vertex[1] = &D_801EC834->vertex[ring][(segment + 1) % 32];
            face->vertex[2] = &D_801EC834->vertex[ring + 1][segment];
            face->vertex[3] = &D_801EC834->vertex[ring + 1][(segment + 1) % 32];
            angle = segment << 7;
            nextAngle = (segment + 1) << 7;
            for (page = 0; page < 2; page++) {
                face->poly[page].tag = 0x0C000000;
                PSYZ_TAG_WORD(&face->poly[page], 0x0C000000);
                face->poly[page].u0 = ((innerRadius * rsin(angle)) >> 12) + 96;
                face->poly[page].v0 = ((innerRadius * rcos(angle)) >> 12) + 96;
                face->poly[page].u1 = ((innerRadius * rsin(nextAngle)) >> 12) + 96;
                face->poly[page].v1 = ((innerRadius * rcos(nextAngle)) >> 12) + 96;
                face->poly[page].u2 = ((outerRadius * rsin(angle)) >> 12) + 96;
                face->poly[page].v2 = ((outerRadius * rcos(angle)) >> 12) + 96;
                face->poly[page].u3 = ((outerRadius * rsin(nextAngle)) >> 12) + 96;
                face->poly[page].v3 = ((outerRadius * rcos(nextAngle)) >> 12) + 96;
                face->poly[page].tpage = 0x14D;
                if (ring < 15) {
                    *(u32*)&face->poly[page].r0 = bright;
                    *(u32*)&face->poly[page].r1 = bright;
                    *(u32*)&face->poly[page].r2 = bright;
                    *(u32*)&face->poly[page].r3 = bright;
                } else {
                    *(u32*)&face->poly[page].r0 = dim;
                    *(u32*)&face->poly[page].r1 = dim;
                    *(u32*)&face->poly[page].r2 = dim;
                    *(u32*)&face->poly[page].r3 = dim;
                }
            }
        }
    }
    for (ring = 0; ring < 17; ring++) {
        innerRadius = ring < 16 ? ring * 288 : 4560;
        for (segment = 0; segment < 32; segment++) {
            angle = segment << 7;
            D_801EC834->vertex[ring][segment].vx = (innerRadius * rsin(angle)) >> 12;
            D_801EC834->vertex[ring][segment].vy = 0;
            D_801EC834->vertex[ring][segment].vz = (-innerRadius * rcos(angle)) >> 12;
        }
        D_801EC834->color[ring] = 0x3C808080;
    }
}

void func_801B3748(s32 radius, s32 green, s32 blue) {
    s32 row;
    s32 column;
    s32 step;
    s32 shade;
    s32 blend;
    s32 code;

    step = (radius << 12) / 2500;
    row = 0;
    do {
        blend = (row << 12) / 15;
        blend = func_801B1E7C(blend, -0x3FF);
        for (column = 0; column < 32; column++) {
            D_801EC834->vertex[row][column].vy = (radius * (0x1000 - blend)) >> 12;
        }
        shade = green + (((blue - green) * ((step * blend) >> 12)) >> 12);
        code = 0x3C;
        D_801EC834->color[row] = shade | ((shade << 8) | (code << 24)) | (shade << 16);
        row++;
    } while (row < 16);
}

void func_801B3890(void) {
    KnightsData* effect;
    KnightsVertexSet* face;
    POLY_GT4* quad;
    s32 frame;
    s32 phase;
    s32 progress;
    s32 wave;
    s32 ring;
    s32 segment;
    POLY_F3* triangle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame == 0) {
        func_801B3350();
        func_801B33E0();
        effect->AnimationFrame++;
        return;
    }
    phase = frame;
    if (phase < 40) {
        if (phase < 10) {
            progress = (phase << 12) / 10;
            if (D_80062D98 == 0) {
                wave = func_801B1E7C(progress, 0x2FF);
                func_801B3748((wave * 1000) >> 12, (-(wave << 5) >> 12) + 128, (-(wave * 96) >> 12) + 128);
            }
        } else {
            progress = ((phase - 10) << 12) / 30;
            if (D_80062D98 == 0) {
                wave = func_801B1E7C(progress, 0);
                func_801B3748(((wave * 500) >> 12) + 1000, (-(wave * 96) >> 12) + 96, (-(wave << 5) >> 12) + 32);
            }
        }
        SetRotMatrix(&D_801EE9AC);
        SetTransMatrix(&D_801EE9AC);
        for (ring = 0; ring < 16; ring++) {
            for (segment = 0; segment < 32; segment++) {
                face = &D_801EC834->face[ring][segment];
                quad = &face->poly[D_801EC880];
                D_801EC884->Projection.otz = RotAverage4(
                    face->vertex[0], face->vertex[1], face->vertex[2], face->vertex[3], (long*)&quad->x0,
                    (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, &D_801EC884->Projection.p,
                    &D_801EC884->Projection.flag);
                if (!(D_801EC884->Projection.flag & 0x60000)) {
                    *(u32*)&face->poly[D_801EC880].r0 = *(u32*)&face->poly[D_801EC880].r1 = D_801EC834->color[ring];
                    *(u32*)&face->poly[D_801EC880].r2 = *(u32*)&face->poly[D_801EC880].r3 = D_801EC834->color[ring + 1];
                    AddPrim(&g_cDb->unk4078[0], &face->poly[D_801EC880]);
                }
            }
        }
        D_801EC880 ^= 1;
    } else {
        phase = frame - 40;
        if (phase < 30) {
            triangle = D_80163C74;
            D_801EC884->Points[2].vy = 0;
            D_801EC884->Points[1].vy = 0;
            D_801EC884->Points[0].vz = 0;
            D_801EC884->Points[0].vy = 0;
            D_801EC884->Points[0].vx = 0;
            SetRotMatrix(&D_801EE9AC);
            SetTransMatrix(&D_801EE9AC);
            for (ring = 0; ring < 32; ring++) {
                D_801EC884->Points[1].vx = (u32)(rsin(ring << 7) * 285) >> 8;
                D_801EC884->Points[1].vz = (u32)(rcos(ring << 7) * 285) >> 8;
                D_801EC884->Points[2].vx = (u32)(rsin((ring + 1) << 7) * 285) >> 8;
                D_801EC884->Points[2].vz = (u32)(rcos((ring + 1) << 7) * 285) >> 8;
                RotTransPers3(&D_801EC884->Points[0], &D_801EC884->Points[1], &D_801EC884->Points[2],
                              (long*)&triangle->x0, (long*)&triangle->x1, (long*)&triangle->x2,
                              &D_801EC884->Projection.p, &D_801EC884->Projection.flag);
                if (!(D_801EC884->Projection.flag & 0x60000)) {
                    triangle->tag = 0x04000000;
                    PSYZ_TAG_WORD(triangle, 0x04000000);
                    *(u32*)&triangle->r0 = 0x20000000;
                    AddPrim(&g_cDb->unk4078[0], triangle);
                    triangle++;
                }
            }
            D_80163C74 = triangle;
        } else {
            phase = frame - 50;
            if (phase >= 30) {
                phase = frame - 80;
                if (phase >= 30) {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B3DB0(void) {
    KnightsData* effect;
    s32 frame;
    s32 offset;
    s32 flip;
    s32 i;
    s16* firstScale;
    s16* scale;
    s32 yaw;
    // The original leaves this argument uninitialized; func_801B0DA8 overwrites a1 before reading it.
    u_long** orderingTable;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetFarColor(0, 0, 0);
    frame = effect->AnimationFrame;
    if (frame < 30) {
        D_801EC8B8->Rot.vz = 0;
        D_801EC8B8->Rot.vx = 0;
        yaw = effect->AnimationFrame << 5;
        D_801EC8B8->Rot.vy = yaw;
        RotMatrixYXZ(&D_801EC8B8->Rot, &D_801EC8B8->Matrix);
        D_801EC8B8->Matrix.t[0] = D_801EC8B8->Matrix.t[1] = D_801EC8B8->Matrix.t[2] = 0;
        CompMatrix(&D_801EE9AC, &D_801EC8B8->Matrix, &D_801EC8B8->Matrix);
        firstScale = &D_801EC8A0;
        *firstScale = (((frame << 12) / 30) * 0x2000) >> 12;
        CompMatrix(&D_801EC8B8->Matrix, (MATRIX*)((u8*)firstScale - 8), &D_801EC8B8->Composed);
        SetRotMatrix(&D_801EC8B8->Composed);
        SetTransMatrix(&D_801EC8B8->Composed);
        D_80163C74 = func_800D29D4(&D_801EC888, g_cDb->unk70, 12, D_80163C74);
    } else if ((frame -= 30) < 28) {
        D_801EC8B8->Rot.vz = 0;
        D_801EC8B8->Rot.vx = 0;
        yaw = effect->AnimationFrame << 5;
        D_801EC8B8->Rot.vy = yaw;
        RotMatrixYXZ(&D_801EC8B8->Rot, &D_801EC8B8->Matrix);
        D_801EC8B8->Matrix.t[0] = D_801EC8B8->Matrix.t[1] = D_801EC8B8->Matrix.t[2] = 0;
        CompMatrix(&D_801EE9AC, &D_801EC8B8->Matrix, &D_801EC8B8->Matrix);
        if (frame >= 18) {
            frame -= 18;
            D_801EC888.color = (frame << 12) / 10;
            SetFarColor(0, 0, 0);
        }
        offset = 16000 - (effect->AnimationFrame * 500) % 16000;
        if (offset < 8000) {
            flip = 0;
        } else {
            offset -= 8000;
            flip = 1;
        }
        scale = &D_801EC8A0;
        *scale = 0x1000;
        CompMatrix(&D_801EC8B8->Matrix, (MATRIX*)((u8*)scale - 8), &D_801EC8B8->Composed);
        SetRotMatrix(&D_801EC8B8->Composed);
        SetTransMatrix(&D_801EC8B8->Composed);
        // The assembly helper overwrites its unused ordering-table argument.
        for (i = 0; i < 3; i++) {
            D_80163C74 = func_801B0DA8(&D_801EC888, orderingTable, 0, D_80163C74, offset, flip);
            offset -= 8000;
            flip ^= 1;
        }
    } else {
        effect->StartFrame = -1;
        return;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

s32 func_801B40F4(s32 distance) {
    s32 index;
    s32 fraction;
    s32 height;

    distance /= 48;
    index = distance / 6;
    if (index >= 16) {
        height = 0;
    } else {
        fraction = (distance - index * 6) << 12;
        height = D_801EC834->vertex[index][0].vy +
                 (((D_801EC834->vertex[index + 1][0].vy - D_801EC834->vertex[index][0].vy) * (fraction / 6)) >> 12);
    }
    return height;
}

void func_801B4198(void) {
    KnightsData* effect;
    POLY_FT4* prim;
    s32 frame;
    s32 startFrame;
    s32 fade;
    s32 color;
    u16 x0;
    u16 y0;
    s16 xEnd;
    s16 yEnd;
    u8 uBase;
    u8 vBase;
    u8 uEnd;
    u8 vEnd;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    prim = D_80163C74;
    if (frame < 5) {
        *(u32*)&prim->r0 = 0x2C808080;
    } else {
        frame -= 5;
        if (frame < 5) {
            fade = (s32)((0x1000 - ((frame << 0xC) / 5)) << 7) >> 0xC;
            color = (fade << 8) | 0x2E000000;
            *(s32*)&prim->r0 = fade | color | (fade << 0x10);
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801EE9AC);
    SetTransMatrix(&D_801EE9AC);
    D_801EC8BC->otz =
        RotTransPers((SVECTOR*)&effect->Amplitude, (long*)&prim->x0, (long*)&D_801EC8BC->p, (long*)&D_801EC8BC->flag);
    if (!(D_801EC8BC->flag & 0x60000)) {
        startFrame = effect->StartFrame;
        prim->tag = 0x09000000;
        PSYZ_TAG_WORD(prim, 0x09000000);
        x0 = prim->x0;
        y0 = prim->y0;
        xEnd = x0 + startFrame;
        yEnd = y0 + startFrame;
        prim->x2 = x0;
        prim->x3 = xEnd;
        prim->x1 = xEnd;
        prim->y1 = y0;
        prim->y3 = yEnd;
        prim->y2 = yEnd;
        uBase = effect->unk1E;
        uEnd = uBase + startFrame;
        prim->u2 = uBase;
        prim->u0 = uBase;
        prim->u3 = uEnd;
        prim->u1 = uEnd;
        vBase = effect->unk1F;
        vEnd = vBase + startFrame;
        prim->v1 = vBase;
        prim->v0 = vBase;
        prim->v3 = vEnd;
        prim->v2 = vEnd;
        prim->tpage = 0x12D;
        AddPrim(&g_cDb->unk70[(s32)D_801EC8BC->otz >> 2], prim);
        D_80163C74 = prim + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Amplitude = (u16)effect->Amplitude + (u16)effect->unk0C;
        effect->AttackFrames = (u16)effect->AttackFrames + (u16)effect->unk0E;
        effect->HoldFrames = (u16)effect->HoldFrames + (u16)effect->unk10;
        effect->unk0C = (s16)((s32)(effect->unk0C * 0xD) >> 4);
        effect->unk0E = (s16)((s32)(effect->unk0E * 0xD) >> 4);
        effect->unk10 = (s16)((s32)(effect->unk10 * 0xD) >> 4);
    }
}

void func_801B440C(void) {
    KnightsData* effect;
    KnightsData* particle;
    s16 frame;
    s32 elapsed;
    s32 shake;
    s32 angle;
    s32 radius;
    s32 horizontal;
    s32 roll;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        shake = 0x700;
        if (frame >= 0xA) {
            elapsed = frame - 0xA;
            if (elapsed >= 0x1E) {
                effect->StartFrame = -1;
                return;
            }
            shake = (s32)((0x1000 - ((elapsed << 0xC) / 30)) * 0x700) >> 0xC;
        }
        D_801EC8C0 = shake + D_801EC8C0;
        while (shake >= 0x100) {
            shake -= 0x100;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B4198)];
            particle->StartFrame = (rand() & 1) + 1;
            angle = rand() & 0x7FF;
            radius = ((func_801B1E7C(rand() & 0xFFF, 0x1FF) << 11) >> 12) + 0x800;
            radius = (radius * 0x1200) >> 12;
            particle->Amplitude = (rsin(angle) * radius) >> 12;
            particle->AttackFrames = func_801B40F4(radius);
            horizontal = rcos(angle) * radius;
            // Convert position to velocity with a 1/64 fixed-point scale.
            particle->unk0C = (particle->Amplitude * 0x400) >> 16;
            particle->HoldFrames = horizontal >> 12;
            roll = rand();
            particle->unk10 = (particle->HoldFrames * 0x400) >> 16;
            particle->unk0E = -(roll % 100 + 200);
            particle->unk1E = ((effect->Amplitude + 0x1200) * 0xBD) / 9216;
            particle->unk1F = ((effect->HoldFrames + 0x1200) * 0xBD) / 9216;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4694(void);

void func_801B4694(void) {
    BattleModel* model;
    KnightsData* effect;
    KnightsData* linked;
    s32 angle;
    s32 height;
    s32 offset;
    s32 frame;
    s32 dx;
    s32 dz;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = &g_BattleModels[effect->StartFrame];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            *(SVECTOR*)&effect->Amplitude = model->rootTrans;
            effect->unk1C = model->specialFlags;
            model->specialFlags |= 0x10;
            BattleGetMatrixPosition(&model->boneTransforms[model->boneIndices[0]], &D_801EC8D4->Rot);
            effect->unk10 = (u16)effect->AttackFrames - (u16)D_801EC8D4->Rot.vy;
        }
        if (!((D_801EE9D4 >> effect->StartFrame) & 1)) {
            angle = effect->unk0C;
            height = effect->unk10;
        } else {
            linked = D_801FA748[D_801FA73C[effect->StartFrame]];
            angle = linked->unk0C;
            height = linked->unk10;
        }
        frame = effect->AnimationFrame;
        if (frame < 39) {
            dx = model->rootTrans.vx - D_801EC334.t[0];
            dz = model->rootTrans.vz - D_801EC334.t[2];
            model->rootTrans.vy = (u16)effect->AttackFrames + func_801B40F4(SquareRoot0(dx * dx + dz * dz) / 48);
            if (!((u16)effect->unk1C & 0x10)) {
                D_801EC8D4->Rot.vz = 0;
                D_801EC8D4->Rot.vy = 0;
                D_801EC8D4->Rot.vx = 0;
                RotMatrixYXZ(&D_801EC8D4->Rot, &D_801EC8D4->Matrix);
                if (model->modelSetting3 == -1) {
                    offset = -effect->AttackFrames;
                    D_801EC8D4->Matrix.t[1] = offset;
                    D_801EC8D4->Matrix.t[0] = offset;
                    D_801EC8D4->Matrix.t[2] = 0;
                } else {
                    D_801EC8D4->Matrix.t[0] = model->boneTransforms[0].trans.vx;
                    D_801EC8D4->Matrix.t[1] = -effect->AttackFrames;
                    D_801EC8D4->Matrix.t[2] = model->boneTransforms[0].trans.vz + model->modelSetting3;
                }
                D_801EC8D4->Scale.vx = model->modelSetting1;
                D_801EC8D4->Scale.vy = 0;
                D_801EC8D4->Scale.vz = model->modelSetting2;
                ScaleMatrix(&D_801EC8D4->Matrix, &D_801EC8D4->Scale);
                CompMatrix(&model->stageMatrix, &D_801EC8D4->Matrix, &D_801EC8D4->Matrix);
                SetRotMatrix(&D_801EC8D4->Matrix);
                SetTransMatrix(&D_801EC8D4->Matrix);
                BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x20);
                D_80163C74 = func_800D29D4(&D_801EC8C4, (u32**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
                BattleAddDrawModePrim(&g_cDb->unk70[0xFFF], 0x40);
            }
        } else {
            frame -= 39;
            if (frame < 30) {
                if (frame == 0) {
                    effect->unk0E = 0;
                }
                model->rootTrans.vy = (u16)model->rootTrans.vy + (u16)effect->unk0E;
                if (model->rootTrans.vy >= 25001) {
                    model->rootTrans.vy = 25000;
                }
                effect->unk0E = (u16)effect->unk0E + 50;
            } else {
                frame -= 30;
                if (frame < 955) {
                    model->rootTrans.vy = height + ((rsin(angle + (frame << 7)) * 50) >> 12);
                } else {
                    frame -= 955;
                    if (frame >= 75) {
                        model->rootTrans = *(SVECTOR*)&effect->Amplitude;
                        model->specialFlags = (model->specialFlags & 0xEB) | ((u8)effect->unk1C & 0x14);
                        effect->StartFrame = -1;
                        return;
                    }
                    if (frame == 0) {
                        model->rootTrans.vy = height;
                        model->specialFlags |= 4;
                    }
                }
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4B04(s32 startFrame) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B4694)];
    effect->StartFrame = startFrame;
    effect->unk0C = rand() & 0xFFF;
    D_801FA748[startFrame] = effect;
}

void func_801B4B70(MATRIX* arg0, MATRIX* arg1, MATRIX* arg2) {
    arg2->t[0] = arg1->t[0] - arg0->t[0];
    arg2->t[1] = arg1->t[1] - arg0->t[1];
    arg2->t[2] = arg1->t[2] - arg0->t[2];
    TransposeMatrix(arg0, arg2);
    ApplyMatrixLV(arg2, (VECTOR*)arg2->t, (VECTOR*)arg2->t);
    MulMatrix2(arg1, arg2);
}

void func_801B4BF8(void) {
    KnightsData* effect;
    LINE_G3* line;
    s32 height;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    height = (rsin((effect->AnimationFrame << 12) / 8) * 100) >> 12;
    line = D_80163C74;
    D_801EC8EA = height;
    D_801EC8DA[0] = -height;
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, &D_801EC8F0->matrix);
    SetRotMatrix(&D_801EE9AC);
    SetTransMatrix(&D_801EE9AC);
    RotTrans((SVECTOR*)&effect->Amplitude, (VECTOR*)D_801EC8F0->matrix.t, &D_801EC8F0->flag);
    SetRotMatrix(&D_801EC8F0->matrix);
    SetTransMatrix(&D_801EC8F0->matrix);
    D_801EC8F0->depth = RotTransPers3((SVECTOR*)&D_801EC8DA[-1], (SVECTOR*)&D_801EC8DA[3], (SVECTOR*)&D_801EC8DA[7],
                                      &line->x0, &line->x1, &line->x2, &D_801EC8F0->perspective, &D_801EC8F0->flag);
    if (!(D_801EC8F0->flag & 0x60000)) {
        setlen(line, 7);
        setcode(line, 0x58);
        line->pad = 0x55555555;
        *(u32*)&line->r0 = 0x5A000000;
        *(u32*)&line->r1 = 0x808080;
        *(u32*)&line->r2 = 0;
        addPrim(&g_cDb->unk70[D_801EC8F0->depth >> 2], line);
        D_80163C74 = line + 1;
    }
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 8) {
            effect->StartFrame = -1;
            return;
        }
        effect->unk10 = (u16)effect->unk10 + 0x200 + rand() % 1024;
    }
}

void func_801B4E78(void);

typedef struct {
    SVECTOR Point[2];
    CVECTOR Color;
} KnightsRibbonSegment;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Previous[2];
    KnightsRibbonSegment* Segment;
    KnightsAnimModel* Model;
    s16 EndFrame;
    s16 pad1E;
} KnightsRibbonData;

typedef struct {
    /* 0x00 */ s32 Depth;
    /* 0x04 */ s32 Perspective;
    /* 0x08 */ s32 Flags;
    /* 0x0C */ SVECTOR Endpoint[2];
    /* 0x1C */ SVECTOR Current[2];
    /* 0x2C */ SVECTOR Center;
    /* 0x34 */ SVECTOR Previous[2];
    /* 0x44 */ VECTOR Direction;
    /* 0x54 */ char pad54[0x10];
    /* 0x64 */ MATRIX Matrix;
    /* 0x84 */ CVECTOR Color;
} KnightsRibbonRender;

extern KnightsRibbonRender* D_801EC914;
extern MATRIX D_801EC8F4;
void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);
s32 abs(s32 value);

void func_801B4E78(void) {
    KnightsRibbonData* effect;
    KnightsAnimModel* model;
    KnightsRibbonSegment* segment;
    POLY_G4* primitive;
    s32 radius0;
    s32 radius1;
    s32 weight0;
    s32 weight1;
    s32 total;
    s32 i;
    s32 progress;
    s32 previous;
    s32 x, y, z;
    s16 frame;
    s32 ratio0;
    s32 ratio1;

    effect = (KnightsRibbonData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    model = effect->Model;
    segment = effect->Segment;
    if (model->Active & 1) {
        SetRotMatrix(&model->animSub[(s16)model->unkBB0].m);
        SetTransMatrix(&model->animSub[(s16)model->unkBB0].m);
    } else {
        BattleComputeRelativeMatrix(&D_801EE9AC, &model->animSub[(s16)model->unkBB0].m, &D_801EC914->Matrix);
        SetRotMatrix(&D_801EC914->Matrix);
        SetTransMatrix(&D_801EC914->Matrix);
    }
    RotTrans(&segment->Point[0], &D_801EC914->Direction, &D_801EC914->Flags);
    D_801EC914->Endpoint[0].vx = D_801EC914->Direction.vx;
    D_801EC914->Endpoint[0].vy = D_801EC914->Direction.vy;
    D_801EC914->Endpoint[0].vz = D_801EC914->Direction.vz;
    RotTrans(&segment->Point[1], &D_801EC914->Direction, &D_801EC914->Flags);
    D_801EC914->Endpoint[1].vx = D_801EC914->Direction.vx;
    D_801EC914->Endpoint[1].vy = D_801EC914->Direction.vy;
    D_801EC914->Endpoint[1].vz = D_801EC914->Direction.vz;
    radius0 = (abs(segment->Point[0].vz) * model->Scale) >> 12;
    radius1 = (abs(segment->Point[1].vz) * model->Scale) >> 12;
    total = radius0 + radius1;
    if (total != 0) {
        ratio0 = (radius0 << 12) / total;
        ratio1 = (radius1 << 12) / total;
        weight0 = ratio0 < 0 ? -ratio0 : ratio0;
        weight1 = ratio1 < 0 ? -ratio1 : ratio1;
    } else {
        weight1 = 0;
        weight0 = 0;
    }
    D_801EC914->Previous[0] = effect->Previous[0];
    D_801EC914->Previous[1] = effect->Previous[1];
    SetFarColor(0, 0, 0);
    previous = 0;
    if (effect->AnimationFrame >= 2) {
        if (model->Active & 1) {
            SetRotMatrix(&D_801EC8F4);
            SetTransMatrix(&D_801EC8F4);
        } else {
            SetRotMatrix(&D_801EE9AC);
            SetTransMatrix(&D_801EE9AC);
        }
        primitive = D_80163C74;
        for (i = 1; i < 9; i++) {
            progress = (i << 12) / 8;
            D_801EC914->Current[0].vx =
                effect->Previous[0].vx + (((D_801EC914->Endpoint[0].vx - effect->Previous[0].vx) * progress) >> 12);
            D_801EC914->Current[0].vy =
                effect->Previous[0].vy + (((D_801EC914->Endpoint[0].vy - effect->Previous[0].vy) * progress) >> 12);
            D_801EC914->Current[0].vz =
                effect->Previous[0].vz + (((D_801EC914->Endpoint[0].vz - effect->Previous[0].vz) * progress) >> 12);
            D_801EC914->Current[1].vx =
                effect->Previous[1].vx + (((D_801EC914->Endpoint[1].vx - effect->Previous[1].vx) * progress) >> 12);
            D_801EC914->Current[1].vy =
                effect->Previous[1].vy + (((D_801EC914->Endpoint[1].vy - effect->Previous[1].vy) * progress) >> 12);
            D_801EC914->Current[1].vz =
                effect->Previous[1].vz + (((D_801EC914->Endpoint[1].vz - effect->Previous[1].vz) * progress) >> 12);
            D_801EC914->Center.vx =
                ((D_801EC914->Current[0].vx * weight1) + (D_801EC914->Current[1].vx * weight0)) >> 12;
            D_801EC914->Center.vy =
                ((D_801EC914->Current[0].vy * weight1) + (D_801EC914->Current[1].vy * weight0)) >> 12;
            D_801EC914->Center.vz =
                ((D_801EC914->Current[0].vz * weight1) + (D_801EC914->Current[1].vz * weight0)) >> 12;
            D_801EC914->Direction.vx = D_801EC914->Current[0].vx - D_801EC914->Center.vx;
            D_801EC914->Direction.vy = D_801EC914->Current[0].vy - D_801EC914->Center.vy;
            D_801EC914->Direction.vz = D_801EC914->Current[0].vz - D_801EC914->Center.vz;
            VectorNormal(&D_801EC914->Direction, &D_801EC914->Direction);
            x = radius0 * D_801EC914->Direction.vx;
            y = radius0 * D_801EC914->Direction.vy;
            D_801EC914->Direction.vx = D_801EC914->Current[1].vx - D_801EC914->Center.vx;
            D_801EC914->Direction.vy = D_801EC914->Current[1].vy - D_801EC914->Center.vy;
            z = radius0 * D_801EC914->Direction.vz;
            D_801EC914->Direction.vz = D_801EC914->Current[1].vz - D_801EC914->Center.vz;
            D_801EC914->Current[0].vx = D_801EC914->Center.vx + (x >> 12);
            D_801EC914->Current[0].vy = D_801EC914->Center.vy + (y >> 12);
            D_801EC914->Current[0].vz = D_801EC914->Center.vz + (z >> 12);
            VectorNormal(&D_801EC914->Direction, &D_801EC914->Direction);
            D_801EC914->Current[1].vx = D_801EC914->Center.vx + ((radius1 * D_801EC914->Direction.vx) >> 12);
            D_801EC914->Current[1].vy = D_801EC914->Center.vy + ((radius1 * D_801EC914->Direction.vy) >> 12);
            D_801EC914->Current[1].vz = D_801EC914->Center.vz + ((radius1 * D_801EC914->Direction.vz) >> 12);
            D_801EC914->Depth = RotAverage4(
                &D_801EC914->Previous[0], &D_801EC914->Previous[1], &D_801EC914->Current[0], &D_801EC914->Current[1],
                (long*)&primitive->x0, (long*)&primitive->x1, (long*)&primitive->x2, (long*)&primitive->x3,
                &D_801EC914->Perspective, &D_801EC914->Flags);
            if (!(D_801EC914->Flags & 0x60000)) {
                primitive->tag = 0x08000000;
                PSYZ_TAG_WORD(primitive, 0x08000000);
                DpqColor(&segment->Color, 4096 - previous, &D_801EC914->Color);
                *(u32*)&primitive->r0 = *(u32*)&primitive->r1 = (*(u32*)&D_801EC914->Color & 0xFFFFFF) | 0x3A000000;
                DpqColor(&segment->Color, 4096 - progress, &D_801EC914->Color);
                *(u32*)&primitive->r2 = *(u32*)&primitive->r3 = *(u32*)&D_801EC914->Color;
                AddPrim(&g_cDb->unk70[D_801EC914->Depth >> 2], primitive);
                primitive++;
            }
            previous = progress;
            D_801EC914->Previous[0] = D_801EC914->Current[0];
            D_801EC914->Previous[1] = D_801EC914->Current[1];
        }
        D_80163C74 = primitive;
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= effect->EndFrame - 1) {
            effect->StartFrame = -1;
        }
        effect->Previous[0] = D_801EC914->Endpoint[0];
        effect->Previous[1] = D_801EC914->Endpoint[1];
    }
}

void func_801B5670(s32 arg0, s32 arg1, s32 arg2) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B4E78)];
    effect->unk18 = arg0;
    effect->unk1C = arg1;
    effect->unk14 = arg2;
}

void func_801B56D4(KnightsAnimModel* model) {
    s32 i;
    BattleModelSub* bone;
    KnightsData* effect;

    switch (model->unkBA8) {
    case 1:
        D_801EC928->Direction.vx = model->Pos.vx - model->Rot.vx;
        D_801EC928->Direction.vy = model->Pos.vy - model->Rot.vy;
        D_801EC928->Direction.vz = model->Pos.vz - model->Rot.vz;
        BattleMatrixFromDirection(&D_801EC928->Direction, &D_801EC928->Matrix);
        break;
    case 2:
        D_801EC928->Direction.vx = -model->Rot.vx;
        D_801EC928->Direction.vy = -model->Rot.vy;
        D_801EC928->Direction.vz = -model->Rot.vz;
        BattleMatrixFromDirection(&D_801EC928->Direction, &D_801EC928->Matrix);
        break;
    default:
        RotMatrixYXZ(&model->Rot, &D_801EC928->Matrix);
        break;
    }
    RotMatrixYXZ(&model->RootRot, &D_801EC928->Composed);
    MulMatrix(&D_801EC928->Matrix, &D_801EC928->Composed);
    D_801EC928->Matrix.t[0] = model->Pos.vx;
    D_801EC928->Matrix.t[1] = model->Pos.vy;
    D_801EC928->Matrix.t[2] = model->Pos.vz;
    if (!(model->Active & 1)) {
        BattleComputeRelativeMatrix(&model->Matrix, &D_801EC928->Matrix, &D_801EC928->Composed);
        model->RelativePos.vx = D_801EC928->Composed.t[0];
        model->RelativePos.vy = D_801EC928->Composed.t[1];
        model->RelativePos.vz = D_801EC928->Composed.t[2];
        CompMatrix(&D_801EE9AC, &D_801EC928->Composed, &D_801EC928->Matrix);
    }
    D_801EC928->Scale.vx = D_801EC928->Scale.vy = D_801EC928->Scale.vz = model->Scale;
    ScaleMatrix(&D_801EC928->Matrix, &D_801EC928->Scale);
    SetFarColor(255, 255, 255);
    D_801EC918.color = model->unkBAA;
    for (i = 0; i < model->animItems; i++) {
        bone = &model->animSub[i];
        RotMatrixYXZ(&bone->rot, &D_801EC928->Composed);
        D_801EC928->Composed.t[0] = model->animSub[i].trans.vx;
        D_801EC928->Composed.t[1] = model->animSub[i].trans.vy;
        D_801EC928->Composed.t[2] = model->animSub[i].trans.vz;
        if (i == 0) {
            CompMatrix(&D_801EC928->Matrix, &D_801EC928->Composed, &model->animSub[0].m);
        } else {
            CompMatrix(model->animSub[i].parentMatrix, &D_801EC928->Composed, &bone->m);
        }
        D_801EC918.model = (s32*)model->unkAD4[i];
        if (D_801EC918.model != NULL) {
            SetRotMatrix(&model->animSub[i].m);
            SetTransMatrix(&model->animSub[i].m);
            D_80163C74 = func_800D29D4(&D_801EC918, (u_long**)g_cDb->unk70, 12, D_80163C74);
        }
    }
    if (D_80062D98 == 0 && model->unkBAA != 0) {
        BattleComputeRelativeMatrix(&D_801EE9AC, &D_801EC928->Matrix, &D_801EC928->Matrix);
        for (i = 0; i < 2; i++) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B4BF8)];
            effect->Amplitude = (s16)(D_801EC928->Matrix.t[0] - 200) + rand() % 400;
            effect->AttackFrames = (s16)(D_801EC928->Matrix.t[1] - 200) + rand() % 400;
            effect->HoldFrames = (s16)(D_801EC928->Matrix.t[2] - 200) + rand() % 400;
            effect->unk0C = effect->unk0E = 0;
            effect->unk10 = rand();
        }
    }
}

s32 BattleModelReadAnimStream(void* arg0, s32 arg1, s16 nItems, u8* arg3);

void func_801B5B24(KnightsAnimModel* arg0) {
    s32 offset;
    s32 result;

    offset = arg0->animOffset;
    if (offset != -1) {
        result = BattleModelReadAnimStream(arg0->animSub, offset, arg0->animItems, arg0->animStream);
        arg0->animOffset = result;
        if (result == 0) {
            arg0->animOffset = -1;
        }
    }
}

void func_801B5B7C(u16* animation, KnightsAnimModel* model) {
    KnightsAnimRef* refs;
    s32 count;
    s32 index;
    s32 i;
    u32 offset;

    model->animItems = *animation + 1;
    count = model->animItems;
    refs = (KnightsAnimRef*)(animation + 2);
    for (i = 0; i < count; i++) {
        index = refs->index;
        model->animSub[i].trans.vy = 0;
        model->animSub[i].trans.vx = 0;
        model->animSub[i].parentMatrix = &model->animSub[index].m;
        model->animSub[i].trans.vz = model->unkA70[refs->index];
        model->unkA70[i] = refs->unk02;
        offset = refs->offset & 0x7FFFFFFF;
        if (offset != 0) {
            model->unkAD4[i] = (u8*)animation + offset;
        } else {
            model->unkAD4[i] = NULL;
        }
        refs++;
    }
}

void func_801B5C5C(s32* data, KnightsAnimModel* model, void (*callback)(void)) {
    SVECTOR target;
    SVECTOR eye;
    MATRIX matrix;
    KnightsData* effect;
    s32 offset;
    u16 modelType;
    void* modelData;

    effect = &g_BattleEffectSlots[BattleEffectRegister(callback)];
    func_800C610C();
    func_801B5B7C((u16*)(data + data[1]), model);
    offset = data[2];
    model->animOffset = 0;
    model->Rot.vz = 0;
    model->Rot.vy = 0;
    model->Rot.vx = 0;
    model->unkBA8 = 0;
    model->RootRot.vz = 0;
    model->RootRot.vy = 0;
    model->RootRot.vx = 0;
    model->Scale = 0x1000;
    model->animStream = (u8*)(data + offset);
    modelType = D_801EC354[D_801EC92C];
    model->unkBAA = 0;
    model->unkBB0 = modelType;
    modelData = D_801EC370[D_801EC92C];
    model->Active = 0;
    model->Model = modelData;
    effect->unk14 = (s32)model;
    ApplyMatrixSV(&D_801EC334, &D_801EC3A4[D_801EC92C][0], &target);
    target.vx = (u16)target.vx + (u16)D_801EC334.t[0];
    target.vy = (u16)target.vy + (u16)D_801EC334.t[1];
    target.vz = (u16)target.vz + (u16)D_801EC334.t[2];
    ApplyMatrixSV(&D_801EC334, &D_801EC3A4[D_801EC92C][1], &eye);
    eye.vx = (u16)eye.vx + (u16)D_801EC334.t[0];
    eye.vy = (u16)eye.vy + (u16)D_801EC334.t[1];
    eye.vz = (u16)eye.vz + (u16)D_801EC334.t[2];
    BattleLookAt(&matrix, &eye, &target, &D_800E7D10);
    CompMatrix(&matrix, &D_801EC334, &model->Matrix);
    D_801EC92C += 1;
}

void func_801B5E4C(void) {
    KnightsQueueEvent* event;
    s32 next;
    s32 target;
    s32 terminator;
    u8* targets;
    u8* previousTargets;

    if (D_80062D98 == 0) {
        terminator = 0xFF;
        targets = D_801517F0;
        previousTargets = targets - 1;
        while (1) {
            target = *(u8*)(D_801EC930 + (u32)targets);
            if (target == terminator) {
                break;
            }
            event = (KnightsQueueEvent*)BattleEventQueuePush(10);
            event->TargetIndex = target;
            event->unk10 = D_801EC930;
            next = D_801EC930 + 1;
            D_801EC930 = next;
            if (*(u8*)(next + (u32)targets) <= *(u8*)(next + (u32)previousTargets)) {
                break;
            }
        }
    }
}

void func_801B5F0C(void) {
    KnightsData* effect;
    s16 nextFrame;
    u16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0070((SVECTOR*)&effect->Amplitude, 0x6000, 0);
    frameSlot = &D_801EC93C;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= (s32)D_801C8F74[0]) {
            effect->StartFrame = -1;
            return;
        }
        effect->Amplitude += effect->unk0C;
        effect->AttackFrames += effect->unk0E;
        effect->HoldFrames += effect->unk10;
        effect->unk0C = (effect->unk0C * 0xF) >> 4;
        effect->unk0E = (effect->unk0E * 0xF) >> 4;
        effect->unk10 = (effect->unk10 * 0xF) >> 4;
    }
}

s32 rand();
typedef struct {
    /* 0x00 */ u8 bytes[8];
} Block;

void func_801B603C(SVECTOR* pos) {
    SVECTOR dir;
    SVECTOR rot;
    VECTOR delta;
    MATRIX mtx;
    KnightsData* effect;
    s32 actor;
    s32 i;

    if (D_80062D98 == 0) {
        for (actor = 0; actor < 10; actor++) {
            if ((D_801EE9CC >> actor) & 1) {
                for (i = 0; i < 3; i++) {
                    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B5F0C)];
                    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &dir);
                    *(Block*)&effect->Amplitude = *(Block*)&dir;
                    delta.vx = dir.vx - pos->vx;
                    delta.vy = dir.vy - pos->vy;
                    delta.vz = dir.vz - pos->vz;
                    VectorNormalS(&delta, &dir);
                    dir.vx >>= 4;
                    dir.vy >>= 4;
                    dir.vz >>= 4;
                    rot.vx = rand() % 0x200 - 0x100;
                    rot.vy = rand() % 0x200 - 0x100;
                    rot.vz = rand() % 0x200 - 0x100;
                    RotMatrixYXZ(&rot, &mtx);
                    ApplyMatrixSV(&mtx, &dir, (SVECTOR*)&effect->unk0C);
                }
            }
        }
    }
}

static void func_801B6248(void) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0) {
        func_800D5138(1);
    } else if (effect->AnimationFrame == 1) {
        BattleFixedPointRampReconfigure(7);
        effect->StartFrame = -1;
    }
    effect->AnimationFrame++;
}

void func_801B603C(SVECTOR* pos);

void func_801B62D4(u8* arg0) {
    SVECTOR pos;
    s16 index;

    index = *(s16*)(arg0 + 0xBB0);
    func_801B0264((MATRIX*)(arg0 + ((index * 0x34) + 0x40)), &pos);
    func_801B603C(&pos);
}

void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);

void func_801B631C(ModelRenderDesc* model, u32** arg1, s32 arg2, void* arg3, CVECTOR* color, s32 depth) {
    CVECTOR farColor;
    s16 grey;

    SetFarColor(0, 0, 0);
    DpqColor(color, depth, &farColor);
    grey = model->color;
    model->color = grey + ((s32)((0x1000 - grey) * depth) >> 0xC);
    SetFarColor(farColor.r, farColor.g, farColor.b);
    func_800D29D4(model, arg1, arg2, arg3);
}

void func_801B63E4(void);

void func_801B63E4(void) {
    KnightsData* effect;
    KnightsParticleConfig* config;
    s32 progress;
    s32 wave;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    config = *(KnightsParticleConfig**)&effect->unk0C;
    progress = (effect->AnimationFrame << 12) / config->Duration;
    wave = func_801B1E7C(progress, config->RotationEase);
    D_801EC950->Rot.vz = 0;
    D_801EC950->Rot.vx = 0;
    D_801EC950->Rot.vy = (config->Rotation * wave) >> 12;
    RotMatrixYXZ(&D_801EC950->Rot, &D_801EC950->Matrix);
    RotMatrixYXZ(&config->Rot, &D_801EC950->Composed);
    MulMatrix2(&D_801EC950->Composed, &D_801EC950->Matrix);
    D_801EC950->Matrix.t[0] = effect->Amplitude;
    D_801EC950->Matrix.t[1] = effect->AttackFrames;
    D_801EC950->Matrix.t[2] = effect->HoldFrames;
    wave = func_801B1E7C(progress, config->ScaleEase);
    scale = config->StartScale + (((config->EndScale - config->StartScale) * wave) >> 12);
    D_801EC950->Scale.vz = scale;
    D_801EC950->Scale.vy = scale;
    D_801EC950->Scale.vx = scale;
    ScaleMatrix(&D_801EC950->Matrix, &D_801EC950->Scale);
    D_801EC940.color = func_801B1E7C(progress, config->FadeEase);
    CompMatrix(&D_801EE9AC, &D_801EC950->Matrix, &D_801EC950->Matrix);
    SetRotMatrix(&D_801EC950->Matrix);
    SetTransMatrix(&D_801EC950->Matrix);
    D_801EC940.model = (void*)config->unk00;
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EC940, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= config->Duration) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B6624(KnightsParticleConfig* config, SVECTOR* pos) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B63E4)];
    effect->Amplitude = (u16)pos->vx;
    effect->AttackFrames = (u16)pos->vy;
    effect->HoldFrames = (u16)pos->vz;
    *(KnightsParticleConfig**)&effect->unk0C = config;
}

static void func_801B6690(s32 actor, s32 callbackArg) { func_801B6624(&D_801EC954, &D_801EE9D8[actor]); }

static void func_801B66C4(void) {
    KnightsData* effect;
    s32 actor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (actor = 0; actor < 10; actor++) {
                if ((D_801EE9CC >> actor) & 1) {
                    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &D_801EE9D8[actor]);
                }
            }
        }
        MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B6690);
        effect->AnimationFrame++;
        if (effect->AnimationFrame > 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B67C4(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 progress;
    s16 rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 86, (s32)&D_801EC974);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 50) {
            func_801B62D4((u8*)model);
            BattleEffectRegister(func_801B66C4);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 30) {
            if (frame == 0) {
                model->unkBA8 = 1;
                model->Rot.vy = -500;
                model->Rot.vx = 0;
                model->Rot.vz = 10000;
            }
            progress = func_801B1E7C((frame << 12) / 30, -0x3D0);
            rotation = (-(progress << 10) >> 12) + 0x400;
            D_801ED1E4 = 3000;
            D_801ED1E8 = (progress << 11) >> 12;
            model->Scale = progress;
            model->unkBAA = 0x1000 - progress;
            D_801EC988->Scale.vy = 0x1000;
            model->RootRot.vx = model->RootRot.vz = rotation;
        } else {
            frame -= 30;
            if (frame < 26) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                    model->RootRot.vz = 0;
                    model->RootRot.vx = 0;
                }
                D_801ED1E8 = 0x800;
                D_801ED1E4 = 3000;
                D_801EC988->Scale.vy = 0x1000;
            } else {
                frame -= 26;
                if (frame < 30) {
                    if (frame == 0) {
                        model->unkBA8 = 2;
                        model->Rot.vx = -model->Pos.vx;
                        model->Rot.vy = -500 - model->Pos.vy;
                        model->Rot.vz = 10000 - model->Pos.vz;
                    }
                    progress = func_801B1E7C((frame << 12) / 30, -0x1E0);
                    D_801ED1E8 = ((progress << 11) >> 12) + 0x800;
                    D_801ED1E4 = ((progress * 7000) >> 12) + 3000;
                    model->Scale = (-(progress << 12) >> 12) + 0x1000;
                    model->unkBAA = progress;
                    D_801EC988->Scale.vy = 0x400;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        D_801EC988->Rot.vx = -0x300;
        D_801EC988->Rot.vy = -0x280;
        D_801EC988->Rot.vz = -0x100;
        RotMatrixYXZ(&D_801EC988->Rot, &D_801EC988->Matrix);
        D_801EC988->Scale.vz = 0x1000;
        D_801EC988->Scale.vx = 0x1000;
        ScaleMatrix(&D_801EC988->Matrix, &D_801EC988->Scale);
        D_801EC988->Rot.vx = (rcos(D_801ED1E8) * D_801ED1E4) >> 12;
        D_801EC988->Rot.vy = (rsin(D_801ED1E8) * D_801ED1E4) >> 12;
        D_801EC988->Rot.vz = 0;
        ApplyMatrixSV(&D_801EC988->Matrix, &D_801EC988->Rot, &model->Pos);
        setVector(&model->Pos, model->Pos.vx, model->Pos.vy - 500, model->Pos.vz + 10000);
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801B6B78(s32 actor, s32 callbackArg) { func_801B6624(&D_801EC98C, &D_801EE9D8[actor]); }

static void func_801B6BAC(void) {
    KnightsData* effect;
    s32 actor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (actor = 0; actor < 10; actor++) {
                if ((D_801EE9CC >> actor) & 1) {
                    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &D_801EE9D8[actor]);
                }
            }
        }
        MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B6B78);
        effect->AnimationFrame++;
        if (effect->AnimationFrame > 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B6CAC(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 eased;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 0x48, (s32)&D_801EC9AC);
        func_801B5670((s32)model, 0x48, (s32)&D_801EC9C0);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 50) {
            func_801B62D4((u8*)model);
            BattleEffectRegister(func_801B6BAC);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 56) {
            if (frame == 0) {
                effect->AttackFrames = 5000;
                effect->Amplitude = 0;
                effect->HoldFrames = 0;
                model->Rot.vx = 0x480;
                model->Rot.vy = 0x800;
                model->Rot.vz = 0x800;
            }
            if (frame < 40) {
                eased = func_801B1E7C((frame << 12) / 40, -0x3D0);
                model->unkBAA = 0x1000 - eased;
            } else {
                model->unkBAA = 0;
            }
            frame = (frame << 12) / 56;
            eased = func_801B1E7C(frame, -0x3D0);
            model->Scale = ((eased * 0xF00) >> 12) + 0x100;
            eased = func_801B1E7C(frame, -0x3D0);
            effect->AttackFrames = ((eased * -12000) >> 12) + 5000;
        } else {
            frame -= 56;
            if (frame < 16) {
                frame = (frame << 12) / 16;
                model->unkBAA = func_801B1E7C(frame, 0x1FF);
                model->Scale = ((s32)-(func_801B1E7C(frame, 0x1FF) << 12) >> 12) + 0x1000;
                effect->AttackFrames = ((func_801B1E7C(frame, 0x1FF) * -8000) >> 12) - 7000;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
        D_801EC9D4->Rot.vx = 0x380;
        D_801EC9D4->Rot.vy = 0x800;
        D_801EC9D4->Rot.vz = 0x800;
        RotMatrixYXZ(&D_801EC9D4->Rot, &D_801EC9D4->Matrix);
        ApplyMatrixSV(&D_801EC9D4->Matrix, (SVECTOR*)&effect->Amplitude, &model->Pos);
        setVector(&model->Pos, model->Pos.vx, model->Pos.vy - 500, model->Pos.vz + 10000);
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

void func_801B6F9C(void) {
    KnightsData* effect;
    u16* frameSlot;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0070((SVECTOR*)&effect->Amplitude, 0x1000, 0);
    frameSlot = D_801EC9E0;
    *frameSlot = effect->AnimationFrame;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= (s32)D_801C8DEC[0]) {
            effect->StartFrame = -1;
            return;
        }
        effect->Amplitude += effect->unk0C;
        effect->AttackFrames += effect->unk0E;
        effect->HoldFrames += effect->unk10;
    }
}

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern ModelRenderDesc D_801EC9E4;
extern KnightsEffectTransform* D_801EC9F4;

void func_801B7090(void) {
    KnightsData* effect;
    s16 frame;
    s32 scale;
    s32 rotY;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        D_801EC9E4.flags = 0x80;
        D_801EC9E4.color = 0;
    } else if (frame - 0xA < 0xA) {
        D_801EC9E4.flags |= 8;
        D_801EC9E4.color = ((frame - 0xA) << 0xC) / 10;
    } else {
        effect->StartFrame = -1;
        return;
    }

    scale = (s32)(func_801B1E7C((effect->AnimationFrame << 0xC) / 20, 0x3FF) << 0xD) >> 0xC;
    D_801EC9F4->Scale.vz = scale;
    D_801EC9F4->Scale.vy = scale;
    D_801EC9F4->Scale.vx = scale;
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, &D_801EC9F4->Matrix);
    D_801EC9F4->Rot.vx = 0;
    rotY = effect->AnimationFrame;
    D_801EC9F4->Rot.vz = 0;
    D_801EC9F4->Rot.vy = rotY << 5;
    RotMatrixYXZ(&D_801EC9F4->Rot, &D_801EC9F4->Composed);
    MulMatrix0(&D_801EC9F4->Matrix, &D_801EC9F4->Composed, &D_801EC9F4->Composed);
    D_801EC9F4->Composed.t[0] = effect->Amplitude;
    D_801EC9F4->Composed.t[1] = effect->AttackFrames;
    D_801EC9F4->Composed.t[2] = effect->HoldFrames;
    CompMatrix(&D_801EE9AC, &D_801EC9F4->Composed, &D_801EC9F4->Composed);
    ScaleMatrix(&D_801EC9F4->Composed, &D_801EC9F4->Scale);
    SetRotMatrix(&D_801EC9F4->Composed);
    SetTransMatrix(&D_801EC9F4->Composed);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801EC9E4, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B72AC(void) {
    KnightsData* effect;
    MATRIX* matrix;
    s32 radius;
    s32 easing;
    s32 index;
    s32 x;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    easing = func_801B1E7C((effect->AnimationFrame << 12) / 15, 0x3FF);
    index = 0;
    D_801EC9F8.frameIndex = effect->AnimationFrame;
    radius = (easing * 5000) >> 12;
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, &D_801ECA04->Matrix);
    do {
        x = radius * rsin(index << 8);
        D_801ECA04->Rot.vy = 0;
        D_801ECA04->Rot.vx = x >> 12;
        D_801ECA04->Rot.vz = (radius * rcos(index << 8)) >> 12;
        ApplyMatrixSV(&D_801ECA04->Matrix, &D_801ECA04->Rot, &D_801ECA04->Rot);
        matrix = func_801B0070(&D_801ECA04->Rot, 0x2000, 0);
        // Identical arms preserve the depth reload.
        if (matrix->t[2] > D_801EE9AC.t[2]) {
            matrix->t[2] = (((matrix->t[2] - D_801EE9AC.t[2]) << 14) >> 12) + D_801EE9AC.t[2];
        } else {
            matrix->t[2] = (((matrix->t[2] - D_801EE9AC.t[2]) << 14) >> 12) + D_801EE9AC.t[2];
        }
        index++;
        if (matrix->t[2] > 0 && matrix->t[2] < 0x8000) {
            SetTransMatrix(matrix);
            D_80163C74 = func_800D4D90(&D_801EC9F8, (u_long**)g_cDb->unk70, 12, D_80163C74);
        }
    } while (index < 16);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 16) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7498(void) {
    KnightsData* effect;
    KnightsSpawnData* spawn;
    s32 i;
    u16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame < 5) {
            BattleComputeRelativeMatrix(&D_801EE9AC, &D_801ED204[0].animSub[30].m, &D_801ECA28->Matrix);
            D_801ECA28->Pos.vx = D_801ECA28->Pos.vy = 0;
            D_801ECA28->Pos.vz = D_801ED204[0].unkA70[30];
            ApplyMatrixSV(&D_801ECA28->Matrix, &D_801ECA28->Pos, &D_801ECA28->Pos);
            D_801ECA28->Pos.vx += D_801ECA28->Matrix.t[0];
            D_801ECA28->Pos.vy += D_801ECA28->Matrix.t[1];
            D_801ECA28->Pos.vz += D_801ECA28->Matrix.t[2];
            D_801ECA28->Velocity.vx = -D_801ECA28->Pos.vx / 16;
            D_801ECA28->Velocity.vy = -D_801ECA28->Pos.vy / 16;
            D_801ECA28->Velocity.vz = -D_801ECA28->Pos.vz / 16;
            for (i = 0; i < 5; i++) {
                spawn = (KnightsSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6F9C)];
                spawn->Pos = D_801ECA28->Pos;
                D_801ECA28->Rot.vx = rand() % 64 - 32;
                D_801ECA28->Rot.vy = rand() % 64 - 32;
                D_801ECA28->Rot.vz = rand() % 64 - 32;
                RotMatrixYXZ(&D_801ECA28->Rot, &D_801ECA28->Matrix);
                ApplyMatrixSV(&D_801ECA28->Matrix, &D_801ECA28->Velocity, &spawn->u.Velocity);
            }
        }
        frame = effect->AnimationFrame;
        if ((u32)(frame - 15) < 12 && ((s16)frame - 15) % 3 == 0) {
            i = ((s16)frame - 15) / 3;
            spawn = (KnightsSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7090)];
            spawn->Pos.vx = D_801ECA08[i].vx;
            spawn->Pos.vy = D_801ECA08[i].vy;
            spawn->Pos.vz = D_801ECA08[i].vz;
            spawn->u.Rot.vx = rand() & 0xFFF;
            spawn->u.Rot.vy = rand() & 0xFFF;
            spawn->u.Rot.vz = rand() & 0xFFF;
        }
        if (effect->AnimationFrame == 15 || effect->AnimationFrame == 20 || effect->AnimationFrame == 25) {
            spawn = (KnightsSpawnData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B72AC)];
            spawn->u.Rot.vx = 0x200;
            spawn->u.Rot.vy = 0x400;
            spawn->u.Rot.vz = rand() % 512 - 256;
        }
        if (effect->AnimationFrame == 20) {
            func_801B5E4C();
        }
        if (effect->AnimationFrame == 25) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B786C(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 progress;
    s32 wave;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 68, (s32)&D_801ECA2C);
        func_801B5670((s32)model, 68, (s32)&D_801ECA40);
        model->Active |= 1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 26) {
            BattleEffectRegister(func_801B7498);
        }
        frame = effect->AnimationFrame;
        if (frame < 15) {
            if (frame == 0) {
                model->unkBA8 = 1;
                model->Rot.vy = -500;
                model->Rot.vz = 15000;
                model->Rot.vx = 0;
                model->RootRot.vy = -0x300;
            }
            progress = func_801B1E7C((frame << 12) / 15, 0x1FF);
            D_801ED1EC = ((-(progress * 2000)) >> 12) + 8000;
            D_801ED1F0 = ((progress * 128) >> 12) + 0x300;
            model->Scale = progress;
            model->unkBAA = 0x1000 - progress;
        } else {
            frame -= 15;
            if (frame < 28) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                }
                D_801ED1F0 = 0x380;
                D_801ED1EC = 6000;
            } else {
                frame -= 28;
                if (frame < 25) {
                    if (frame == 0) {
                        model->unkBA8 = 2;
                        model->Rot.vx = -model->Pos.vx;
                        model->Rot.vy = -500 - model->Pos.vy;
                        model->Rot.vz = 15000 - model->Pos.vz;
                    }
                    progress = (frame << 12) / 25;
                    wave = func_801B1E7C(progress, -0x3C0);
                    D_801ED1F0 = ((wave * 640) >> 12) + 0x380;
                    D_801ED1EC = ((wave * 4000) >> 12) + 6000;
                    model->RootRot.vy = ((wave * 1024) >> 12) - 0x400;
                    wave = func_801B1E7C(progress, -0x4FF);
                    model->Scale = (-(wave << 12) >> 12) + 0x1000;
                    model->unkBAA = wave;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        D_801ECA54->Rot.vx = -0x380;
        D_801ECA54->Rot.vy = 0x400;
        D_801ECA54->Rot.vz = -0x400;
        RotMatrixYXZ(&D_801ECA54->Rot, &D_801ECA54->Composed);
        D_801ECA54->Rot.vx = (rcos(D_801ED1F0) * D_801ED1EC) >> 12;
        D_801ECA54->Rot.vy = (rsin(D_801ED1F0) * D_801ED1EC) >> 12;
        D_801ECA54->Rot.vz = 0;
        ApplyMatrixSV(&D_801ECA54->Composed, &D_801ECA54->Rot, &D_801ECA54->Rot);
        model->Pos.vx = D_801ECA54->Rot.vx;
        model->Pos.vy = (u16)D_801ECA54->Rot.vy - 500;
        model->Pos.vz = (u16)D_801ECA54->Rot.vz + 15000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801B7C28(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECA58, &pos);
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B7C84(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 wave;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 0x54, (s32)&D_801ECA78);
    }
    switch (D_80062D98) {
    case 0:
        if (effect->AnimationFrame == 0x34) {
            func_801B62D4((u8*)model);
            MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B7C28);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 24) {
            if (frame == 0) {
                model->unkBA8 = 1;
                model->Rot.vx = 0;
                model->Rot.vy = -1000;
                model->Rot.vz = 10000;
            }
            wave = func_801B1E7C((frame << 12) / 24, -0x3D0);
            D_801ED1F4 = 3000;
            D_801ED1F8 = -(wave << 11) >> 12;
            model->Scale = wave;
            model->unkBAA = 0x1000 - wave;
        } else {
            frame -= 24;
            if (frame < 6) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                }
                D_801ED1F8 = -0x800;
                D_801ED1F4 = 3000;
            } else {
                frame -= 6;
                if (frame < 54) {
                    if (frame == 0) {
                        model->unkBA8 = 2;
                        model->Rot.vx = -(u16)model->Pos.vx;
                        model->Rot.vy = -1000 - model->Pos.vy;
                        model->Rot.vz = 10000 - (u16)model->Pos.vz;
                    }
                    wave = func_801B1E7C((frame << 12) / 54, -0x3D0);
                    D_801ED1F8 = -0x800;
                    D_801ED1F4 = (-(wave * 15000) >> 12) + 3000;
                    if (frame >= 25) {
                        func_801B1E7C(((frame - 24) << 12) / 30, -0x1FF);
                    }
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        D_801ECA8C->Rot.vx = 0;
        D_801ECA8C->Rot.vy = -0x480;
        D_801ECA8C->Rot.vz = 0;
        RotMatrixYXZ(&D_801ECA8C->Rot, &D_801ECA8C->Matrix);
        D_801ECA8C->Rot.vx = (rcos(D_801ED1F8) * D_801ED1F4) >> 12;
        D_801ECA8C->Rot.vy = (rsin(D_801ED1F8) * D_801ED1F4) >> 12;
        D_801ECA8C->Rot.vz = 0;
        ApplyMatrixSV(&D_801ECA8C->Matrix, &D_801ECA8C->Rot, &D_801ECA8C->Rot);
        model->Pos.vx = D_801ECA8C->Rot.vx;
        model->Pos.vy = (u16)D_801ECA8C->Rot.vy - 1000;
        model->Pos.vz = (u16)D_801ECA8C->Rot.vz + 10000;
        func_801B5B24(model);
        effect->AnimationFrame++;
        break;
    }
}

static void func_801B8014(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECA90, &pos);
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B8070(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 step;
    s32 eased;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 0x38, (s32)&D_801ECAB0);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 35) {
            func_801B62D4((u8*)model);
            MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B8014);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        step = effect->AnimationFrame;
        if (step < 15) {
            if (step == 0) {
                model->Rot.vy = 0x800;
            }
            step = (step << 12) / 15;
            model->Scale = func_801B1E7C(step, -0x1FF);
            model->unkBAA = 0x1000 - step;
            eased = func_801B1E7C(step, 0x1FF);
            model->Pos.vx = 2000;
            model->Pos.vy = (-(eased * 5000) >> 12) + 5000;
            model->Pos.vz = 8000;
        } else {
            step -= 15;
            if (step < 41) {
                eased = func_801B1E7C((step << 12) / 41, -0x1FF);
                model->Pos.vx = (-(eased * 3000) >> 12) + 2000;
                model->Pos.vy = -(eased * 2000) >> 12;
                model->Pos.vz = ((eased * 12000) >> 12) + 8000;
                if (step < 26) {
                    if (step == 0) {
                        model->Scale = 0x1000;
                        model->unkBAA = 0;
                    }
                } else {
                    step -= 26;
                    eased = func_801B1E7C((step << 12) / 15, -0x1FF);
                    model->Scale = (-(eased << 12) >> 12) + 0x1000;
                    model->unkBAA = eased;
                }
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801B831C(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECAC8, &pos);
    func_801B6624(&D_801ECAE8, &pos);
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B8388(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 ease;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 48, (s32)&D_801ECB08);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 14) {
            func_801B62D4((u8*)model);
            MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B831C);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 7) {
            if (frame == 0) {
                model->Rot.vy = 0x900;
            }
        } else {
            frame -= 7;
            if (frame < 27) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                }
            } else {
                frame -= 27;
                if (frame < 14) {
                    ease = func_801B1E7C((frame << 12) / 14, -0x1FF);
                    model->Scale = (-(ease * 0xFF0) >> 12) + 0x1000;
                    model->unkBAA = ease;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        ease = func_801B1E7C((effect->AnimationFrame << 12) / 48, 0x1C0);
        D_801ECB1C->Rot.vx = 0x100;
        D_801ECB1C->Rot.vy = 0x100;
        D_801ECB1C->Rot.vz = 0;
        RotMatrixYXZ(&D_801ECB1C->Rot, &D_801ECB1C->Matrix);
        D_801ECB1C->Rot.vy = 0;
        D_801ECB1C->Rot.vx = 0;
        D_801ECB1C->Rot.vz = ((ease * 14000) >> 12) - 2000;
        ApplyMatrixSV(&D_801ECB1C->Matrix, &D_801ECB1C->Rot, &D_801ECB1C->Rot);
        model->Pos.vx = (u16)D_801ECB1C->Rot.vx - 1500;
        model->Pos.vy = D_801ECB1C->Rot.vy;
        model->Pos.vz = (u16)D_801ECB1C->Rot.vz + 10000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

void func_801B85F8(void) {
    KnightsData* effect;
    s16 frame;
    s32 scale;
    s32 lateFrame;
    s32 curve;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        curve = func_801B1E7C((frame << 12) / 10, 0x1FF);
        scale = (-(curve * 0x2F00) >> 12) + 0x3000;
    } else {
        lateFrame = frame - 0xA;
        if (lateFrame < 0xA) {
            curve = func_801B1E7C((lateFrame << 0xC) / 10, 0);
            scale = (-(curve << 8) >> 12) + 0x100;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    func_801B0070(&D_801ECB30, (s16)scale, -0x3E8);
    D_80163C74 = func_800D29D4(&D_801ECB20, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern ModelRenderDesc D_801ECB38;
extern VECTOR* D_801ECB48;

void func_801B8744(void) {
    KnightsData* effect;
    s32 step;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    step = effect->AnimationFrame;
    if (step >= 0xA) {
        step -= 0xA;
        if (step < 0xA) {
            if (step == 0) {
                D_801ECB38.flags |= 8;
            }
            D_801ECB38.color = (step << 0xC) / 10;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    scale = (s32)(func_801B1E7C((effect->AnimationFrame << 0xC) / 20, 0x2F0) * 0x1400) >> 0xC;
    D_801ECB48->vz = scale;
    D_801ECB48->vy = scale;
    D_801ECB48->vx = scale;
    RotMatrixYXZ((SVECTOR*)&effect->unk0C, (MATRIX*)((u8*)D_801ECB48 + 0x10));
    ((MATRIX*)((u8*)D_801ECB48 + 0x10))->t[2] = 0;
    ((MATRIX*)((u8*)D_801ECB48 + 0x10))->t[1] = 0;
    ((MATRIX*)((u8*)D_801ECB48 + 0x10))->t[0] = 0;
    ScaleMatrix((MATRIX*)((u8*)D_801ECB48 + 0x10), D_801ECB48);
    CompMatrix(&D_801EE9AC, (MATRIX*)((u8*)D_801ECB48 + 0x10), (MATRIX*)((u8*)D_801ECB48 + 0x10));
    SetRotMatrix((MATRIX*)((u8*)D_801ECB48 + 0x10));
    SetTransMatrix((MATRIX*)((u8*)D_801ECB48 + 0x10));
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801ECB38, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        u16 unk0C = effect->unk0C;
        u16 unk0E = effect->unk0E;
        u16 frame = effect->AnimationFrame;
        u16 unk10 = effect->unk10;
        effect->unk0C = unk0C;
        effect->unk0E = unk0E;
        effect->unk10 = unk10;
        effect->AnimationFrame = frame + 1;
    }
}

void func_801B5E4C(void);
void func_801B85F8(void);
void func_801B8744(void);

void func_801B8924(void) {
    KnightsData* effect;
    KnightsData* registered;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            BattleEffectRegister(func_801B85F8);
        }
        if (effect->AnimationFrame == 0xA) {
            registered = &g_BattleEffectSlots[BattleEffectRegister(func_801B8744)];
            registered->unk10 = 0;
            registered->unk0E = 0;
            registered->unk0C = 0;
        }
        frame = effect->AnimationFrame;
        if (frame == 0x14) {
            func_801B5E4C();
            if (effect->AnimationFrame == frame) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B8A00(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    u32 progress;
    s32 radius;
    s32 angle;
    s32 frame;
    s32 wave;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 0x47, (s32)&D_801ECB54);
        func_801B5670((s32)model, 0x47, (s32)&D_801ECB68);
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 30) {
            BattleEffectRegister(func_801B8924);
        }
        frame = effect->AnimationFrame;
        if (frame < 15) {
            if (frame == 0) {
                model->unkBA8 = 1;
                model->Rot.vx = 0;
                model->Rot.vy = 0;
                model->Rot.vz = 15000;
            }
            progress = (frame << 12) / 15;
            angle = (func_801B1E7C(progress, -0x1FF) * 0x600) >> 12;
            radius = 5000;
            model->RootRot.vz = ((s32)(progress * 0x400) >> 12) - 0x400;
            wave = func_801B1E7C(progress, -0x1FF);
            model->Scale = ((wave * 0xFF8) >> 12) + 8;
            model->unkBAA = 0x1000 - wave;
        } else if ((frame -= 15) < 31) {
            if (frame == 0) {
                model->Scale = 0x1000;
                model->unkBAA = 0;
                model->RootRot.vz = 0;
            }
            if (frame >= 16) {
                progress = ((frame - 15) << 12) / 16;
                model->RootRot.vy = progress >> 1;
                model->RootRot.vx = (progress * 3) >> 4;
            }
            angle = 0x600;
            radius = 5000;
        } else if ((frame -= 31) < 25) {
            progress = (frame << 12) / 25;
            wave = func_801B1E7C(progress, 0x2FF);
            radius = ((wave * 5000) >> 12) + 5000;
            angle = 0x600;
            wave = func_801B1E7C(progress, -0x1FF);
            model->Scale = ((wave * -0xFF8) >> 12) + 0x1000;
            model->unkBAA = wave;
        } else {
            effect->StartFrame = -1;
            return;
        }
        RotMatrixYXZ(&D_801ECB4C, &D_801ECB7C->Matrix);
        D_801ECB7C->Rot.vx = (rcos(angle) * radius) >> 12;
        D_801ECB7C->Rot.vy = (rsin(angle) * radius) >> 12;
        D_801ECB7C->Rot.vz = 0;
        D_801ECB7C->Scale.vx = D_801ECB7C->Scale.vz = 0x1000;
        D_801ECB7C->Scale.vy = 0x800;
        ScaleMatrix(&D_801ECB7C->Matrix, &D_801ECB7C->Scale);
        ApplyMatrixSV(&D_801ECB7C->Matrix, &D_801ECB7C->Rot, &D_801ECB7C->Rot);
        model->Pos.vx = D_801ECB7C->Rot.vx;
        model->Pos.vy = D_801ECB7C->Rot.vy;
        model->Pos.vz = D_801ECB7C->Rot.vz + 15000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801B8D7C(s32 actor, s32 callbackArg) { func_801B6624(&D_801ECB80, &D_801EE9D8[actor]); }

static void func_801B8DB0(void) {
    KnightsData* effect;
    s32 actor;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            for (actor = 0; actor < 10; actor++) {
                if ((D_801EE9CC >> actor) & 1) {
                    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &D_801EE9D8[actor]);
                }
            }
        }
        MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B8D7C);
        effect->AnimationFrame++;
        if (effect->AnimationFrame > 0) {
            effect->StartFrame = -1;
        }
    }
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B8EB0(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 wave;
    s32 distance;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        model->Active |= 1;
    }
    if (effect->AnimationFrame == 5) {
        func_801B5670((s32)model, 46, (s32)&D_801ECBA0);
        func_801B5670((s32)model, 46, (s32)&D_801ECBB4);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 26) {
            func_801B62D4((u8*)model);
            BattleEffectRegister(func_801B8DB0);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 37) {
            wave = func_801B1E7C((frame << 12) / 37, -0x3D0);
            distance = ((-15000 * wave) >> 12) + 10000;
            if (frame < 12) {
                if (frame == 0) {
                    model->Rot.vx = 0x200;
                }
                wave = func_801B1E7C((frame << 12) / 12, -0x1FF);
                model->Scale = wave;
                model->unkBAA = 0x1000 - wave;
            } else {
                frame -= 12;
                if (frame < 25) {
                    if (frame == 0) {
                        model->Scale = 0x1000;
                        model->unkBAA = 0;
                    }
                }
            }
        } else {
            frame -= 37;
            if (frame < 14) {
                frame = (frame << 12) / 14;
                wave = func_801B1E7C(frame, -0x1FF);
                model->Scale = (-(wave << 12) >> 12) + 0x1000;
                model->unkBAA = wave;
                wave = func_801B1E7C(frame, 0x3FF);
                distance = ((-10000 * wave) >> 12) - 5000;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
        RotMatrixYXZ(&D_801ECBC8, &D_801ECBD0->Matrix);
        D_801ECBD0->Rot.vx = 0;
        D_801ECBD0->Rot.vy = 0;
        D_801ECBD0->Rot.vz = distance;
        ApplyMatrixSV(&D_801ECBD0->Matrix, &D_801ECBD0->Rot, &D_801ECBD0->Rot);
        model->Pos.vx = D_801ECBD0->Rot.vx;
        model->Pos.vy = (u16)D_801ECBD0->Rot.vy - 500;
        model->Pos.vz = (u16)D_801ECBD0->Rot.vz + 10000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

extern ModelRenderDesc D_801ECBD4;
extern KnightsTransform* D_801ECBE4;

void func_801B91C8(void) {
    KnightsData* effect;
    u8* rot;
    s16 nextFrame;
    s32 angle;
    s32 wave;
    s32 uniformScale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = (effect->AnimationFrame << 0xC) / 30;
    wave = func_801B1E7C(angle, 0x1E0);
    rot = (u8*)&effect->unk14;
    D_801ECBE4->Rot.vx = rot[0] * 0x10;
    D_801ECBE4->Rot.vy = rot[1] * 0x10;
    D_801ECBE4->Rot.vz = rot[2] * 0x10;
    RotMatrixYXZ(&D_801ECBE4->Rot, &D_801ECBE4->Matrix);
    D_801ECBE4->Matrix.t[0] = (s32)(effect->Amplitude + ((s32)(effect->unk0C * wave) >> 0xC));
    D_801ECBE4->Matrix.t[1] = (s32)(effect->AttackFrames + ((s32)(effect->unk0E * wave) >> 0xC));
    D_801ECBE4->Matrix.t[2] = (s32)(effect->HoldFrames + ((s32)(effect->unk10 * wave) >> 0xC));
    uniformScale = (s32)(effect->unk1C * (((s32)-(func_801B1E7C(angle, -0x1E0) << 0xC) >> 0xC) + 0x1000)) >> 0xC;
    D_801ECBE4->Scale.vz = uniformScale;
    D_801ECBE4->Scale.vy = uniformScale;
    D_801ECBE4->Scale.vx = uniformScale;
    ScaleMatrix(&D_801ECBE4->Matrix, &D_801ECBE4->Scale);
    CompMatrix(&D_801EE9AC, &D_801ECBE4->Matrix, &D_801ECBE4->Matrix);
    SetRotMatrix(&D_801ECBE4->Matrix);
    SetTransMatrix(&D_801ECBE4->Matrix);
    D_80163C74 = func_800D29D4(&D_801ECBD4, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0x1E) {
            effect->StartFrame = -1;
            return;
        }
        rot[0] = (u8)(rot[0] + rot[4]);
        rot[1] = (u8)(rot[1] + rot[5]);
        rot[2] = (u8)(rot[2] + rot[6]);
    }
}

void func_801B9408(void) {
    KnightsData* effect;
    KnightsData* particle;
    s32 emission;
    s32 speed;
    s16 frame;
    u8* rotationStep;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        emission = 0x100;
        emission += (emission * effect->AnimationFrame) & 0xFF;
        if (emission >= 0x100) {
            do {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B91C8)];
                D_801ECBF8->vx = rand() % 8000 - 4000;
                D_801ECBF8->vy = 0;
                D_801ECBF8->vz = rand() % 8000 - 4000;
                particle->Amplitude = (u16)D_801ECBE8.vx + (u16)D_801ECBF8->vx;
                particle->AttackFrames = D_801ECBE8.vy;
                particle->HoldFrames = (u16)D_801ECBE8.vz + (u16)D_801ECBF8->vz;
                D_801ECBF8->vx = (u16)D_801ECBF0.vx - (u16)D_801ECBE8.vx;
                D_801ECBF8->vy = (u16)D_801ECBF0.vy - (u16)D_801ECBE8.vy;
                D_801ECBF8->vz = (u16)D_801ECBF0.vz - (u16)D_801ECBE8.vz;
                speed = rand() % 1024 + 0x1400;
                particle->unk0C = (D_801ECBF8->vx * speed) >> 12;
                particle->unk0E = (D_801ECBF8->vy * speed) >> 12;
                particle->unk10 = (D_801ECBF8->vz * speed) >> 12;
                particle->unk14 = rand() & 0xFFFFFF;
                rotationStep = (u8*)&particle->unk18;
                rotationStep[0] = rand() % 4 - 2;
                rotationStep[1] = rand() % 4 - 2;
                rotationStep[2] = rand() % 4 - 2;
                particle->unk1C = rand() % 4096 + 0x2000;
                emission -= 0x100;
            } while (emission >= 0x100);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B9700(void) {
    KnightsData* knight;
    s16 frame;
    s32 fallFrame;
    s32 scaled;

    knight = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = knight->AnimationFrame;
    if (frame < 5) {
        scaled = (knight->unk1C * func_801B1E7C((frame << 0xC) / 5, 0x1FF)) >> 0xC;
    } else {
        fallFrame = frame - 5;
        if (fallFrame < 5) {
            scaled = (knight->unk1C * (0x1000 - func_801B1E7C((fallFrame << 0xC) / 5, -0x1FF))) >> 0xC;
        } else {
            knight->StartFrame = -1;
            return;
        }
    }
    func_801B0070((SVECTOR*)&knight->Amplitude, (s16)scaled, -0x1F4);
    D_80163C74 = func_800D29D4(&D_801ECBFC, (u32**)g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        knight->AnimationFrame = (u16)knight->AnimationFrame + 1;
    }
}

void func_801B9834(void) {
    KnightsData* slot;
    KnightsData* effect;
    u16 frame;
    s32 angle;
    s32 count;
    s32 randAmp;
    s32 randHold;
    s32 phase;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (slot->AnimationFrame == 0) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B9408)];
            effect->Amplitude = slot->Amplitude * 2;
            effect->AttackFrames = slot->AttackFrames * 2;
            effect->HoldFrames = slot->HoldFrames * 2;
            effect->unk0C = -effect->Amplitude / 30;
            effect->unk0E = -effect->AttackFrames / 30;
            effect->unk10 = -effect->HoldFrames / 30;
        }
        frame = (u16)slot->AnimationFrame;
        if ((u32)(frame - 0x1E) < 0xAU) {
            angle = (((s32)(frame << 0x10) >> 9) - 0xF00) & 0xFF;
            count = angle + 0x80;
            if (count != 0x80) {
                do {
                    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B9700)];
                    randAmp = rand();
                    effect->AttackFrames = 0;
                    effect->Amplitude = (randAmp % 6000) - 0xBB8;
                    randHold = rand();
                    effect->HoldFrames = (randHold % 6000) - 0xBB8;
                    phase = rand();
                    effect->unk1C = phase % 2048 + 2048;
                    count -= 0x100;
                } while (count >= 0x100);
            }
        }
        if (slot->AnimationFrame == 0x1E) {
            func_801B5E4C();
        }
        if (slot->AnimationFrame == 0x23) {
            slot->StartFrame = -1;
        }
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

// The effect scheduler ignores the integer callback return value.
s32 func_801B9AA0(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 progress;
    s32 angle;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 0x5F, (s32)&D_801ECC14);
        func_801B5670((s32)model, 0x5F, (s32)&D_801ECC28);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 71) {
            func_801B0264(
                &model->animSub[30].m, (SVECTOR*)&g_BattleEffectSlots[BattleEffectRegister(func_801B9834)].Amplitude);
        }
        frame = effect->AnimationFrame;
        if (frame < 40) {
            if (frame == 0) {
                model->unkBA8 = 1;
                model->Rot.vx = 0;
                model->Rot.vy = 0;
                model->Rot.vz = 20000;
            }
            progress = (frame << 12) / 40;
            frame = func_801B1E7C(progress, -0x3D0);
            angle = ((frame * 896) >> 12) + 0x300;
            radius = ((frame * 7000) >> 12) + 5000;
            frame = func_801B1E7C(progress, -0x1FF);
            model->Scale = ((frame * 4088) >> 12) + 8;
            model->unkBAA = 0x1000 - frame;
        } else {
            frame -= 40;
            if (frame < 40) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                }
                angle = 0x680;
                radius = 12000;
            } else {
                frame -= 40;
                if (frame < 15) {
                    progress = (frame << 12) / 15;
                    frame = func_801B1E7C(progress, 0x2FF);
                    angle = 0x680;
                    radius = ((frame * 8000) >> 12) + 12000;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        RotMatrixYXZ(&D_801ECC0C, &D_801ECC3C->Matrix);
        D_801ECC3C->Rot.vx = (rcos(angle) * radius) >> 12;
        D_801ECC3C->Rot.vy = (rsin(angle) * radius) >> 12;
        D_801ECC3C->Rot.vz = 0;
        D_801ECC3C->Scale.vx = D_801ECC3C->Scale.vz = 0x1000;
        D_801ECC3C->Scale.vy = 0x800;
        ScaleMatrix(&D_801ECC3C->Matrix, &D_801ECC3C->Scale);
        ApplyMatrixSV(&D_801ECC3C->Matrix, &D_801ECC3C->Rot, &D_801ECC3C->Rot);
        model->Pos.vx = D_801ECC3C->Rot.vx;
        model->Pos.vy = D_801ECC3C->Rot.vy;
        model->Pos.vz = D_801ECC3C->Rot.vz + 20000;
        if (model->Pos.vz > 20000) {
            model->RootRot.vz = 0x800;
        } else {
            model->RootRot.vz = 0;
        }
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801B9DF0(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECC40, &pos);
}

s32 func_801B9E4C(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 progress;
    s32 wave;
    s32 angle;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 76, (s32)&D_801ECC68);
        func_801B5670((s32)model, 76, (s32)&D_801ECC7C);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 51) {
            func_801B62D4((u8*)model);
            MagicAnimationRegister(D_801EE9CC, 0, 0, func_801B9DF0);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 25) {
            progress = frame << 12;
            if (frame == 0) {
                model->Rot.vx = -0x400;
                model->Rot.vy = 0;
                model->Rot.vz = 0x800;
            }
            frame = progress / 25;
            wave = func_801B1E7C(frame, 0x2F0);
            angle = ((wave * 0x600) >> 12) + 0x200;
            radius = ((wave * -1000) >> 12) + 5000;
            wave = func_801B1E7C(frame, -0x1FF);
            model->Scale = ((wave * 4088) >> 12) + 8;
            model->unkBAA = 0x1000 - wave;
        } else {
            frame -= 25;
            if (frame < 10) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                }
                angle = 0x800;
                radius = 4000;
                wave = func_801B1E7C((frame << 12) / 10, 0x2FF);
                model->Rot.vx = ((wave * -0x400) >> 12) - 0x400;
            } else {
                frame -= 10;
                if (frame < 41) {
                    if (frame == 0) {
                        model->Rot.vx = -0x800;
                    }
                    wave = func_801B1E7C((frame << 12) / 41, -0x2F0);
                    angle = 0x800;
                    radius = ((wave * -14000) >> 12) + 4000;
                    if (frame >= 27) {
                        wave = func_801B1E7C(((frame - 26) << 12) / 15, -0x1FF);
                        model->Scale = ((wave * -4088) >> 12) + 0x1000;
                        model->unkBAA = wave;
                    }
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        RotMatrixYXZ(&D_801ECC60, &D_801ECC90->Matrix);
        D_801ECC90->Rot.vx = (rcos(angle) * radius) >> 12;
        D_801ECC90->Rot.vy = (rsin(angle) * radius) >> 12;
        D_801ECC90->Rot.vz = 0;
        D_801ECC90->Scale.vy = D_801ECC90->Scale.vx = D_801ECC90->Scale.vz = 0x1000;
        ScaleMatrix(&D_801ECC90->Matrix, &D_801ECC90->Scale);
        ApplyMatrixSV(&D_801ECC90->Matrix, &D_801ECC90->Rot, &D_801ECC90->Rot);
        model->Pos.vx = D_801ECC90->Rot.vx;
        model->Pos.vy = D_801ECC90->Rot.vy;
        model->Pos.vz = D_801ECC90->Rot.vz + 10000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801BA230(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECC94, &pos);
    func_801B6624(&D_801ECCB4, &pos);
}

void func_801BA29C(void) {
    func_801B6624(&D_801ECCD4, &D_801ECCF4);
    MagicAnimationRegister(D_801EE9CC, 0, 0, func_801BA230);
}

// The effect scheduler ignores the integer callback return value.
s32 func_801BA2E8(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 progress;
    s32 eased;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 72, (s32)&D_801ECCFC);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 56) {
            func_801B62D4((u8*)model);
            func_801BA29C();
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 18) {
            progress = (frame << 12) / 18;
            eased = func_801B1E7C(progress, 0x3D0);
            D_801ECD10->vx = 0;
            D_801ECD10->vy = (-(eased * 6000) >> 12) + 5000;
            D_801ECD10->vz = 3000;
            eased = func_801B1E7C(progress, 0x3D0);
            model->Scale = ((eased * 0xFF8) >> 12) + 8;
            model->unkBAA = 0x1000 - eased;
        } else {
            frame -= 18;
            if (frame < 38) {
                if (frame == 0) {
                    model->Scale = 0x1000;
                    model->unkBAA = 0;
                }
                D_801ECD10->vy = -1000;
                D_801ECD10->vx = 0;
                D_801ECD10->vz = 3000;
            } else {
                frame -= 38;
                if (frame < 16) {
                    progress = (frame << 12) / 16;
                    eased = func_801B1E7C(progress, -0x3D0);
                    D_801ECD10->vx = 0;
                    D_801ECD10->vy = (-(eased * 9000) >> 12) - 1000;
                    D_801ECD10->vz = 3000;
                    eased = func_801B1E7C(progress, -0x3D0);
                    model->Scale = (-(eased * 0xFF8) >> 12) + 0x1000;
                    model->unkBAA = eased;
                } else {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        model->Pos.vx = D_801ECD10->vx;
        model->Pos.vy = D_801ECD10->vy;
        model->Pos.vz = D_801ECD10->vz + 10000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

static void func_801BA598(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECD14, &pos);
    func_801B6624(&D_801ECD34, &pos);
}

// The effect scheduler ignores the integer callback return value.
s32 func_801BA604(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 progress;
    s32 radius;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670((s32)model, 0x47, (s32)&D_801ECD5C);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 56) {
            func_801B62D4((u8*)model);
            MagicAnimationRegister(D_801EE9CC, 0, 0, func_801BA598);
            BattleEffectRegister(func_801B6248);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 30) {
            if (frame == 0) {
                model->unkBA8 = 1;
                model->Rot.vx = 0;
                model->Rot.vy = 0;
                model->Rot.vz = 15000;
            }
            progress = (frame << 12) / 30;
            frame = func_801B1E7C(progress, -0x2F0);
            angle = (frame * 0x800) >> 12;
            radius = 5000;
            model->RootRot.vx = model->RootRot.vz = 0x400 + ((-(frame * 0x400)) >> 12);
            frame = func_801B1E7C(progress, -0x2F0);
            model->Scale = 8 + ((frame * 4088) >> 12);
            model->unkBAA = 0x1000 - frame;
        } else if ((frame -= 30) < 11) {
            if (frame == 0) {
                model->unkBA8 = 2;
                model->Scale = 0x1000;
                model->RootRot.vx = model->RootRot.vz = 0;
                model->unkBAA = 0;
                model->Rot.vx = -model->Pos.vx;
                model->Rot.vy = -model->Pos.vy;
                model->Rot.vz = 15000 - model->Pos.vz;
            }
            angle = 0x800;
            radius = 5000;
        } else if ((frame -= 11) < 30) {
            progress = (frame << 12) / 30;
            frame = func_801B1E7C(progress, -0x3F0);
            angle = 0x800;
            radius = 5000 + ((-(frame * 15000)) >> 12);
        } else {
            effect->StartFrame = -1;
            return;
        }
        RotMatrixYXZ(&D_801ECD54, &D_801ECD70->Matrix);
        D_801ECD70->Rot.vx = (rcos(angle) * radius) >> 12;
        D_801ECD70->Rot.vy = (rsin(angle) * radius) >> 12;
        D_801ECD70->Rot.vz = 0;
        D_801ECD70->Scale.vx = D_801ECD70->Scale.vz = 0x1000;
        D_801ECD70->Scale.vy = 0x800;
        ScaleMatrix(&D_801ECD70->Matrix, &D_801ECD70->Scale);
        ApplyMatrixSV(&D_801ECD70->Matrix, &D_801ECD70->Rot, &D_801ECD70->Rot);
        model->Pos.vx = D_801ECD70->Rot.vx;
        model->Pos.vy = D_801ECD70->Rot.vy;
        model->Pos.vz = D_801ECD70->Rot.vz + 15000;
        func_801B5B24(model);
        effect->AnimationFrame++;
    }
}

void func_801BA964(void) {
    KnightsData* effect;
    s32 frame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 4) {
        scale = ((frame << 12) / 4) >> 3;
        D_801ECD84.m[0][0] = D_801ECD84.m[1][1] = D_801ECD84.m[2][2] = scale;
    } else {
        frame -= 4;
        if (frame < 4) {
            D_801ECD84.m[0][0] = D_801ECD84.m[1][1] = D_801ECD84.m[2][2] = 0x200;
        } else {
            frame -= 4;
            if (frame < 15) {
                scale = func_801B1E7C((frame << 12) / 15, 0x3FF);
                D_801ECD84.m[0][0] = ((scale * 0x1600) >> 12) + 0x200;
                D_801ECD84.m[1][1] = D_801ECD84.m[2][2] = 0x200;
                if (frame == 11) {
                    func_800D5138(4);
                }
            } else {
                BattleFixedPointRampReconfigure(5);
                effect->StartFrame = -1;
                return;
            }
        }
    }
    SetRotMatrix(&D_801ECD84);
    SetTransMatrix(&D_801ECD84);
    D_80163C74 = func_800D29D4(&D_801ECD74, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801BAAFC(s32 actor) {
    SVECTOR pos;

    func_801B018C(actor, g_BattleModels[actor].boneIndices[0], &pos);
    func_801B6624(&D_801ECDA4, &pos);
}

void func_801BAB58(void) {
    KnightsData* effect;
    s32 frame;
    s32 progress;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        progress = (frame << 12) / 5;
        D_801ECDE4.m[0][0] = D_801ECDE4.m[1][1] = D_801ECDE4.m[2][2] = (u32)func_801B1E7C(progress, 0x1F0) >> 2;
    } else {
        frame -= 5;
        if (frame < 20) {
            progress = (frame << 12) / 20;
            D_801ECDE4.m[0][0] = ((func_801B1E7C(progress, -0x1F0) * 0x7C00) >> 12) + 0x400;
            D_801ECDE4.m[1][1] = (-(func_801B1E7C(progress, 0x4FF) << 10) >> 12) + 0x400;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    SetRotMatrix(&D_801EE9AC);
    SetTransMatrix(&D_801EE9AC);
    RotTrans(&D_801ECDD4, (VECTOR*)D_801ECE04->matrices[0].t, &D_801ECE04->flags);
    RotTrans(&D_801ECDDC, (VECTOR*)D_801ECE04->matrices[1].t, &D_801ECE04->flags);
    SetRotMatrix(&D_801ECDE4);
    SetTransMatrix(&D_801ECE04->matrices[0]);
    D_80163C74 = func_800D29D4(&D_801ECDC4, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    SetTransMatrix(&D_801ECE04->matrices[1]);
    D_80163C74 = func_800D29D4(&D_801ECDC4, (u32**)&g_cDb->unk4080[1], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

// The effect scheduler ignores the integer callback return value.
s32 func_801BAD78(void) {
    KnightsData* effect;
    KnightsAnimModel* model;
    s32 frame;
    s32 blend;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    model = (KnightsAnimModel*)effect->unk14;
    if (effect->AnimationFrame != 0) {
        func_801B56D4(model);
    } else {
        func_801B5670(effect->unk14, 120, (s32)&D_801ECE08);
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 110) {
            BattleEffectRegister(func_801BA964);
        }
        if (effect->AnimationFrame == 112) {
            MagicAnimationRegister(D_801EE9CC, 0, 0, func_801BAAFC);
            func_801B62D4((u8*)model);
            func_801B5E4C();
        }
        frame = effect->AnimationFrame;
        if (frame < 48) {
            if (frame == 0) {
                model->Pos.vz = -5000;
                model->Pos.vx = 0;
                model->Rot.vy = 0x800;
            }
            blend = func_801B1E7C((frame << 12) / 48, 0x180);
            model->Pos.vy = (-(blend * 12000) >> 12) + 10000;
            model->unkBAA = 0x1000 - blend;
            model->Scale = blend;
        } else {
            frame -= 48;
            if (frame < 18) {
                if (frame == 0) {
                    model->Pos.vy = -2000;
                    model->unkBAA = 0;
                    model->Scale = 0x1000;
                }
                if (frame == 5) {
                    BattleEffectRegister(func_801BAB58);
                }
            } else {
                frame -= 18;
                if (frame >= 54) {
                    effect->StartFrame = -1;
                    return;
                }
            }
        }
        if (effect->AnimationFrame < 48 || effect->AnimationFrame >= 66) {
            func_801B5B24(model);
        }
        effect->AnimationFrame++;
    }
}

void func_801BAF80(MATRIX* matrix, s32 distance, s32 offset, s32 count, s32 kind) {
    MATRIX composed;
    KnightsVertexModel* model;
    s32 depth;
    s32 screen;
    s32 position;
    s32 i;
    s32 j;

    switch (kind) {
    case 0:
        model = &D_801ECE3C;
        break;
    case 1:
        model = &D_801ECE50;
        break;
    default:
        model = &D_801ECE64;
        break;
    }
    position = distance % 4924;
    if (position < 2462) {
        model->Model.flags &= ~0x200;
        model->Model.uvOffset = (u8)model->Model.uvOffset;
    } else {
        position -= 2462;
        model->Model.flags |= 0x200;
        model->Model.uvOffset = (u8)model->Model.uvOffset | 0x200;
    }
    D_801ECE08.Matrix.t[0] = D_801ECE08.Matrix.t[1] = 0;
    D_801ECE08.Matrix.t[2] = position + offset;
    depth = 0;
    screen = ReadGeomScreen();
    SetGeomScreen(256);
    CompMatrix(matrix, &D_801ECE08.Matrix, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    for (i = 0; i < 288; i++) {
        D_801F9E30[i].vx = D_801F9E30[i].vy = D_801F9E30[i].vz = 0;
    }
    for (i = 0; i < count; i++) {
        if (kind < 2) {
            if (D_801F9E2C >= 2) {
                D_80163C74 = func_800D7D3C(model, &g_cDb->unk70[0xFFE], 0, D_80163C74);
            } else {
                D_801F9E28 = func_800D7D3C(model, &g_cDb->unk70[0xFFE], 0, D_801F9E28);
            }
        } else {
            if (D_801F9E2C >= 2) {
                D_80163C74 = func_801B15E8(model, &g_cDb->unk70[0xFFE], 0, D_80163C74);
            } else {
                D_801F9E28 = func_801B15E8(model, &g_cDb->unk70[0xFFE], 0, D_801F9E28);
            }
        }
        depth += 2462;
        model->Model.flags ^= 0x200;
        model->Model.uvOffset ^= 0x200;
        for (j = 287; j >= 0; j--) {
            D_801F9E30[j].vz = depth;
        }
        D_801F9E2C++;
    }
    SetGeomScreen(screen);
}

extern KnightsLightState* D_801ECE78;

void func_801BB270(void) {
    KnightsData* effect;
    KnightsLightConfig* config;
    s16 frame;
    s32 holdElapsed;
    s32 decayElapsed;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    config = *(KnightsLightConfig**)&effect->Amplitude;
    RotMatrixYXZ(&config->Rot, &D_801ECE78->matrix);
    ScaleMatrix(&D_801ECE78->matrix, &config->Scale);
    frame = effect->AnimationFrame;
    if (frame < config->AttackFrames) {
        fade = (s32)(frame << 0xC) / config->AttackFrames;
        SetFarColor(0, 0, 0);
        DpqColor(&config->Color, 0x1000 - fade, &D_801ECE78->color);
    } else {
        holdElapsed = frame - config->AttackFrames;
        if (holdElapsed < config->HoldFrames) {
            D_801ECE78->color = config->Color;
        } else {
            decayElapsed = holdElapsed - config->HoldFrames;
            if (decayElapsed < config->DecayFrames) {
                fade = (s32)(decayElapsed << 0xC) / config->DecayFrames;
                SetFarColor(0, 0, 0);
                DpqColor(&config->Color, fade, &D_801ECE78->color);
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    D_801ECE78->matrix.t[0] = 0;
    D_801ECE78->matrix.t[1] = 0;
    D_801ECE78->matrix.t[2] = 0x100;
    SetFarColor((s32)D_801ECE78->color.r, (s32)D_801ECE78->color.g, (s32)D_801ECE78->color.b);
    ReadGeomOffset(&D_801ECE78->geomOffsetX, &D_801ECE78->geomOffsetY);
    SetGeomOffset(0xA0, 0x53);
    func_801BAF80(&D_801ECE78->matrix, (effect->AnimationFrame * config->Depth) + config->unk32, config->unk2C,
                  config->unk2E, (s32)config->unk30);
    SetGeomOffset(D_801ECE78->geomOffsetX, D_801ECE78->geomOffsetY);
    if (D_80062D98 == 0) {
        config->Rot.vx = (u16)(config->Rot.vx + config->RotStep.vx);
        config->Rot.vy = (u16)(config->Rot.vy + config->RotStep.vy);
        config->Rot.vz = (u16)(config->Rot.vz + config->RotStep.vz);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801BB270(void);

void func_801BB500(KnightsLightConfig* config) {
    *(KnightsLightConfig**)&g_BattleEffectSlots[BattleEffectRegister(func_801BB270)].Amplitude = config;
}

extern ModelRenderDesc D_801ECE7C;
extern KnightsTransform* D_801ECE8C;

void func_801BB548(void) {
    KnightsData* effect;
    s16 frame;
    s32 height;
    s32 scale;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ECE8C->Rot.vx = 0;
    D_801ECE8C->Rot.vy = 0;
    D_801ECE8C->Rot.vz = (s16)(u16)effect->unk10;
    RotMatrixYXZ(&D_801ECE8C->Rot, &D_801ECE8C->Matrix);
    scale = 0x1000 - func_801B1E7C((effect->AnimationFrame << 0xC) / 10, 0x4E0);
    radius = (s32)(effect->unk0C * scale) >> 0xC;
    D_801ECE8C->Matrix.t[0] = (s32)-((s32)(radius * rsin((s32)effect->unk10)) >> 0xC);
    height = radius * rcos((s32)effect->unk10);
    D_801ECE8C->Matrix.t[2] = 0x200;
    D_801ECE8C->Scale.vx = 0x20;
    D_801ECE8C->Scale.vy = (s32)((s32)(scale << 8) >> 0xC);
    D_801ECE8C->Scale.vz = 0;
    D_801ECE8C->Matrix.t[1] = (s32)((height >> 0xC) - 0x25);
    ScaleMatrix(&D_801ECE8C->Matrix, &D_801ECE8C->Scale);
    SetRotMatrix(&D_801ECE8C->Matrix);
    SetTransMatrix(&D_801ECE8C->Matrix);
    D_80163C74 = func_800D29D4(&D_801ECE7C, (u32**)&g_cDb->unk70[0xFFD], 0, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0xA) {
            effect->StartFrame = -1;
        }
    }
}

extern s32 D_801ECE90;

void func_801BB6EC(void) {
    KnightsData* registered;
    KnightsData* effect;
    s16 speed;
    s32 frame;
    s32 random;
    s32 accum;
    s32 rest;
    s32 delta;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x1E) {
            delta = (s32)(((frame << 0xC) / 30) << 0xA) >> 0xC;
        } else {
            frame -= 0x1E;
            if (frame < 0x38) {
                delta = 0x400;
            } else {
                frame -= 0x38;
                if (frame >= 0x25) {
                    effect->StartFrame = -1;
                    return;
                }
                delta = ((s32)-(((frame << 0xC) / 37) << 0xA) >> 0xC) + 0x400;
            }
        }
        accum = delta + D_801ECE90;
        D_801ECE90 = accum;
        if (accum >= 0x100) {
            do {
                registered = &g_BattleEffectSlots[BattleEffectRegister(func_801BB548)];
                random = rand();
                speed = (random % 200) + 0x12C;
                registered->unk0C = speed;
                registered->unk0E = -speed / 10;
                registered->unk10 = rand() & 0xFFF;
                rest = D_801ECE90 - 0x100;
                D_801ECE90 = rest;
            } while (rest >= 0x100);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern ModelRenderDesc D_801ECE94;
extern KnightsTransform* D_801ECEA4;

// value holds the scale curve, then the radius: one variable for two values gives scale and
// radius their saved registers.
void func_801BB8C4(void) {
    KnightsData* effect;
    s16 frame;
    s32 height;
    s32 scale;
    s32 radius;
    s32 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801ECEA4->Rot.vx = 0;
    D_801ECEA4->Rot.vy = 0;
    D_801ECEA4->Rot.vz = effect->unk10;
    RotMatrixYXZ(&D_801ECEA4->Rot, &D_801ECEA4->Matrix);
    value = func_801B1E7C((effect->AnimationFrame << 12) / 10, -0x4E0);
    scale = value;
    radius = (effect->unk0C * scale) >> 12;
    value = radius;
    D_801ECEA4->Matrix.t[0] = -((value * rsin(effect->unk10)) >> 12);
    height = value * rcos(effect->unk10);
    D_801ECEA4->Matrix.t[2] = 0x200;
    D_801ECEA4->Scale.vx = 0x20;
    D_801ECEA4->Scale.vy = (scale << 8) >> 12;
    D_801ECEA4->Scale.vz = 0;
    D_801ECEA4->Matrix.t[1] = (height >> 12) - 0x25;
    ScaleMatrix(&D_801ECEA4->Matrix, &D_801ECEA4->Scale);
    SetRotMatrix(&D_801ECEA4->Matrix);
    SetTransMatrix(&D_801ECEA4->Matrix);
    D_80163C74 = func_800D29D4(&D_801ECE94, (u32**)&g_cDb->unk70[0xFFD], 0, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801BBA64(void) {
    KnightsData* effect;
    KnightsData* slot;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x39) {
            frame = (frame << 0xC) / 57;
            frame = (frame * 0x300) >> 0xC;
        } else {
            frame -= 0x39;
            if (frame < 0x84) {
                frame = 0x300;
            } else {
                frame -= 0x84;
                if (frame >= 0xF) {
                    effect->StartFrame = -1;
                    return;
                }
                frame = (frame << 0xC) / 15;
                frame = (-(frame * 0x300) >> 0xC) + 0x300;
            }
        }
        D_801ECEA8 += frame;
        if (D_801ECEA8 >= 0x100) {
            do {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801BB8C4)];
                slot->unk0C = (rand() % 200) + 0x12C;
                slot->unk10 = rand() & 0xFFF;
                D_801ECEA8 -= 0x100;
            } while (D_801ECEA8 >= 0x100);
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801BBA64(void);

static KnightsSpritePacket* func_801BBC20(KnightsSpriteConfig* config, u_long* ot, KnightsSpritePacket* packet) {
    DR_MODE* drawMode;

    packet->Sprite.tag = 0x04000000;
    PSYZ_TAG_WORD(&packet->Sprite, 0x04000000);
    *(s32*)&packet->Sprite.r0 = *(s32*)&config->Color;
    *(s32*)&packet->Sprite.x0 = *(s32*)&config->Pos;
    packet->Sprite.u0 = config->U;
    packet->Sprite.v0 = config->V;
    packet->Sprite.clut = config->Clut;
    *(s32*)&packet->Sprite.w = *(s32*)&config->Size;
    AddPrim(ot, &packet->Sprite);
    drawMode = &packet->DrawMode;
    SetDrawMode(drawMode, 0, 1, config->Tpage, NULL);
    AddPrim(ot, drawMode);
    return packet + 1;
}

void func_801BBCE0(void) {
    KnightsData* effect;
    s32 frame;
    u32 brightness;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < effect->Amplitude) {
        frame = (frame << 12) / effect->Amplitude;
        brightness = (u32)frame >> 5;
        D_801ECEAC.Color.r = D_801ECEAC.Color.g = D_801ECEAC.Color.b = brightness;
    } else {
        frame -= effect->Amplitude;
        if (frame < effect->AttackFrames) {
            brightness = 0x80;
            D_801ECEAC.Color.r = D_801ECEAC.Color.g = D_801ECEAC.Color.b = brightness;
        } else {
            frame -= effect->AttackFrames;
            if (frame < effect->HoldFrames) {
                frame = (frame << 12) / effect->HoldFrames;
                brightness = (-(frame << 7) >> 12) - 0x80;
                D_801ECEAC.Color.r = D_801ECEAC.Color.g = D_801ECEAC.Color.b = brightness;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    D_801ECEAC.Pos.vx = D_801ECEC0 - 0x100;
    D_80163C74 = func_801BBC20(&D_801ECEAC, &g_cDb->unk70[0xFFF], D_80163C74);
    D_801ECEAC.Pos.vx += 0x100;
    D_80163C74 = func_801BBC20(&D_801ECEAC, &g_cDb->unk70[0xFFF], D_80163C74);
    D_801ECEAC.Pos.vx += 0x100;
    D_80163C74 = func_801BBC20(&D_801ECEAC, &g_cDb->unk70[0xFFF], D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        D_801ECEC0 = (D_801ECEC0 + 4) & 0xFF;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801BBEC8(void) {
    KnightsData* effect;
    s32 frame;
    s16 amplitude;
    s16 attackFrames;
    s16 holdFrames;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    amplitude = effect->Amplitude;
    if (frame < amplitude) {
        frame = (frame << 12) / amplitude;
        D_801ECEC4.color = 0x1000 - frame;
    } else {
        frame -= amplitude;
        attackFrames = effect->AttackFrames;
        if (frame < attackFrames) {
            D_801ECEC4.color = 0;
        } else {
            frame -= attackFrames;
            holdFrames = effect->HoldFrames;
            if (frame < holdFrames) {
                frame = (frame << 12) / holdFrames;
                D_801ECEC4.color = frame;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    D_801ECED4->Matrix = D_801EE9AC;
    D_801ECED4->Scale.vz = 0x300;
    D_801ECED4->Scale.vy = 0x300;
    D_801ECED4->Scale.vx = 0x300;
    ScaleMatrix(&D_801ECED4->Matrix, &D_801ECED4->Scale);
    D_801ECED4->Matrix.t[1] = -0x25;
    D_801ECED4->Matrix.t[0] = 0;
    D_801ECED4->Matrix.t[2] = 0x200;
    SetRotMatrix(&D_801ECED4->Matrix);
    SetTransMatrix(&D_801ECED4->Matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801ECEC4, (u32**)&g_cDb->unk70[0xFFE], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801BC0E0(void) {
    KnightsData* effect;
    KnightsRotation* config;
    s32 frame;
    s32 fade;
    s32 duration;
    s32 holdFrames;
    s32 decayFrames;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    config = (KnightsRotation*)effect->unk14;
    if (config->Kind == 0) {
        D_801ED200 = &D_801ECED8;
    } else {
        D_801ED200 = &D_801ECEE8;
    }
    frame = effect->AnimationFrame;
    duration = config->AttackFrames;
    if (frame < duration) {
        fade = (frame << 12) / duration;
        D_801ED200->color = 0x1000 - fade;
    } else {
        frame -= duration;
        holdFrames = config->HoldFrames;
        if (frame < holdFrames) {
            D_801ED200->color = 0;
        } else {
            frame -= holdFrames;
            decayFrames = config->DecayFrames;
            if (frame < decayFrames) {
                fade = (frame << 12) / decayFrames;
                D_801ED200->color = fade;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    RotMatrixYXZ(&config->Rot, &D_801ECEF8->Matrix);
    D_801ECEF8->Scale.vz = 0x300;
    D_801ECEF8->Scale.vy = 0x300;
    D_801ECEF8->Scale.vx = 0x300;
    ScaleMatrix(&D_801ECEF8->Matrix, &D_801ECEF8->Scale);
    D_801ECEF8->Matrix.t[0] = effect->Amplitude;
    D_801ECEF8->Matrix.t[1] = effect->AttackFrames;
    D_801ECEF8->Matrix.t[2] = effect->HoldFrames;
    SetRotMatrix(&D_801ECEF8->Matrix);
    SetTransMatrix(&D_801ECEF8->Matrix);
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(D_801ED200, (u32**)&g_cDb->unk70[0xFFE], 0, D_80163C74);
    if (D_80062D98 == 0) {
        config->Rot.vx = (u16)(config->Rot.vx + config->RotStep.vx);
        config->Rot.vy = (u16)(config->Rot.vy + config->RotStep.vy);
        config->Rot.vz = (u16)(config->Rot.vz + config->RotStep.vz);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801BC334(void) {
    KnightsData* effect;
    s32 frame;
    s32 progress;
    s32 scale;
    s32 wave;
    s32 pulse;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 36) {
        progress = (frame << 12) / 36;
        D_801ECEFC.color = 0x1000 - progress;
        scale = 0x40;
    } else {
        frame -= 36;
        if (frame < 359) {
            progress = (frame << 12) / 359;
            scale = (progress >> 8) + 0x40;
            pulse = (rsin(((frame % 15) << 12) / 15) + 0x1000) / 2;
            wave = ((pulse * 0x1800) >> 12) - 0x800;
            scale = (scale * (((wave * progress) >> 12) + 0x1000)) >> 12;
            if (frame < 329) {
                D_801ECEFC.color = 0;
            } else {
                progress = ((frame - 329) << 12) / 30;
                D_801ECEFC.color = progress;
            }
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    D_801ECF0C->Rot.vx = effect->AnimationFrame * 128;
    D_801ECF0C->Rot.vy = effect->AnimationFrame * 64;
    D_801ECF0C->Rot.vz = effect->AnimationFrame * 32;
    RotMatrixYXZ(&D_801ECF0C->Rot, &D_801ECF0C->Matrix);
    D_801ECF0C->Matrix.t[1] = -0x25;
    D_801ECF0C->Matrix.t[0] = 0;
    D_801ECF0C->Matrix.t[2] = 0x200;
    D_801ECF0C->Scale.vx = D_801ECF0C->Scale.vy = D_801ECF0C->Scale.vz = scale;
    ScaleMatrix(&D_801ECF0C->Matrix, &D_801ECF0C->Scale);
    SetRotMatrix(&D_801ECF0C->Matrix);
    SetTransMatrix(&D_801ECF0C->Matrix);
    SetFarColor(0, 0, 0);
    desc = &D_801ECEFC;
    desc->model = &D_801C3CE8;
    D_80163C74 = func_800D29D4(desc, (u32**)&g_cDb->unk70[0xFFD], 0, D_80163C74);
    D_801ECF0C->Rot.vx = D_801ECF0C->Rot.vy = D_801ECF0C->Rot.vz = 0;
    RotMatrixYXZ(&D_801ECF0C->Rot, &D_801ECF0C->Matrix);
    ScaleMatrix(&D_801ECF0C->Matrix, &D_801ECF0C->Scale);
    SetRotMatrix(&D_801ECF0C->Matrix);
    desc->model = &D_801C52EC;
    D_80163C74 = func_800D29D4(desc, (u32**)&g_cDb->unk70[0xFFC], 0, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801BC65C(void) {
    KnightsData* effect;
    KnightsLightConfig* config;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    config = D_801ECF10;
    func_801BB500(config);
    func_801BB500(config + 1);
    effect->StartFrame = -1;
}

static void func_801BC6BC(void) {
    KnightsData* effect;
    KnightsLightConfig* config;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    config = D_801ECF78;
    func_801BB500(config);
    func_801BB500(config + 1);
    effect->StartFrame = -1;
}

void func_801BC71C(void) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801BB500(&D_801ECF78[2]);
    BattleEffectRegister(func_801BB6EC);
    effect->StartFrame = -1;
}

void func_801BBCE0(void);
extern KnightsLightConfig D_801ED014;

void func_801BC778(void) {
    KnightsData* effect;
    KnightsData* registered;
    s16 animationFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        animationFrame = effect->AnimationFrame;
        if (animationFrame == 0) {
            registered = &g_BattleEffectSlots[BattleEffectRegister(func_801BBCE0)];
            registered->Amplitude = 0x25;
            registered->AttackFrames = 0x73;
            registered->HoldFrames = 0x6C;
        } else if (animationFrame == 0x25) {
            func_801BB500(&D_801ED014);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801BC334(void);
void func_801BC0E0(void);
extern KnightsLightConfig D_801ED07C;
extern s32 D_801ED0B0;

void func_801BC838(void) {
    KnightsData* effect;
    KnightsData* registered;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleEffectRegister(func_801BC334);
    func_801BB500(&D_801ED07C);
    registered = &g_BattleEffectSlots[BattleEffectRegister(func_801BC0E0)];
    registered->unk14 = (s32)&D_801ED0B0;
    registered->AttackFrames = -0x25;
    registered->Amplitude = 0;
    registered->HoldFrames = 0x200;
    effect->StartFrame = -1;
}

extern s32 D_801ED0C8;

void func_801BC8D4(void) {
    KnightsData* effect;
    KnightsData* registered;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    registered = &g_BattleEffectSlots[BattleEffectRegister(func_801BC0E0)];
    registered->unk14 = (s32)&D_801ED0C8;
    registered->AttackFrames = -0x25;
    registered->Amplitude = 0;
    registered->HoldFrames = 0x200;
    effect->StartFrame = -1;
}

void func_801BC950(void) {
    KnightsData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleEffectRegister(func_801BBA64);
    effect->StartFrame = -1;
}

typedef struct {
    /* 0x00 */ u8 pad00[0x2E];
    /* 0x2E */ s16 uvOffset;
    /* 0x30 */ u8 pad30[0x44];
} KnightsActorRecord; // size:0x74

extern KnightsActorRecord D_80151200[NUM_BATTLE_ACTOR];

void* func_801BC99C(s32 arg0, u32** arg1, s32 arg2, void* arg3) {
    BattleModel* model;
    ModelRenderDesc desc;
    s32 i;
    void* buffer;

    model = &g_BattleModels[arg0];
    buffer = arg3;
    if (model->specialFlags & 0x80) {
        for (i = 0; i < model->numBones; i++) {
            if (model->boneModels[i] != NULL) {
                SetRotMatrix(&model->boneTransforms[i].m);
                SetTransMatrix(&model->boneTransforms[i].m);
                desc.model = model->boneModels[i];
                desc.flags = model->boneFlags[i] | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
                desc.uvOffset = D_80151200[arg0].uvOffset;
                desc.color = 0;
                desc.tpage = 0x20;
                desc.clut = model->clutOffset;
                buffer = func_800D29D4(&desc, arg1, arg2, buffer);
            }
        }
    }
    return buffer;
}

void func_801BCB04(void) {
    VECTOR firstEdge;
    VECTOR secondEdge;
    VECTOR normal;
    KnightsFragment* fragment;
    KnightsTriangle* triangle;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    u8* model;
    s32 count;
    s32 i;
    s32 speed;

    D_801FA784 = D_801DDB24.fragment;
    fragment = D_801FA784;
    D_801FA788 = D_801DDB24.matrix;
    D_801FA78C = D_801DDB24.color;
#ifdef PLATFORM_PSYZ
    D_801FA790 = (u32*)s_KnightsOt;
#else
    D_801FA790 = &D_801DDB24.color[273];
#endif
    model = D_801C76B4;
    triangle = (KnightsTriangle*)(D_801C76B0 + model);
    count = *(s16*)triangle;
    triangle = (KnightsTriangle*)((u8*)triangle + 4);
    for (i = 0; i < count; i++) {
        first = (SVECTOR*)(model + triangle->vertexOffset[0]);
        second = (SVECTOR*)(model + triangle->vertexOffset[1]);
        third = (SVECTOR*)(model + triangle->vertexOffset[2]);
        fragment->Pos.vx = (first->vx + second->vx + third->vx) / 3;
        fragment->Pos.vy = (first->vy + second->vy + third->vy) / 3;
        fragment->Pos.vz = (first->vz + second->vz + third->vz) / 3;
        firstEdge.vx = first->vx - second->vx;
        firstEdge.vy = first->vy - second->vy;
        firstEdge.vz = first->vz - second->vz;
        secondEdge.vx = second->vx - third->vx;
        secondEdge.vy = second->vy - third->vy;
        secondEdge.vz = second->vz - third->vz;
        OuterProduct0(&firstEdge, &secondEdge, &normal);
        while ((u32)(normal.vx + 0x4000) > 0x8000 || (u32)(normal.vy + 0x4000) > 0x8000 ||
               (u32)(normal.vz + 0x4000) > 0x8000) {
            normal.vx >>= 1;
            normal.vy >>= 1;
            normal.vz >>= 1;
        }
        VectorNormal(&normal, &normal);
        speed = rand() % 500 + 1000;
        fragment->Velocity.vx = (speed * normal.vx) >> 12;
        fragment->Velocity.vy = (speed * normal.vy) >> 12;
        fragment->Velocity.vz = (speed * normal.vz) >> 12;
        fragment->StartFrame = 25 - (fragment->Pos.vy + 12300) / 984;
        fragment->Rot.vx = 0;
        fragment->Rot.vy = 0;
        fragment->Rot.vz = 0;
        fragment->RotStep.vx = rand() % 16 - 8;
        fragment->RotStep.vy = rand() % 16 - 8;
        fragment->RotStep.vz = rand() % 16 - 8;
        fragment->Scale = 4096;
        fragment->ScaleStep = rand() % 20 + 4;
        fragment++;
        triangle++;
        D_801FA78C[i] = 0x22FFFFFF;
    }
}

void func_801BCF1C(MATRIX* parent, s32 startFrame) {
    KnightsFragment* fragment;
    MATRIX* matrix;
    s32 i;

    fragment = D_801FA784;
    matrix = D_801FA788;
    for (i = 0; i < 273; i++) {
        if (D_80062D98 == 0) {
            if (fragment->StartFrame >= startFrame && fragment->StartFrame < startFrame + 5) {
                fragment->Rot.vx += fragment->RotStep.vx;
                fragment->Rot.vy += fragment->RotStep.vy;
                fragment->Rot.vz += fragment->RotStep.vz;
                fragment->Scale -= fragment->ScaleStep;
            }
        }
        RotMatrix(&fragment->Rot, &D_801ED0E0->Matrix);
        D_801ED0E0->Matrix.t[0] = fragment->Pos.vx;
        D_801ED0E0->Matrix.t[1] = fragment->Pos.vy;
        D_801ED0E0->Matrix.t[2] = fragment->Pos.vz;
        D_801ED0E0->Scale.vy = 0x1000;
        D_801ED0E0->Scale.vx = 0x1000;
        D_801ED0E0->Scale.vz = fragment->Scale;
        ScaleMatrix(&D_801ED0E0->Matrix, &D_801ED0E0->Scale);
        CompMatrix(parent, &D_801ED0E0->Matrix, matrix);
        matrix++;
        fragment++;
    }
}

void func_801BD080(MATRIX* sceneMatrix, s32 frame, s32 scale) {
    MATRIX* matrices;
    KnightsShard* shard;
    KnightsFragment* fragment;
    s32 shade;
    s32 scaledX;
    s32 age;
    s32 color;
    s32 i;

    fragment = D_801FA784;
    matrices = D_801FA788;
    for (i = 0; i < 0x111; fragment++, matrices++, i++) {
        shard = (KnightsShard*)&fragment->Scale;
        if ((D_80062D98 == 0) && ((0x19 - fragment->StartFrame) < frame)) {
            shard->Pos.vx += shard->Velocity.vx;
            shard->Pos.vy += shard->Velocity.vy;
            shard->Pos.vz += shard->Velocity.vz;
            shard->Velocity.vx = (shard->Velocity.vx * 15) >> 4;
            shard->Velocity.vy = ((shard->Velocity.vy * 15) >> 4) - 10;
            shard->Velocity.vz = (shard->Velocity.vz * 15) >> 4;
            shard->Rot.vx += shard->RotStep.vx;
            shard->Rot.vy += shard->RotStep.vy;
            shard->Rot.vz += shard->RotStep.vz;
            age = frame - (0x19 - fragment->StartFrame);
            if (age < 0x1E) {
                shade = 0xFF - ((age << 8) / 30);
                color = (shade << 8) | 0x22000000;
                shade = (shade | color) | (shade << 16);
            } else {
                shade = 0x22000000;
            }
            D_801FA78C[i] = shade;
        }
        RotMatrix(&fragment->Rot, &D_801ED0E4->Matrix);
        D_801ED0E4->Matrix.t[0] = shard->Pos.vx;
        D_801ED0E4->Matrix.t[1] = shard->Pos.vy;
        D_801ED0E4->Matrix.t[2] = shard->Pos.vz;
        scaledX = shard->Scale * scale;
        D_801ED0E4->Scale.vy = scale;
        D_801ED0E4->Scale.vz = scale;
        D_801ED0E4->Scale.vx = scaledX >> 0xC;
        ScaleMatrix(&D_801ED0E4->Matrix, &D_801ED0E4->Scale);
        CompMatrix(sceneMatrix, &D_801ED0E4->Matrix, matrices);
    }
}

void func_801BD2D0(void) {
    KnightsData* effect;
    s32 actor;
    s32 bufferIndex;
    TILE* tile;
    u32* table;
    s32 frame;
    s32 fade;
    u32 color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        func_801BCB04();
    }
    ClearOTagR(OT_ENTRY(D_801FA790, D_801ED0F8 * 4096), 4096);
    for (actor = 0; actor < 10; actor++) {
        if (((D_801EE9D0 >> actor) & 1) && (g_BattleModels[actor].specialFlags & 0x80) && !(D_801FA730[actor] & 0x46)) {
            D_80163C74 = func_801BC99C(actor, (u32**)OT_ENTRY(D_801FA790, D_801ED0F8 * 4096), 12, D_80163C74);
        }
    }
    D_801ED11C->Rot.vx = 0;
    D_801ED11C->Rot.vy = 0x400;
    D_801ED11C->Rot.vz = 0;
    RotMatrixYXZ(&D_801ED11C->Rot, &D_801ED11C->Matrix);
    D_801ED11C->Matrix.t[2] = 0;
    D_801ED11C->Matrix.t[0] = 0;
    D_801ED11C->Matrix.t[1] = -2000;
    CompMatrix(&D_801EE9AC, &D_801ED11C->Matrix, &D_801ED11C->Matrix);
    frame = effect->AnimationFrame;
    if (frame < 30) {
        func_801BCF1C(&D_801ED11C->Matrix, frame);
        *(u32*)&D_801ED0FC[D_801ED0F8].r0 = 0x62808080;
    } else {
        frame -= 30;
        if (frame < 45) {
            if (frame == 0) {
                for (actor = 0; actor < 273; actor++) {
                    D_801FA784[actor].RotStep.vx = rand() % 512 - 256;
                    D_801FA784[actor].RotStep.vy = rand() % 512 - 256;
                    D_801FA784[actor].RotStep.vz = rand() % 512 - 256;
                }
            }
            fade = (frame << 12) / 45;
            func_801BD080(&D_801ED11C->Matrix, frame, 4096);
            color = (u32)(4096 - fade) >> 5;
            bufferIndex = D_801ED0F8;
            tile = &D_801ED0FC[bufferIndex];
            tile->b0 = color;
            tile->g0 = color;
            D_801ED0FC[bufferIndex].r0 = color;
            if (frame == 44) {
                effect->StartFrame = -1;
            }
        }
    }
    BattleAddDrawModePrim(KNIGHTS_OT_TOP, 0x20);
    D_80163C74 = func_801B1244(&D_801ED0E8, KNIGHTS_OT_TOP, 0, D_80163C74, D_801FA788, D_801FA78C);
    BattleAddDrawModePrim(KNIGHTS_OT_TOP, 0x40);
    AddPrim(KNIGHTS_OT_TOP, &D_801ED0FC[D_801ED0F8]);
    table = OT_ENTRY(D_801FA790, D_801ED0F8 * 4096);
#ifdef PLATFORM_PSYZ
    AddPrims(&g_cDb->unk70[1], OT_ENTRY(table, 4095), table);
#else
    AddPrims(&g_cDb->unk70[1], table + 4095, table);
#endif
    D_801ED0F8 ^= 1;
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801BD718(s32 arg0, s32 arg1) {
    KnightsQueueEvent* event;

    event = (KnightsQueueEvent*)BattleEventQueuePush(7);
    event->unk10 = arg0;
    event->unkC = arg1;
}

void func_801BD758(void) {
    KnightsData* effect;
    s16 holdFrames;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == effect->StartFrame) {
            BattleAkaoCommand(0x28, 0x40, effect->Amplitude);
            BattleAkaoCommand(0x29, 0x40, effect->AttackFrames);
            holdFrames = effect->HoldFrames;
            if (holdFrames != 0) {
                BattleAkaoCommand(0x2A, 0x40, holdFrames);
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801BD7FC(s32 amplitude, s32 attackFrames, s32 holdFrames, s32 decayFrames) {
    KnightsShakeData* effect;

    effect = (KnightsShakeData*)&g_BattleEffectSlots[BattleEffectRegister(func_801BD758)];
    effect->Amplitude = amplitude;
    effect->AttackFrames = attackFrames;
    effect->HoldFrames = holdFrames;
    effect->DecayFrames = decayFrames;
}

void func_801BD870(void) {
    KnightsData* effect;
    s32 frame;
    s32 targets;
    s32 actor;
    u8* flags;
    u8* restoredFlags;

    D_801F9E2C = 0;
    D_801F9E28 = D_801EEA28[D_801ED124];
    D_801ED124 ^= 1;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &D_801EC334, &D_801EE9AC);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 5) {
        } else if ((frame -= 5) < 20) {
            if (frame == 10) {
                BattleEffectRegister(func_801B3890);
                BattleEffectRegister(func_801B440C);
                MagicAnimationRegister(D_801EE9CC, 0, 0, (MagicEntry)func_801B4B04);
                targets = D_801EE9D0 & ~D_801EE9CC;
                if (targets != 0) {
                    MagicAnimationRegister(targets, 0, 0, (MagicEntry)func_801B4B04);
                }
                func_801B32DC(50, 0, 10, 30);
                BattleAkaoCommand(0x28, 0x40, 0x2B1);
                BattleAkaoCommand(0x29, 0x40, 0x2B2);
                BattleAkaoCommand(0x2A, 0x40, 0x2B3);
            }
        } else if ((frame -= 20) < 30) {
            if (frame == 0) {
                BattleEffectRegister(func_801B3DB0);
            }
        } else if ((frame -= 30) < 30) {
            if (frame == 0) {
                D_800F5B72 = 0;
                D_800F5B71 = 0;
                D_800F5B70 = 0;
                BattleFixedPointRampUpdateInit(0x1000, 30);
            }
            if (frame == 29) {
                D_800F8380 |= 7;
                for (actor = 4, flags = &g_BattleModels[4].specialFlags; actor < 10; actor++,
                    flags += sizeof(BattleModel)) {
                    if (!((D_801EE9D0 >> actor) & 1)) {
                        *flags |= 4;
                    }
                }
            }
            if (frame == 0) {
                func_801BD718(11, (s32)D_801CBB24);
            }
            if (frame == 28) {
                func_800C610C();
                BattleSetLoadTimToVram(D_801CBB24, 0, 0, 0);
            }
        } else if ((frame -= 30) < 25) {
            if (frame == 0) {
                BattleEffectRegister(func_801BC65C);
                func_801BD7FC(20, 0x2B4, 0x2B5, 0x2D2);
            }
            if (frame == 1) {
                func_801BD718(0xC, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 25) < 5) {
        } else if ((frame -= 5) < 5) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], func_801B67C4);
                D_801ED120 ^= 1;
            }
        } else if ((frame -= 5) < 49) {
            if (frame == 1) {
                func_801BD718(0xD, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 49) < 0) {
        } else if (frame < 32) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], func_801B6CAC);
                D_801ED120 ^= 1;
                func_801BD7FC(0x14, 0x2B6, 0x2B7, 0x0);
            }
        } else if ((frame -= 32) < 27) {
            if (frame == 0) {
                BattleEffectRegister(func_801BC6BC);
            }
            if (frame == 1) {
                func_801BD718(0xE, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 27) < 33) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B786C);
                D_801ED120 ^= 1;
                func_801BD7FC(0x5, 0x2B8, 0x2B9, 0x2D3);
            }
        } else if ((frame -= 33) < 11) {
            if (frame == 1) {
                func_801BD718(0xF, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 11) < 34) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B7C84);
                D_801ED120 ^= 1;
                func_801BD7FC(0x23, 0x2BA, 0x2BB, 0x0);
            }
        } else if ((frame -= 34) < 30) {
            if (frame == 0) {
                BattleEffectRegister(func_801BC71C);
            }
            if (frame == 1) {
                func_801BD718(0x10, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 30) < 0) {
        } else if (frame < 35) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B8070);
                D_801ED120 ^= 1;
                func_801BD7FC(0x0, 0x2BC, 0x2BD, 0x0);
            }
        } else if ((frame -= 35) < 16) {
            if (frame == 1) {
                func_801BD718(0x11, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 16) < 5) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B8388);
                D_801ED120 ^= 1;
                func_801BD7FC(0x0, 0x2BE, 0x2BF, 0x0);
            }
        } else if ((frame -= 5) < 37) {
            if (frame == 0) {
                BattleEffectRegister(func_801BC778);
            }
            if (frame == 1) {
                func_801BD718(0x12, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 37) < 6) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B8A00);
                D_801ED120 ^= 1;
                func_801BD7FC(0x0, 0x2C0, 0x2C1, 0x2D4);
            }
        } else if ((frame -= 6) < 58) {
            if (frame == 1) {
                func_801BD718(0x13, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 58) < 7) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B8EB0);
                D_801ED120 ^= 1;
                func_801BD7FC(0xA, 0x2C2, 0x2C3, 0x0);
            }
        } else if ((frame -= 7) < 36) {
            if (frame == 0) {
                BattleEffectRegister(func_801BC838);
            }
            if (frame == 1) {
                func_801BD718(0x14, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 36) < 8) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B9AA0);
                D_801ED120 ^= 1;
                func_801BD7FC(0x0, 0x2C4, 0x2C5, 0x0);
            }
        } else if ((frame -= 8) < 108) {
            if (frame == 1) {
                func_801BD718(0x15, (s32)D_801EC324[D_801ED120]);
            }
            if (frame == 0) {
                BattleEffectRegister(func_801BC8D4);
            }
        } else if ((frame -= 108) < 0) {
        } else if (frame < 9) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801B9E4C);
                D_801ED120 ^= 1;
                func_801BD7FC(0xF, 0x2C6, 0x2C7, 0x0);
            }
        } else if ((frame -= 9) < 57) {
            if (frame == 1) {
                func_801BD718(0x16, (s32)D_801EC324[D_801ED120]);
            }
            if (frame == 0) {
                BattleEffectRegister(func_801BC950);
            }
        } else if ((frame -= 57) < 0) {
        } else if (frame < 10) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801BA2E8);
                D_801ED120 ^= 1;
                func_801BD7FC(0x14, 0x2C8, 0x2C9, 0x0);
            }
        } else if ((frame -= 10) < 51) {
            if (frame == 1) {
                func_801BD718(0x17, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 51) < 0) {
        } else if (frame < 11) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801BA604);
                D_801ED120 ^= 1;
                func_801BD7FC(0x1E, 0x2CA, 0x2CB, 0x0);
            }
        } else if ((frame -= 11) < 60) {
        } else if ((frame -= 60) < 15) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x2CC);
                BattleAkaoCommand(0x29, 0x40, 0x2CD);
                BattleAkaoCommand(0x2A, 0x40, 0x2CE);
            }
        } else if ((frame -= 15) < 15) {
        } else if ((frame -= 15) < 15) {
            if (frame == 1) {
                func_801BD718(0x18, (s32)D_801EC324[D_801ED120]);
            }
        } else if ((frame -= 15) < 48) {
            if (frame == 0) {
                func_801B5C5C(D_801EC324[D_801ED120], &D_801ED204[D_801ED120], (void (*)(void))func_801BAD78);
                D_801ED120 ^= 1;
                func_801BD7FC(0x5, 0x2CF, 0x2D0, 0x2D1);
            }
        } else if ((frame -= 48) < 18) {
        } else if ((frame -= 18) < 54) {
        } else if ((frame -= 54) < 10) {
        } else if ((frame -= 10) < 5) {
        } else if ((frame -= 5) < 5) {
        } else if ((frame -= 5) < 5) {
        } else if ((frame -= 5) < 10) {
            if (frame == 0) {
                D_800F5B74 = 0;
                D_800F8380 &= 0xF8;
                for (actor = 4, restoredFlags = &g_BattleModels[4].specialFlags; actor < 10; actor++,
                    restoredFlags += sizeof(BattleModel)) {
                    if (!((D_801EE9D0 >> actor) & 1)) {
                        *restoredFlags = (*restoredFlags & 0xFB) | (D_801FA730[actor] & 4);
                    }
                }
                BattleEffectRegister(func_801BD2D0);
            }
        } else if ((frame -= 10) < 10) {
        } else if ((frame -= 10) < 10) {
        } else if ((frame -= 10) < 45) {
            if (frame == 10) {
                BattleAkaoCommand(0x28, 0x40, 0x2D8);
            }
        } else if ((frame -= 45) < 15) {
            if (frame == 1) {
                func_801BD718(25, (s32)D_801CBB24);
            }
            if (frame == 13) {
                func_800C610C();
                BattleSetLoadTimToVram(D_801CBB24, 0, 0, 0);
            }
        } else {
            BattleDetachedRegister(BattleFadeInAfterSummon);
            D_800F8380 = 0;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void BattleEnqueueLoadImage(RECT* rect, u_long* ptr);
extern s16 D_801EC4E8[];

void func_801BE87C(s32 targetMask, s32 callbackArg) {
    SVECTOR center;
    s32 actor;
    s32 other;
    s32 bit;

    BattleSetLoadTimToVram(&D_801CBB24[D_801CBB24[1]], 0, 0, 0);
    BattleEnqueueLoadImage((RECT*)&D_801CBB24[D_801CBB24[2]], &D_801CBB24[D_801CBB24[2] + 2]);
    BattleEnqueueLoadImage((RECT*)&D_801CBB24[D_801CBB24[3]], &D_801CBB24[D_801CBB24[3] + 2]);
    BattleEnqueueLoadImage((RECT*)&D_801CBB24[D_801CBB24[4]], &D_801CBB24[D_801CBB24[4] + 2]);
    D_801EE9CC = targetMask;
    BattleEntityGetCenter((s16)targetMask, &center);
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        D_801EC32C.vy = 0x800;
    }
    RotMatrixYXZ(&D_801EC32C, &D_801EC334);
    D_801EE9D4 = 0;
    D_801EC334.t[2] = center.vz;
    D_801EE9D0 = D_801EE9CC;
    for (actor = 4; actor < 10; actor++) {
        D_801FA730[actor] = g_BattleModels[actor].specialFlags;
        if (((D_801EE9CC >> actor) & 1) && !((D_801EE9D4 >> actor) & 1)) {
            for (other = 4; other < 10; other++) {
                if (actor != other && g_BattleModels[actor].rootTrans.vx == g_BattleModels[other].rootTrans.vx &&
                    g_BattleModels[actor].rootTrans.vz == g_BattleModels[other].rootTrans.vz) {
                    bit = 1 << other;
                    D_801FA73C[other] = actor;
                    D_801EE9D0 |= bit;
                    D_801EE9D4 |= bit;
                }
            }
        }
    }
    BattleEffectRegister(func_801BD870);
    func_801B3154((s32)D_801EC4E8, (s32)&D_801EC334, callbackArg);
    D_800F8380 |= 8;
    ((void (*)(SVECTOR*, SVECTOR*))func_8001C3C4)(&g_BattleModels[4].rootTrans, &g_BattleModels[5].rootTrans);
}
