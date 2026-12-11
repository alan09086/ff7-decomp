//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>

#include "../battle/battle.h"
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Lv5DeathData; // size:0x20

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    s16 Height;
    s16 Rotation;
    s16 RotationStep;
    s16 SegmentCount;
    s16 SegmentStep;
    s16 MaxSegments;
    s16 Twist;
    s16 Lifetime;
    s16 FadeStart;
    s16 FadeDuration;
    s16 Radius;
    s16 Width;
    s16 Inset;
    s16 ColorIndex;
} Brizag2RingData;

typedef struct {
    SVECTOR Rotation;
    SVECTOR Twist;
    MATRIX World;
    MATRIX Step;
    SVECTOR Vertices[6];
    CVECTOR Colors[4];
    CVECTOR Interpolated[2];
    s32 pad98[2];
    s32 Depth;
    s32 padA4;
    VECTOR Transformed;
} Brizag2RingScratch;

extern u32 D_801D8E30[];
extern Brizag2RingData D_801D8EB0[];
extern CVECTOR D_800F5B70;
extern u16 D_800D3544;
extern u16 D_800D3546;

typedef SVECTOR Brizag2Vertex;

typedef struct {
    u16 vertexOffset[4];
    u32 color[4];
} Brizag2Quad;

typedef struct {
    u16 vertexOffset[3];
    u16 pad6;
    u32 color[3];
} Brizag2GouraudTri;

typedef struct {
    PRIM_TAG(tag);
    u32 color0;
    u32 xy0;
    u32 color1;
    u32 xy1;
    u32 color2;
    u32 xy2;
} Brizag2GouraudPrim;

typedef struct {
    u16 vertexOffset[3];
    u8 brightness;
    u8 code;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
} Brizag2TexTri;

typedef struct {
    u16 vertexOffset[4];
    u32 uvClut;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u8 brightness;
    u8 code;
} Brizag2TexQuad;

typedef struct {
    s16 Disabled;
    u16 Spin[3];
    u16 pad8;
    s16 Offset[3];
    s16 pad10;
    u16 Velocity[3];
    u16 Acceleration;
} Brizag2DebrisState;

typedef struct {
    Brizag2Vertex Center;
    u16 Rotation[3];
    Brizag2DebrisState State;
} Brizag2Debris;

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u32 Flags;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 GteFlags;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16* Particles;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ MATRIX World;
    /* 0x54 */ MATRIX Transform;
    /* 0x74 */ char pad74[0x10];
    /* 0x84 */ VECTOR Dir;
    /* 0x94 */ char pad94[0x20];
    /* 0xB4 */ SVECTOR Origin;
    /* 0xBC */ Brizag2Vertex unkBC;
    /* 0xC4 */ Brizag2Vertex unkC4;
    /* 0xCC */ Brizag2Vertex unkCC;
    /* 0xD4 */ Brizag2Vertex unkD4;
    /* 0xDC */ SVECTOR Center;
} Brizag2RenderContext;
typedef struct {
    u16 Pos[3];
    u16 Scale;
    u16 Vel[3];
    u16 VerticalSpeed;
} Brizag2Particle;

extern Brizag2Particle D_801EE87C[];
extern SpriteRenderDesc D_801D91F8;
extern SpriteRenderDesc D_801D9210;

extern s32 D_801D9174[];
extern BattleSpriteDesc D_801D90F0[];

extern char D_801D9264[];
extern char D_801E1A64[];
extern void* D_801EA264;
extern Lv5DeathData* D_801EA268;
void func_801B58B4(s32 targetMask);
extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B5938[];
extern s32 D_801EA26C;
extern SVECTOR D_801EA270;
extern s32 D_801EA278;
extern s32 D_801D5E58;
extern char D_801D73C0[];
extern char D_801ECA7C[];
extern char D_801D5F9C[];
extern char D_801EA27C[];
extern char D_801D879C[];
extern s16 D_801D921C[6];
extern s16 D_801D9228[6];
extern s16 D_801D9234[6];
extern s16 D_801D9240[6];
extern s16 D_801D924C[6];
extern s16 D_801D9258[6];
s32 func_801B200C(Brizag2RenderContext* context, u8* model, s32 data, s32 arg3);
s32 func_801B29DC(Brizag2RenderContext* context, u8* model, s32 data, s32 arg3);
void func_801B57EC(void);
void func_801B5258(void);

#ifdef PLATFORM_PSYZ
// D_801D9264 and D_801E1A64 hold a frame's packets, 0x8800 bytes each, and the
// cursor D_801EA264 and the slot pointer D_801EA268 follow the second one.
// Native packets are larger (an 8-byte tag): a frame of the Ice Crystal item
// took 0x956C bytes and ran over both, and the next frame crashed. Native
// buffers get half as much room again.
static u8 s_Brizag2Packets[2][0x8800 * 3 / 2];
#endif

static void func_801B0000(void) {
#ifdef PLATFORM_PSYZ
    D_801EA264 = s_Brizag2Packets[g_dbIndex != 0];
#else
    D_801EA264 = g_dbIndex == 0 ? D_801D9264 : D_801E1A64;
#endif
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801EA268 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B58B4(targetMask); }

static s32 func_801B0074(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

static void func_801B0150(s32 angle, MATRIX* matrix, VECTOR* axis) {
    s32 sin;
    s32 cos;
    s32 x;
    s32 y;
    s32 z;
    s32 xx;
    s32 yy;
    s32 zz;
    s32 versine;

    sin = rsin(angle);
    cos = rcos(angle);
    versine = 0x1000 - cos;
    x = axis->vx;
    y = axis->vy;
    z = axis->vz;
    xx = (x * x) >> 12;
    yy = (y * y) >> 12;
    zz = (z * z) >> 12;
    matrix->m[0][0] = xx + (((0x1000 - xx) * cos) >> 12);
    matrix->m[0][1] = ((((x * y) >> 12) * versine) >> 12) - ((z * sin) >> 12);
    matrix->m[0][2] = ((((x * z) >> 12) * versine) >> 12) + ((y * sin) >> 12);
    matrix->m[1][0] = ((((x * y) >> 12) * versine) >> 12) + ((z * sin) >> 12);
    matrix->m[1][1] = yy + (((0x1000 - yy) * cos) >> 12);
    matrix->m[1][2] = ((((y * z) >> 12) * versine) >> 12) - ((x * sin) >> 12);
    matrix->m[2][0] = ((((x * z) >> 12) * versine) >> 12) - ((y * sin) >> 12);
    matrix->m[2][1] = ((((y * z) >> 12) * versine) >> 12) + ((x * sin) >> 12);
    matrix->m[2][2] = zz + (((0x1000 - zz) * cos) >> 12);
}

static void func_801B02CC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR delta;
    s32 projection;

    delta.vx = point->vx - origin->vx;
    delta.vy = point->vy - origin->vy;
    delta.vz = point->vz - origin->vz;
    projection = (normal->vx * delta.vx + normal->vy * delta.vy + normal->vz * delta.vz) >> 12;
    point->vx -= (projection * normal->vx) >> 12;
    point->vy -= (projection * normal->vy) >> 12;
    point->vz -= (projection * normal->vz) >> 12;
}

static s16 func_801B03A8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR down;
    s32 pointDot;
    s32 originDot;
    s32 downDot;

    down.vx = 0;
    down.vy = -0x1000;
    down.vz = 0;
    pointDot = point->vx * normal->vx + point->vy * normal->vy + point->vz * normal->vz;
    originDot = origin->vx * normal->vx + origin->vy * normal->vy + origin->vz * normal->vz;
    downDot = (normal->vx * down.vx + normal->vy * down.vy + normal->vz * down.vz) >> 12;
    return (originDot - pointDot) / downDot;
}

s32 func_801B048C(Brizag2RenderContext* context, u8* model, s32 arg2, s32 arg3) {
    Brizag2TexTri* face = (Brizag2TexTri*)(arg2 + 4);
    POLY_FT3* prim = (POLY_FT3*)context->Result;
    u16 faceCount = *(u16*)arg2;
    s32 i;
    s32 otShift = 0xE - context->unk08;

    for (i = 0; i < faceCount;) {
        context->unkBC = *(Brizag2Vertex*)(model + face->vertexOffset[0]);
        context->unkC4 = *(Brizag2Vertex*)(model + face->vertexOffset[1]);
        context->unkCC = *(Brizag2Vertex*)(model + face->vertexOffset[2]);
        gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
        gte_rtpt();
        setlen(prim, 7);
        *(u32*)&prim->u1 = face->uv1 | context->Flags;
        *(u32*)&prim->u0 = face->uv0Clut;
        gte_nclip();
        *(u16*)&prim->u2 = face->uv2;
        gte_stopz(&context->unk18);
        i++;
        if (context->unk18 > 0) {
            u8 brightness;
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&context->unk20);
            brightness = face->brightness;
            context->unk28 = (brightness << 16) | (brightness << 8) | brightness;
            gte_ldrgb(&context->unk28);
            gte_lddp(arg3);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, (*(u16*)&face->brightness >> 8) | 0x24);
            addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B06F8(Brizag2RenderContext* context, u8* model, s32 arg2, s32 arg3) {
    Brizag2TexQuad* face = (Brizag2TexQuad*)(arg2 + 4);
    POLY_FT4* prim = (POLY_FT4*)context->Result;
    u16 faceCount = *(u16*)arg2;
    s32 i;
    s32 otShift = 0xE - context->unk08;

    for (i = 0; i < faceCount;) {
        context->unkBC = *(Brizag2Vertex*)(model + face->vertexOffset[0]);
        context->unkC4 = *(Brizag2Vertex*)(model + face->vertexOffset[1]);
        context->unkCC = *(Brizag2Vertex*)(model + face->vertexOffset[2]);
        context->unkD4 = *(Brizag2Vertex*)(model + face->vertexOffset[3]);
        gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
        gte_rtpt();
        setlen(prim, 9);
        *(u32*)&prim->u1 = face->uv1 | context->Flags;
        *(u32*)&prim->u0 = face->uvClut;
        gte_nclip();
        *(u16*)&prim->u2 = face->uv2;
        *(u16*)&prim->u3 = face->uv3;
        gte_stopz(&context->unk18);
        i++;
        if (context->unk18 > 0) {
            u8 brightness;
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->unkD4);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->unk20);
            brightness = face->brightness;
            context->unk28 = (brightness << 16) | (brightness << 8) | brightness;
            gte_ldrgb(&context->unk28);
            gte_lddp(arg3);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, (*(u16*)&face->brightness >> 8) | 0x2C);
            addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B09C4(Brizag2RenderContext* context, u8* model, s32 arg2, s32 arg3) {
    Brizag2GouraudTri* face = (Brizag2GouraudTri*)(arg2 + 4);
    Brizag2GouraudPrim* prim = (Brizag2GouraudPrim*)context->Result;
    s32 faceCount = *(s32*)arg2;
    s32 i;
    s32 otShift = 0xE - context->unk08;
    u32* color0;
    u32* color1;
    u32* color2;

    for (i = 0; i < faceCount; i++) {
        context->unkBC = *(Brizag2Vertex*)(model + face->vertexOffset[0]);
        context->unkC4 = *(Brizag2Vertex*)(model + face->vertexOffset[1]);
        context->unkCC = *(Brizag2Vertex*)(model + face->vertexOffset[2]);
        gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&context->unk18);
        if (context->unk18 > 0) {
            gte_stsxy3(&prim->xy0, &prim->xy1, &prim->xy2);
            gte_avsz3();
            gte_stotz(&context->unk20);
            color0 = &face->color[0];
            color1 = &face->color[1];
            color2 = &face->color[2];
            gte_ldrgb3(color0, color1, color2);
            gte_ldrgb(color2);
            gte_lddp(arg3);
            gte_dpct();
            gte_strgb3(&prim->color0, &prim->color1, &prim->color2);
            ((u8*)&prim->tag)[3] = 6;
            PSYZ_TAG_LEN(prim, 6);
            ((u8*)&prim->color0)[3] = (face->color[0] >> 24) | 0x30;
            addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B0C04(Brizag2RenderContext* context, u8* model, s32 arg2, s32 arg3) {
    Brizag2Quad* face = (Brizag2Quad*)(arg2 + 4);
    POLY_G4* prim = (POLY_G4*)context->Result;
    u16 faceCount = *(u16*)arg2;
    s32 i;
    s32 otShift = 0xE - context->unk08;
    u32* color0;
    u32* color1;
    u32* color2;

    for (i = 0; i < faceCount;) {
        context->unkBC = *(Brizag2Vertex*)(model + face->vertexOffset[0]);
        context->unkC4 = *(Brizag2Vertex*)(model + face->vertexOffset[1]);
        context->unkCC = *(Brizag2Vertex*)(model + face->vertexOffset[2]);
        context->unkD4 = *(Brizag2Vertex*)(model + face->vertexOffset[3]);
        gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&context->unk18);
        i++;
        if (context->unk18 > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->unkD4);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->unk20);
            color0 = &face->color[0];
            color1 = &face->color[1];
            color2 = &face->color[2];
            gte_ldrgb3(color0, color1, color2);
            gte_ldrgb(color2);
            gte_lddp(arg3);
            gte_dpct();
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            gte_ldrgb(&face->color[3]);
            gte_lddp(arg3);
            gte_dpcs();
            gte_strgb(&prim->r3);
            setlen(prim, 8);
            setcode(prim, (face->color[0] >> 24) | 0x38);
            addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B0EB4(Brizag2RenderContext* context, s32 arg1) {
    u8* model;
    s32 offset;
    s32* data;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = (s32*)(model + offset);
    context->Flags = *data & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B0C04(context, model,
                  func_801B09C4(context, model,
                                func_801B06F8(context, model, func_801B048C(context, model, data, arg1), arg1), arg1),
                  arg1);
    ResetSpadStack();
    return context->Result;
}

u8* func_801B0F78(Brizag2RenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 len;
    s32 spread;
    s32 x;
    s32 y;
    s32 z;
    s32 r;
    SVECTOR* vertex;
    s16* particle;
    s16* out;
    s16* spinX;
    s16* spinZ;
    s32 i;
    u16* offsets;

    offsets = (u16*)data + 2;
    count = *(u16*)data;
    particle = context->Particles;
    for (i = 0; i < count;) {
        out = particle + 0x13;
        spinX = out - 11;
        spinZ = out - 9;
        vertex = (SVECTOR*)(model + offsets[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + offsets[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + offsets[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 3;
        particle[0] = x;
        out[-12] = 0;
        out[-13] = 0;
        out[-14] = 0;
        out[-15] = 0;
        y /= 3;
        out[-18] = y;
        z /= 3;
        out[-17] = z;
        r = rand();
        spinX[0] = (r & 7) << 4;
        spinZ[0] = (r << 1) & 0x70;
        if (r & 0x800) {
            s32 rotation = spinX[0];
            spinX[0] = -rotation;
        }
        if (r & 0x204080) {
            s32 rotation = spinZ[0];
            spinZ[0] = -rotation;
        }
        out[-5] = 0;
        out[-6] = 0;
        out[-7] = 0;
        context->Dir.vx = x - context->Origin.vx;
        context->Dir.vy = y - context->Origin.vy;
        context->Dir.vz = z - context->Origin.vz;
        spread = ((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&context->Dir, &context->Dir) >> 12;
        {
            s32 randomSpeed = rand();
            len = spread + 0x84;
            spread = len + randomSpeed % 160;
        }
        out[-3] = (spread * context->Dir.vx) >> 12;
        out[-2] = (spread * context->Dir.vy) >> 12;
        out[-1] = (spread * context->Dir.vz) >> 12;
        out[0] = (rand() % 100) + 0x48;
        i++;
        offsets += 8;
        particle += 0x14;
    }
    context->Particles = particle;
    return (u8*)offsets;
}

u8* func_801B123C(Brizag2RenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    s32 spread;
    s32 length;
    SVECTOR* vertex;
    s16* particle;
    s16* end;
    u16* offsets;

    count = *(u16*)data;
    particle = context->Particles;
    offsets = (u16*)data + 2;
    for (i = 0; i < count;) {
        end = particle + 19;
        vertex = (SVECTOR*)(model + offsets[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + offsets[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + offsets[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + offsets[3]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 4;
        y /= 4;
        z /= 4;
        particle[0] = x;
        particle[1] = y;
        particle[2] = z;
        end[-12] = 0;
        end[-13] = 0;
        end[-14] = 0;
        end[-15] = 0;
        random = rand();
        end[-11] = (random & 7) << 4;
        end[-9] = (random << 1) & 0x70;
        if (random & 0x800) {
            s32 rotation = end[-11];
            end[-11] = -rotation;
        }
        if (random & 0x204080) {
            s32 rotation = end[-9];
            end[-9] = -rotation;
        }
        end[-5] = 0;
        end[-6] = 0;
        end[-7] = 0;
        context->Dir.vx = x - context->Origin.vx;
        context->Dir.vy = y - context->Origin.vy;
        context->Dir.vz = z - context->Origin.vz;
        spread = ((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&context->Dir, &context->Dir) >> 12;
        {
            s32 randomSpeed = rand();
            length = spread + 0x84;
            spread = length + randomSpeed % 160;
        }
        end[-3] = (spread * context->Dir.vx) >> 12;
        end[-2] = (spread * context->Dir.vy) >> 12;
        end[-1] = (spread * context->Dir.vz) >> 12;
        end[0] = (rand() % 100) + 0x48;
        i++;
        offsets += 10;
        particle += 20;
    }
    context->Particles = particle;
    return (u8*)offsets;
}

u8* func_801B1524(Brizag2RenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 len;
    s32 spread;
    s32 x;
    s32 y;
    s32 z;
    s32 r;
    SVECTOR* vertex;
    s16* particle;
    s16* out;
    s16* spinX;
    s16* spinZ;
    s32 i;
    u16* offsets;

    offsets = (u16*)data + 2;
    count = *(u16*)data;
    particle = context->Particles;
    for (i = 0; i < count;) {
        out = particle + 0x13;
        spinX = out - 11;
        spinZ = out - 9;
        vertex = (SVECTOR*)(model + offsets[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + offsets[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + offsets[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 3;
        particle[0] = x;
        out[-12] = 0;
        out[-13] = 0;
        out[-14] = 0;
        out[-15] = 0;
        y /= 3;
        out[-18] = y;
        z /= 3;
        out[-17] = z;
        r = rand();
        spinX[0] = (r & 7) << 4;
        spinZ[0] = (r << 1) & 0x70;
        if (r & 0x800) {
            s32 rotation = spinX[0];
            spinX[0] = -rotation;
        }
        if (r & 0x204080) {
            s32 rotation = spinZ[0];
            spinZ[0] = -rotation;
        }
        out[-5] = 0;
        out[-6] = 0;
        out[-7] = 0;
        context->Dir.vx = x - context->Origin.vx;
        context->Dir.vy = y - context->Origin.vy;
        context->Dir.vz = z - context->Origin.vz;
        spread = ((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&context->Dir, &context->Dir) >> 12;
        {
            s32 randomSpeed = rand();
            len = spread + 0x84;
            spread = len + randomSpeed % 160;
        }
        out[-3] = (spread * context->Dir.vx) >> 12;
        out[-2] = (spread * context->Dir.vy) >> 12;
        out[-1] = (spread * context->Dir.vz) >> 12;
        out[0] = (rand() % 100) + 0x48;
        i++;
        offsets += 10;
        particle += 0x14;
    }
    context->Particles = particle;
    return (u8*)offsets;
}

u8* func_801B17E8(Brizag2RenderContext* context, u8* model, u8* data) {
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    s32 spread;
    s32 length;
    SVECTOR* vertex;
    s16* particle;
    s16* end;
    u16* offsets;

    count = *(u16*)data;
    particle = context->Particles;
    offsets = (u16*)data + 2;
    for (i = 0; i < count;) {
        end = particle + 19;
        vertex = (SVECTOR*)(model + offsets[0]);
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR*)(model + offsets[1]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + offsets[2]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR*)(model + offsets[3]);
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        x /= 4;
        y /= 4;
        z /= 4;
        particle[0] = x;
        particle[1] = y;
        particle[2] = z;
        end[-12] = 0;
        end[-13] = 0;
        end[-14] = 0;
        end[-15] = 0;
        random = rand();
        end[-11] = (random & 7) << 4;
        end[-9] = (random << 1) & 0x70;
        if (random & 0x800) {
            s32 rotation = end[-11];
            end[-11] = -rotation;
        }
        if (random & 0x204080) {
            s32 rotation = end[-9];
            end[-9] = -rotation;
        }
        end[-5] = 0;
        end[-6] = 0;
        end[-7] = 0;
        context->Dir.vx = x - context->Origin.vx;
        context->Dir.vy = y - context->Origin.vy;
        context->Dir.vz = z - context->Origin.vz;
        spread = ((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&context->Dir, &context->Dir) >> 12;
        {
            s32 randomSpeed = rand();
            length = spread + 0x84;
            spread = length + randomSpeed % 160;
        }
        end[-3] = (spread * context->Dir.vx) >> 12;
        end[-2] = (spread * context->Dir.vy) >> 12;
        end[-1] = (spread * context->Dir.vz) >> 12;
        end[0] = (rand() % 100) + 0x48;
        i++;
        offsets += 12;
        particle += 20;
    }
    context->Particles = particle;
    return (u8*)offsets;
}

void func_801B1AD0(Brizag2RenderContext* context) {
    u8* model;
    u8* data;
    s32 offset;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = model + offset;
    SetSpadStack(0x1F8003FC);
    data = func_801B0F78(context, model, data);
    data = func_801B123C(context, model, data);
    data = func_801B1524(context, model, data);
    func_801B17E8(context, model, data);
    ResetSpadStack();
}

s32 func_801B1B68(Brizag2RenderContext* context, u8* model, s32 data, s32 arg3) {
    Brizag2TexTri* face = (Brizag2TexTri*)(data + 4);
    s16* particle = context->Particles;
    POLY_FT3* prim = (POLY_FT3*)context->Result;
    s32 count = *(u16*)data;
    s32 i;
    s32 shift = 14 - context->unk08;

    for (i = 0; i < count; i++, face++, particle += 20) {
        if (particle[7] == 0) {
            context->Center = *(SVECTOR*)particle;
            context->unkBC = *(SVECTOR*)(model + face->vertexOffset[0]);
            context->unkBC.vx -= context->Center.vx;
            context->unkBC.vy -= context->Center.vy;
            context->unkBC.vz -= context->Center.vz;
            context->unkC4 = *(SVECTOR*)(model + face->vertexOffset[1]);
            context->unkC4.vx -= context->Center.vx;
            context->unkC4.vy -= context->Center.vy;
            context->unkC4.vz -= context->Center.vz;
            context->unkCC = *(SVECTOR*)(model + face->vertexOffset[2]);
            context->unkCC.vx -= context->Center.vx;
            context->unkCC.vy -= context->Center.vy;
            context->unkCC.vz -= context->Center.vz;
            context->Transform.t[0] = context->Center.vx + particle[12];
            context->Transform.t[1] = context->Center.vy + particle[13];
            context->Transform.t[2] = context->Center.vz + particle[14];
            if (D_80062D98 == 0) {
                particle[4] += particle[8];
                particle[6] += particle[10];
                particle[12] += particle[16];
                particle[13] += particle[17];
                particle[14] += particle[18];
                particle[17] += particle[19];
                particle[19] += particle[19] >> 4;
            }
            RotMatrix((SVECTOR*)(particle + 4), &context->Transform);
            CompMatrix(&context->World, &context->Transform, &context->Transform);
            gte_SetRotMatrix(&context->Transform);
            gte_SetTransMatrix(&context->Transform);
            gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
            gte_rtpt();
            setlen(prim, 7);
            *(u32*)&prim->r0 = 0x26686868;
            *(u32*)&prim->u1 = face->uv1 | context->Flags;
            *(u32*)&prim->u0 = face->uv0Clut;
            gte_stflg(&context->GteFlags);
            if (context->GteFlags & 0x60000) {
                particle[7] = 1;
            } else {
                gte_nclip();
                *(u16*)&prim->u2 = face->uv2;
                gte_stopz(&context->unk18);
                if (context->unk18 != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    gte_stotz(&context->unk20);
                    addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> shift), prim);
                    prim++;
                }
            }
        }
    }
    context->Particles = particle;
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B200C(Brizag2RenderContext* context, u8* model, s32 data, s32 arg3) {
    s32 count = *(s32*)data;
    s32 shift = 14 - context->unk08;
    Brizag2TexQuad* face = (Brizag2TexQuad*)(data + 4);
    s16* particle = context->Particles;
    POLY_FT4* prim = (POLY_FT4*)context->Result;
    s32 i;

    for (i = 0; i < count; i++, face++, particle += 20) {
        if (particle[7] == 0) {
            context->Center = *(SVECTOR*)particle;
            context->unkBC = *(SVECTOR*)(model + face->vertexOffset[0]);
            context->unkBC.vx -= context->Center.vx;
            context->unkBC.vy -= context->Center.vy;
            context->unkBC.vz -= context->Center.vz;
            context->unkC4 = *(SVECTOR*)(model + face->vertexOffset[1]);
            context->unkC4.vx -= context->Center.vx;
            context->unkC4.vy -= context->Center.vy;
            context->unkC4.vz -= context->Center.vz;
            context->unkCC = *(SVECTOR*)(model + face->vertexOffset[2]);
            context->unkCC.vx -= context->Center.vx;
            context->unkCC.vy -= context->Center.vy;
            context->unkCC.vz -= context->Center.vz;
            context->unkD4 = *(SVECTOR*)(model + face->vertexOffset[3]);
            context->unkD4.vx -= context->Center.vx;
            context->unkD4.vy -= context->Center.vy;
            context->unkD4.vz -= context->Center.vz;
            context->Transform.t[0] = context->Center.vx + particle[12];
            context->Transform.t[1] = context->Center.vy + particle[13];
            context->Transform.t[2] = context->Center.vz + particle[14];
            if (D_80062D98 == 0) {
                particle[4] += particle[8];
                particle[6] += particle[10];
                particle[12] += particle[16];
                particle[13] += particle[17];
                particle[14] += particle[18];
                particle[17] += particle[19];
                particle[19] += particle[19] >> 4;
            }
            RotMatrix((SVECTOR*)(particle + 4), &context->Transform);
            CompMatrix(&context->World, &context->Transform, &context->Transform);
            gte_SetRotMatrix(&context->Transform);
            gte_SetTransMatrix(&context->Transform);
            gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
            gte_rtpt();
            setlen(prim, 9);
            *(u32*)&prim->r0 = 0x2E686868;
            *(u32*)&prim->u1 = face->uv1 | context->Flags;
            *(u32*)&prim->u0 = face->uvClut;
            gte_stflg(&context->GteFlags);
            if (context->GteFlags & 0x60000) {
                particle[7] = 1;
            } else {
                gte_nclip();
                *(u16*)&prim->u2 = face->uv2;
                *(u16*)&prim->u3 = face->uv3;
                gte_stopz(&context->unk18);
                if (context->unk18 != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&context->unkD4);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    gte_stotz(&context->unk20);
                    addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> shift), prim);
                    prim++;
                }
            }
        }
    }
    context->Particles = particle;
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B2548(Brizag2RenderContext* context, u8* model, s32 data, s32 arg3) {
    Brizag2GouraudTri* face = (Brizag2GouraudTri*)(data + 4);
    POLY_G3* prim;
    Brizag2Debris* particle = (Brizag2Debris*)context->Particles;
    Brizag2DebrisState* state;
    s32 count;
    s32 otShift = 14 - context->unk08;
    s32 i;
    Brizag2Vertex* first;
    Brizag2Vertex* second;
    Brizag2Vertex* third;
    u32 lastColor;
    u32 addressMask;
    u32 nextPacket;

    prim = (POLY_G3*)context->Result;
    count = *(s32*)data;

    for (i = 0; i < count;) {
        first = &context->unkBC;
        second = &context->unkC4;
        third = &context->unkCC;
        addressMask = 0xFFFFFF;
        state = &particle->State;
        if (!state->Disabled) {
            context->Center = particle->Center;
            context->unkBC = *(Brizag2Vertex*)(model + face->vertexOffset[0]);
            context->unkBC.vx -= context->Center.vx;
            context->unkBC.vy -= context->Center.vy;
            context->unkBC.vz -= context->Center.vz;
            context->unkC4 = *(Brizag2Vertex*)(model + face->vertexOffset[1]);
            context->unkC4.vx -= context->Center.vx;
            context->unkC4.vy -= context->Center.vy;
            context->unkC4.vz -= context->Center.vz;
            context->unkCC = *(Brizag2Vertex*)(model + face->vertexOffset[2]);
            context->unkCC.vx -= context->Center.vx;
            context->unkCC.vy -= context->Center.vy;
            context->unkCC.vz -= context->Center.vz;
            context->Transform.t[0] = (s16)context->Center.vx + state->Offset[0];
            context->Transform.t[1] = (s16)context->Center.vy + state->Offset[1];
            context->Transform.t[2] = (s16)context->Center.vz + state->Offset[2];
            if (!D_80062D98) {
                particle->Rotation[0] += state->Spin[0];
                particle->Rotation[2] += state->Spin[2];
                state->Offset[0] += state->Velocity[0];
                state->Offset[1] += state->Velocity[1];
                state->Offset[2] += state->Velocity[2];
                state->Velocity[1] += state->Acceleration;
                state->Acceleration += (s16)state->Acceleration >> 4;
            }
            RotMatrix((SVECTOR*)particle->Rotation, &context->Transform);
            CompMatrix(&context->World, &context->Transform, &context->Transform);
            gte_SetRotMatrix(&context->Transform);
            gte_SetTransMatrix(&context->Transform);
            gte_ldv3(first, second, third);
            gte_rtpt();
            *(u32*)&prim->r0 = face->color[0];
            *(u32*)&prim->r1 = face->color[1];
            lastColor = face->color[2];
            setlen(prim, 6);
            setcode(prim, 0x32);
            *(u32*)&prim->r2 = lastColor;
            gte_stflg(&context->GteFlags);
            if (context->GteFlags & 0x60000) {
                state->Disabled = 1;
            } else {
                gte_nclip();
                gte_stopz(&context->unk18);
                if (context->unk18) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    gte_stotz(&context->unk20);
#ifdef PLATFORM_PSYZ
                    // the PS1 links 24-bit addresses by hand; a PSY-Z entry
                    // has 8 bytes and its tag is a pointer
                    addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> otShift), prim);
#else
                    nextPacket = ((u_long*)context->unk04)[context->unk20 >> otShift];
                    prim->tag = (prim->tag & 0xFF000000) | (nextPacket & addressMask);
                    ((u_long*)context->unk04)[context->unk20 >> otShift] =
                        (((u_long*)context->unk04)[context->unk20 >> otShift] & 0xFF000000) | ((u32)prim & addressMask);
#endif
                    prim++;
                }
            }
        }
        i++;
        face++;
        particle++;
    }
    context->Particles = (s16*)particle;
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B29DC(Brizag2RenderContext* context, u8* model, s32 data, s32 arg3) {
    s32 count = *(s32*)data;
    s32 shift = 14 - context->unk08;
    Brizag2Quad* face = (Brizag2Quad*)(data + 4);
    Brizag2Debris* particle = (Brizag2Debris*)context->Particles;
    POLY_G4* prim = (POLY_G4*)context->Result;
    s32 i;

    for (i = 0; i < count; i++, face++, particle++) {
        if (particle->State.Disabled == 0) {
            context->Center = particle->Center;
            context->unkBC = *(SVECTOR*)(model + face->vertexOffset[0]);
            context->unkBC.vx -= context->Center.vx;
            context->unkBC.vy -= context->Center.vy;
            context->unkBC.vz -= context->Center.vz;
            context->unkC4 = *(SVECTOR*)(model + face->vertexOffset[1]);
            context->unkC4.vx -= context->Center.vx;
            context->unkC4.vy -= context->Center.vy;
            context->unkC4.vz -= context->Center.vz;
            context->unkCC = *(SVECTOR*)(model + face->vertexOffset[2]);
            context->unkCC.vx -= context->Center.vx;
            context->unkCC.vy -= context->Center.vy;
            context->unkCC.vz -= context->Center.vz;
            context->unkD4 = *(SVECTOR*)(model + face->vertexOffset[3]);
            context->unkD4.vx -= context->Center.vx;
            context->unkD4.vy -= context->Center.vy;
            context->unkD4.vz -= context->Center.vz;
            context->Transform.t[0] = context->Center.vx + particle->State.Offset[0];
            context->Transform.t[1] = context->Center.vy + particle->State.Offset[1];
            context->Transform.t[2] = context->Center.vz + particle->State.Offset[2];
            if (D_80062D98 == 0) {
                particle->Rotation[0] += particle->State.Spin[0];
                particle->Rotation[2] += particle->State.Spin[2];
                particle->State.Offset[0] += particle->State.Velocity[0];
                particle->State.Offset[1] += particle->State.Velocity[1];
                particle->State.Offset[2] += particle->State.Velocity[2];
                particle->State.Velocity[1] += particle->State.Acceleration;
                particle->State.Acceleration += (s16)particle->State.Acceleration >> 4;
            }
            RotMatrix((SVECTOR*)particle->Rotation, &context->Transform);
            CompMatrix(&context->World, &context->Transform, &context->Transform);
            gte_SetRotMatrix(&context->Transform);
            gte_SetTransMatrix(&context->Transform);
            gte_ldv3(&context->unkBC, &context->unkC4, &context->unkCC);
            gte_rtpt();
            *(u32*)&prim->r0 = face->color[0];
            *(u32*)&prim->r1 = face->color[1];
            *(u32*)&prim->r2 = face->color[2];
            *(u32*)&prim->r3 = face->color[3];
            setlen(prim, 8);
            setcode(prim, 0x3A);
            gte_stflg(&context->GteFlags);
            if (context->GteFlags & 0x60000) {
                particle->State.Disabled = 1;
            } else {
                gte_nclip();
                gte_stopz(&context->unk18);
                if (context->unk18 != 0) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&context->unkD4);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    gte_stotz(&context->unk20);
                    addPrim(OT_ENTRY((u_long*)context->unk04, context->unk20 >> shift), prim);
                    prim++;
                }
            }
        }
    }
    context->Particles = (s16*)particle;
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B2F08(Brizag2RenderContext* context, s32 arg1) {
    u8* model;
    s32 offset;
    s32* data;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = (s32*)(model + offset);
    context->Flags = *data & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B29DC(context, model,
                  func_801B2548(context, model,
                                func_801B200C(context, model, func_801B1B68(context, model, data, arg1), arg1), arg1),
                  arg1);
    ResetSpadStack();
    return context->Result;
}

static void func_801B2FCC(SVECTOR* from, SVECTOR* to, s32 color) {
    long interp;
    long flag;
    s32 depth;
    LINE_G2* line;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = D_801EA264;
    depth = RotTransPers(from, (long*)&line->x0, &interp, &flag);
    RotTransPers(to, (long*)&line->x1, &interp, &flag);
    *(s32*)&line->r0 = color;
    *(s32*)&line->r1 = color;
    setlen(line, 4);
    setcode(line, 0x52);
    addPrim(&g_cDb->unk70[depth >> 2], line);
    line++;
    D_801EA264 = line;
}

void func_801B30D0(SVECTOR* from, SVECTOR* to, u8 color) {
    SVECTOR pos;
    VECTOR delta;
    s32* spriteIndices;
    s32* fractions;
    s32* widths;
    s32* tableBase;
    s32 length;
    s32 i;
    BattleSpriteDesc* sprites;
    delta.vx = to->vx - from->vx;
    delta.vy = to->vy - from->vy;
    delta.vz = to->vz - from->vz;
    length = ((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&delta, &delta);
    length = SquareRoot0(length);
    i = 0;
    tableBase = D_801D9174;
    spriteIndices = tableBase - 1;
    widths = tableBase + 1;
    fractions = tableBase;
    sprites = D_801D90F0;
    for (; i < 0x1E; fractions += 3, i += 3) {
        s32 scale;
        s32 x;
        s32 y;
        s32 z;
        s32 index;

        scale = (length * *fractions) >> 12;
        x = scale * delta.vx;
        y = scale * delta.vy;
        z = scale * delta.vz;

        pos.vx = (u16)from->vx + (x >> 12);
        pos.vy = (u16)from->vy + (y >> 12);
        pos.vz = (u16)from->vz + (z >> 12);
        index = *spriteIndices;

        sprites[index].b = color;
        sprites[index].g = color;
        D_801D90F0[index].r = color;
        scale = *widths;
        BattleSetBillboardMatrix(&pos, (s16)scale, -(scale >> 4));
        widths += 3;
        D_801EA264 = BattleEffectSpriteAdd(
            (BattleSpriteDesc*)(((*spriteIndices) * sizeof(BattleSpriteDesc)) + (s32)sprites), (u_long**)g_cDb->unk70,
            0xC, D_801EA264);
        spriteIndices += 3;
    }
}

extern SVECTOR g_BattleCameraPos;

void func_801B3294(void) {
    Lv5DeathData* effect;
    SVECTOR rot;
    SVECTOR pos;
    MATRIX matrix;
    VECTOR diff;
    s32 length;
    s32 scale;
    s32 angle;
    s32 offset;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    diff.vx = g_BattleCameraPos.vx - effect->Pos.vx;
    diff.vy = 0;
    diff.vz = g_BattleCameraPos.vz - effect->Pos.vz;
    length = ((s32 (*)(VECTOR*, VECTOR*))VectorNormal)(&diff, &diff);
    length = SquareRoot0(length);
    rot.vx = 0;
    rot.vy = -((u16)effect->AnimationFrame * 4) - 0x14;
    scale = (length / 3) * 2;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    ApplyMatrixLV(&matrix, &diff, &diff);

    pos.vx = (u16)effect->Pos.vx + ((scale * diff.vx) >> 12);
    offset = effect->AnimationFrame * 18 - 0xE0;
    pos.vy = (u16)effect->Pos.vy - offset;
    pos.vz = (u16)effect->Pos.vz + ((scale * diff.vz) >> 12);

    if (effect->AnimationFrame < 6) {
        angle = effect->AnimationFrame * 21;
    } else if (effect->AnimationFrame >= 10) {
        angle = -0x80 - (effect->AnimationFrame - 10) * 16;
    } else {
        angle = 0x80;
    }
    func_801B30D0(&effect->Pos, &pos, (u8)angle);

    if (effect->AnimationFrame >= 0x12) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B3474(void) {
    SVECTOR rotation;
    s32 unusedA[2]; // 8 bytes of frame that the function never uses
    SVECTOR offset;
    MATRIX matrix;
    s32 unusedB[8]; // 32 bytes of frame that the function never uses
    VECTOR scale;
    Lv5DeathData* effect;
    u16 targetIndex;
    s16 unk14Value;
    s16 newUnk14;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Scale;
    targetIndex = (u16)effect->u.TargetIndex;
    rotation.vz = 0;
    rotation.vy = targetIndex;
    RotMatrixYXZ(&rotation, &matrix);
    offset.vx = 0;
    unk14Value = effect->unk14;
    offset.vz = 0;
    offset.vy = -unk14Value;
    ApplyMatrix(&matrix, &offset, (VECTOR*)&matrix.t[0]);
    matrix.t[0] += effect->Pos.vx;
    matrix.t[1] += effect->Pos.vy;
    matrix.t[2] += effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    *(s32**)0x1F800000 = &D_801D5E58;
    *(s32*)0x1F800004 = 8;
    *(s16*)0x1F80000A = 0x80;
    *(s16*)0x1F800008 = 0;
    *(s16*)0x1F80000C = 0x20;
    *(s16*)0x1F80000E = 0;
    D_801EA264 = func_800D29D4((ModelRenderDesc*)0x1F800000, (u_long**)g_cDb->unk70, 0xC, D_801EA264);
    if (effect->AnimationFrame >= effect->unk18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        newUnk14 = effect->unk14 - effect->unk16;
        effect->unk14 = newUnk14;
        if (newUnk14 < 0) {
            effect->unk14 = 0;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3640(void) {
    SVECTOR rotation;
    s32 unused0[2]; // 8 bytes of frame that the function never uses
    SVECTOR offset;
    MATRIX matrix;
    s32 unused1[8]; // 32 bytes of frame that the function never uses
    VECTOR scale;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;
    s16 color;
    s16 newUnk14;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->Scale;
    rotation.vy = effect->u.TargetIndex;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = -effect->unk14;
    offset.vz = 0;
    ApplyMatrix(&matrix, (SVECTOR*)&offset, (VECTOR*)&matrix.t[0]);
    matrix.t[0] += effect->Pos.vx;
    matrix.t[1] += effect->Pos.vy;
    matrix.t[2] += effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D5E58;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    color = 0x80;
    desc->color = color;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= effect->unk18) {
        desc->color = color - ((effect->AnimationFrame - effect->unk18) * 0x15);
    }
    D_801EA264 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EA264);
    if (effect->AnimationFrame >= effect->unk18 + 6) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        newUnk14 = effect->unk14 - effect->unk16;
        effect->unk14 = newUnk14;
        if (newUnk14 < 0) {
            effect->unk14 = 0;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3844(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    s16 newUnk14;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    *(char**)0x1F800000 = D_801D73C0;
    *(s32*)0x1F800008 = 0xC;
    *(s32*)0x1F800010 = 0;
    *(void**)0x1F800004 = g_cDb->unk70;
    *(void**)0x1F80000C = D_801EA264;
    SetFarColor(0, 0, 0);
    if (effect->AnimationFrame < 0x24) {
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_801EA264 = (void*)func_801B0EB4((Brizag2RenderContext*)0x1F800000, 0);
    } else {
        CompMatrix(&g_BattleWorldView.m, &matrix, (MATRIX*)0x1F800034);
        *(char**)0x1F80002C = D_801ECA7C;
        D_801EA264 = (void*)func_801B2F08((Brizag2RenderContext*)0x1F800000, 0);
    }
    if (effect->AnimationFrame >= 0x32) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x12) {
            effect->unk10 = (u16)effect->unk10 + effect->unk12;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3A1C(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy + (s16)effect->unk14;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    *(char**)0x1F800000 = D_801D5F9C;
    *(s32*)0x1F800008 = 0xC;
    *(s32*)0x1F800010 = 0;
    *(void**)0x1F800004 = g_cDb->unk70;
    *(void**)0x1F80000C = D_801EA264;
    SetFarColor(0, 0, 0);
    if (effect->AnimationFrame < 2) {
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_801EA264 = (void*)func_801B0EB4((Brizag2RenderContext*)0x1F800000, 0);
    } else {
        CompMatrix(&g_BattleWorldView.m, &matrix, (MATRIX*)0x1F800034);
        *(char**)0x1F80002C = D_801EA27C;
        D_801EA264 = (void*)func_801B2F08((Brizag2RenderContext*)0x1F800000, 0);
    }
    if (effect->AnimationFrame >= 0x10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 2) {
            effect->unk14 = (u16)effect->unk14 + effect->unk16;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B3BFC(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = -0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = effect->unk10;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801D879C;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 4) {
        desc->color = (frame - 4) << 9;
    }
    SetFarColor(0, 0, 0);
    D_801EA264 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EA264);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk10 += effect->unk12;
        effect->AnimationFrame++;
    }
}

void func_801B3D94(void) {
    Lv5DeathData* effect;
    s32 particleIndex;
    s32 i;
    u32 scale;
    long value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D91F8.frameIndex = effect->AnimationFrame;
    particleIndex = effect->unk1A;
    for (i = 0; i < 8; i++) {
        scale = (u32)D_801EE87C[particleIndex].Scale << 16;
        BattleSetBillboardMatrix((SVECTOR*)&D_801EE87C[particleIndex], (s32)scale >> 16, -((s32)scale >> 19));
        value = (long)func_800D4D90(&D_801D91F8, (u_long**)g_cDb->unk70, 0xC, D_801EA264);
        D_801EA264 = (void*)value;
        if (D_80062D98 == 0) {
            value = (s16)D_801EE87C[particleIndex].VerticalSpeed;
            D_801EE87C[particleIndex].Pos[1] += value;
            D_801EE87C[particleIndex].VerticalSpeed = value - (value >> 4);
        }
        particleIndex++;
        if (particleIndex >= 222) {
            particleIndex = 0;
        }
    }
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern VECTOR D_801D91E8;
extern SpriteRenderDesc D_801D9204;

typedef struct {
    s32 word[4];
} Brizag2Words;

void func_801B3F24(void) {
    Lv5DeathData* effect;
    VECTOR* words;
    VECTOR* pos;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    *(Brizag2Words*)0x1F800084 = *(Brizag2Words*)&effect->Scale;
    words = (VECTOR*)0x1F800084;
    func_801B0150(func_801B0074(&D_801D91E8, words, (VECTOR*)0x1F800094), (MATRIX*)0x1F800054, (VECTOR*)0x1F800094);
    pos = (VECTOR*)0x1F800068;
    pos->vx = effect->Pos.vx;
    pos->vy = effect->Pos.vy;
    pos->vz = effect->Pos.vz;
    scale = effect->unk1C;
    *(s32*)0x1F80007C = scale;
    *(s32*)0x1F800078 = scale;
    *(s32*)0x1F800074 = scale;
    ScaleMatrix((MATRIX*)0x1F800054, (VECTOR*)0x1F800074);
    CompMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800054, (MATRIX*)0x1F800054);
    SetRotMatrix((MATRIX*)0x1F800054);
    SetTransMatrix((MATRIX*)0x1F800054);
    D_801D9204.frameIndex = effect->AnimationFrame;
    D_801EA264 = func_800D4D90(&D_801D9204, (u_long**)(g_cDb->unk70), 0xC, D_801EA264);
    if (effect->AnimationFrame >= 7) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        scale = effect->unk1E;
        effect->Pos.vx = (u16)effect->Pos.vx + ((scale * words->vx) >> 12);
        effect->Pos.vy = (u16)effect->Pos.vy + ((scale * words->vy) >> 12);
        effect->Pos.vz = (u16)effect->Pos.vz + ((scale * words->vz) >> 12);
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B4124(void) {
    Lv5DeathData* effect;
    s32 particleIndex;
    s32 i;
    u32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D9210.frameIndex = (s16)(u16)effect->AnimationFrame >> 1;
    particleIndex = effect->unk1A;
    for (i = 0; i < 20; i++) {
        scale = (u32)D_801EE87C[particleIndex].Scale << 16;
        BattleSetBillboardMatrix((SVECTOR*)&D_801EE87C[particleIndex], (s32)scale >> 16, -((s32)scale >> 20));
        D_801EA264 = func_800D4D90(&D_801D9210, (u_long**)g_cDb->unk70, 0xC, D_801EA264);
        if (D_80062D98 == 0) {
            D_801EE87C[particleIndex].Pos[0] += D_801EE87C[particleIndex].Vel[0];
            D_801EE87C[particleIndex].Pos[1] += D_801EE87C[particleIndex].Vel[1];
            D_801EE87C[particleIndex].Pos[2] += D_801EE87C[particleIndex].Vel[2];
            D_801EE87C[particleIndex].Vel[0] += (s16)D_801EE87C[particleIndex].Vel[0] >> 3;
            D_801EE87C[particleIndex].Vel[1] -= (s16)D_801EE87C[particleIndex].Vel[1] >> 4;
            D_801EE87C[particleIndex].Vel[2] += (s16)D_801EE87C[particleIndex].Vel[2] >> 3;
        }
        particleIndex++;
        if (particleIndex >= 222) {
            particleIndex = 0;
        }
    }
    if (effect->AnimationFrame >= 13) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B438C(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    s32 stage;
    s32 scale;
    s32 particleScale;
    s16 duration;
    s16 height;
    u16 randomHeight;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        stage = effect->unk1A;
        if (effect->AnimationFrame == D_801D9234[stage] && stage < 6) {
            scale = effect->unk10;
            if (scale > 1000) {
                scale = 1000;
            }
            particleScale = (scale << 12) / 1250;
            for (i = 0; i < 6; i++) {
                if (stage < 3) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3640)];
                    randomHeight = rand() % 2000 + 4000;
                    child->unk14 = randomHeight;
                    duration = (u16)D_801D9240[stage] + (randomHeight & 3);
                    child->unk18 = duration;
                    child->unk16 = (s16)child->unk14 / duration;
                } else {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3474)];
                    height = rand() % 2000 + 4000;
                    child->unk14 = height;
                    child->unk16 = height / (D_801D9240[stage] + (height & 3));
                    child->unk18 = 24 - (u16)D_801D9234[stage];
                }
                child->Pos = effect->Pos;
                child->Scale = (u16)D_801D921C[i] + (u16)D_801D924C[stage];
                child->u.TargetIndex = (u16)D_801D9228[i] + (u16)D_801D9258[stage];
                child->unk10 = particleScale;
            }
            effect->unk1A = ++stage;
        }
        if (effect->AnimationFrame == 24) {
            func_800D5138(1);
        } else if (effect->AnimationFrame == 26) {
            BattleFixedPointRampReconfigure(4);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B46E0(void) {
    Lv5DeathData* effect;
    Lv5DeathData* child;
    Brizag2Words dir;
    s32 half;
    s32 divisor;
    s32 scale;
    s32 i;
    s32 rate;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame - 1 < 9U) {
            half = effect->unk10 >> 1;
            divisor = half >> 1;
            // Set-once constant local: the original keeps 0x2BC0 in $s5 for the loop.
            rate = 0x2BC0;
            for (i = 0; i < 8; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3F24)];
                ((VECTOR*)dir.word)->vx = rand() % 4096 - 2048;
                ((VECTOR*)dir.word)->vy = -(rand() % 2048);
                ((VECTOR*)dir.word)->vz = rand() % 4096 - 2048;
                VectorNormal((VECTOR*)dir.word, (VECTOR*)dir.word);
                scale = half + rand() % divisor;
                child->Pos.vx = (u16)effect->Pos.vx + ((scale * ((VECTOR*)dir.word)->vx) >> 12);
                child->Pos.vy = (scale * ((VECTOR*)dir.word)->vy) >> 12;
                child->Pos.vz = (u16)effect->Pos.vz + ((scale * ((VECTOR*)dir.word)->vz) >> 12);
                *(Brizag2Words*)&child->Scale = dir;
                child->unk1C = (rate * (rand() % 4352 + 2560)) >> 12;
                child->unk1E = rand() % 210 + 130;
            }
        }
        if (effect->AnimationFrame >= 16) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B498C(void) {
    Brizag2RingScratch* scratch = (Brizag2RingScratch*)0x1F800000;
    Brizag2RingData* effect;
    POLY_G4* primitive;
    POLY_G4* next;
    s32 fade;
    s32 count;
    s32 half;
    s32 i;
    s16 segments;
    s16 maxSegments;

    primitive = D_801EA264;
    scratch->Rotation.vx = 0;
    effect = (Brizag2RingData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    scratch->Rotation.vy = effect->Rotation;
    scratch->Rotation.vz = 0;
    RotMatrix(&scratch->Rotation, &scratch->World);
    scratch->World.t[0] = D_801EA270.vx;
    scratch->World.t[1] = effect->Height;
    scratch->World.t[2] = D_801EA270.vz;
    CompMatrix(&g_BattleWorldView.m, &scratch->World, &scratch->World);
    scratch->Twist.vx = 0;
    scratch->Twist.vy = effect->Twist;
    scratch->Twist.vz = 0;
    RotMatrix(&scratch->Twist, &scratch->Step);
    scratch->Vertices[1].vx = effect->Radius;
    scratch->Vertices[1].vy = 0;
    scratch->Vertices[1].vz = 0;
    scratch->Vertices[3].vx = effect->Radius - effect->Inset - effect->Inset;
    scratch->Vertices[3].vy = -effect->Width;
    scratch->Vertices[3].vz = 0;
    scratch->Vertices[5].vx = effect->Radius - effect->Inset;
    scratch->Vertices[5].vy = effect->Width;
    scratch->Vertices[5].vz = 0;
    *(u32*)&scratch->Colors[0] = D_801D8E30[effect->ColorIndex];
    *(u32*)&scratch->Colors[1] = (D_801D8E30 + 1)[effect->ColorIndex];
    *(u32*)&scratch->Colors[2] = (D_801D8E30 + 2)[effect->ColorIndex];
    *(u32*)&scratch->Colors[3] = (D_801D8E30 + 3)[effect->ColorIndex];
    if (effect->AnimationFrame >= effect->FadeStart) {
        fade = (0x1000 / effect->FadeDuration) * (effect->AnimationFrame - effect->FadeStart);
        SetFarColor(0, 0, 0);
        DpqColor3(&scratch->Colors[0], &scratch->Colors[1], &scratch->Colors[2], fade, &scratch->Colors[0],
                  &scratch->Colors[1], &scratch->Colors[2]);
        DpqColor(&scratch->Colors[3], fade, &scratch->Colors[3]);
    } else if (effect->AnimationFrame < 6) {
        fade = 0x1000 - effect->AnimationFrame * 0x2AA;
        SetFarColor(0, 0, 0);
        DpqColor3(&scratch->Colors[0], &scratch->Colors[1], &scratch->Colors[2], fade, &scratch->Colors[0],
                  &scratch->Colors[1], &scratch->Colors[2]);
        DpqColor(&scratch->Colors[3], fade, &scratch->Colors[3]);
    }
    scratch->Interpolated[0] = scratch->Colors[0];
    scratch->Interpolated[1] = scratch->Colors[2];
    count = effect->SegmentCount;
    half = count / 2;
    gte_SetTransMatrix(&scratch->World);
    for (i = 0; i < count; i++) {
        next = primitive + 1;
        scratch->Vertices[0] = scratch->Vertices[1];
        gte_SetRotMatrix(&scratch->Step);
        gte_ldv0(&scratch->Vertices[0]);
        gte_rtv0();
        scratch->Vertices[2] = scratch->Vertices[3];
        gte_stlvnl(&scratch->Transformed);
        gte_ldv0(&scratch->Vertices[2]);
        gte_rtv0();
        scratch->Vertices[1].vx = scratch->Transformed.vx;
        scratch->Vertices[1].vy = scratch->Transformed.vy;
        scratch->Vertices[1].vz = scratch->Transformed.vz;
        scratch->Vertices[4] = scratch->Vertices[5];
        gte_stlvnl(&scratch->Transformed);
        gte_ldv0(&scratch->Vertices[4]);
        gte_rtv0();
        scratch->Vertices[3].vx = scratch->Transformed.vx;
        scratch->Vertices[3].vy = scratch->Transformed.vy;
        scratch->Vertices[3].vz = scratch->Transformed.vz;
        gte_stlvnl(&scratch->Transformed);
        scratch->Vertices[5].vx = scratch->Transformed.vx;
        scratch->Vertices[5].vy = scratch->Transformed.vy;
        scratch->Vertices[5].vz = scratch->Transformed.vz;
        gte_SetRotMatrix(&scratch->World);
        gte_ldv3(&scratch->Vertices[0], &scratch->Vertices[1], &scratch->Vertices[5]);
        gte_rtpt();
        if (i < half) {
            fade = ((i + 1) << 12) / half;
        } else {
            fade = ((count - i) << 12) / half;
        }
        gte_stsxy3(&next->x0, &next->x1, &next->x3);
        gte_ldv3(&scratch->Vertices[2], &scratch->Vertices[3], &scratch->Vertices[4]);
        gte_rtpt();
        *(s32*)&primitive->x2 = *(s32*)&next->x0;
        *(s32*)&primitive->x3 = *(s32*)&next->x1;
        setPolyG4(primitive);
        setPolyG4(next);
        gte_stsxy3(&primitive->x0, &primitive->x1, &next->x2);
        gte_avsz3();
        gte_stotz(&scratch->Depth);
        gte_SetFarColor(scratch->Colors[1].r, scratch->Colors[1].g, scratch->Colors[1].b);
        gte_ldrgb(&scratch->Colors[0]);
        gte_lddp(fade);
        gte_dpcs();
        *(u32*)&primitive->r0 = *(u32*)&scratch->Interpolated[0] | 0x3A000000;
        *(u32*)&primitive->r2 = *(u32*)&scratch->Interpolated[1];
        *(u32*)&next->r0 = *(u32*)&scratch->Interpolated[1] | 0x3A000000;
        *(u32*)&next->r2 = *(u32*)&scratch->Interpolated[0];
        gte_strgb(&scratch->Interpolated[0]);
        gte_SetFarColor(scratch->Colors[3].r, scratch->Colors[3].g, scratch->Colors[3].b);
        gte_ldrgb(&scratch->Colors[2]);
        gte_dpcs();
        *(u32*)&primitive->r1 = *(u32*)&scratch->Interpolated[0];
        *(u32*)&next->r3 = *(u32*)&scratch->Interpolated[0];
        gte_strgb(&scratch->Interpolated[1]);
        *(u32*)&primitive->r3 = *(u32*)&scratch->Interpolated[1];
        *(u32*)&next->r1 = *(u32*)&scratch->Interpolated[1];
        addPrim(&g_cDb->unk70[scratch->Depth >> 2], primitive);
        D_800D3544 += 2;
        D_800D3546 += 2;
        addPrim(&g_cDb->unk70[scratch->Depth >> 2], next);
        primitive += 2;
    }
    D_801EA264 = primitive;
    if (effect->AnimationFrame >= effect->Lifetime) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->SegmentCount >= effect->MaxSegments) {
            effect->Rotation += effect->RotationStep;
        }
        effect->SegmentCount += effect->SegmentStep;
        segments = effect->SegmentCount;
        // This clamp expression preserves the original register allocation.
        // NOLINTNEXTLINE(readability-avoid-nested-conditional-operator)
        segments = segments < 2 ? 2 : ((maxSegments = effect->MaxSegments) < segments ? maxSegments : segments);
        effect->SegmentCount = segments;
        effect->AnimationFrame++;
    }
}

void func_801B5258(void) {
    Lv5DeathData* effect;
    s16 flashValue;
    Lv5DeathData* child;
    Brizag2RenderContext* context;
    s32 ringIndex;
    s32 bitIndex;
    s16* framePointer;

    if (D_80062D98 != 0) {
        return;
    }
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 4) {
        for (ringIndex = 0; ringIndex < 18; ringIndex++) {
            if (effect->AnimationFrame == D_801D8EB0[ringIndex].StartFrame) {
                Brizag2RingData* ring;
                ring = (Brizag2RingData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B498C)];
                // Copy each pair of ring parameters as one word.
                *(s32*)&ring->Height = *(s32*)&D_801D8EB0[ringIndex].Height;
                *(s32*)&ring->RotationStep = *(s32*)&D_801D8EB0[ringIndex].RotationStep;
                *(s32*)&ring->SegmentStep = *(s32*)&D_801D8EB0[ringIndex].SegmentStep;
                *(s32*)&ring->Twist = *(s32*)&D_801D8EB0[ringIndex].Twist;
                *(s32*)&ring->FadeStart = *(s32*)&D_801D8EB0[ringIndex].FadeStart;
                *(s32*)&ring->Radius = *(s32*)&D_801D8EB0[ringIndex].Radius;
                *(s32*)&ring->Inset = *(s32*)&D_801D8EB0[ringIndex].Inset;
            }
        }
    }
    if (effect->AnimationFrame == 0x14) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B438C)];
        child->Pos = effect->Pos;
        child->unk10 = (u16)effect->unk10;
        child->unk1A = 0;
    }
    if (effect->AnimationFrame == 0x12) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3844)];
        child->Pos = effect->Pos;
        child->Pos.vy = 0;
        child->unk10 = 0;
        child->unk12 = (effect->unk10 << 12) / 9900;
        BattleAkaoCommand(0x28, BattleEntityGetStereoPan(D_801EA26C), 0x1DF);
    }
    if (effect->AnimationFrame == 0x1C) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3294)];
        child->Pos = effect->Pos;
        context = (Brizag2RenderContext*)0x1F800000;
        context->Model = (u8*)D_801D5F9C;
        context->Particles = (s16*)D_801EA27C;
        context->Origin.vx = 0;
        context->Origin.vy = 0x384;
        context->Origin.vz = 0;
        func_801B1AD0(context);
        context->Model = (u8*)D_801D73C0;
        context->Particles = (s16*)D_801ECA7C;
        context->Origin.vx = 0;
        context->Origin.vy = 0x12C;
        context->Origin.vz = 0;
        func_801B1AD0(context);
    }
    if (effect->AnimationFrame == 0x34) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3A1C)];
        child->Pos = effect->Pos;
        child->Pos.vy = (u16)child->Pos.vy - 0x15E;
        child->unk10 = (effect->unk10 << 12) / 1100;
        *(s16*)&child->unk14 = -0x1770;
        child->unk16 = 0xBB8;
    }
    if (effect->AnimationFrame == 0x36) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B3BFC)];
        child->Pos = effect->Pos;
        child->Pos.vy = 0;
        child->unk10 = 0;
        child->unk12 = (effect->unk10 << 12) / 3600;
    }
    if (effect->AnimationFrame == 0x35) {
        child = &g_BattleEffectSlots[BattleEffectRegister(func_801B46E0)];
        child->Pos = effect->Pos;
        child->unk10 = (u16)effect->unk10;
    }
    if (effect->AnimationFrame < 10) {
        D_800F5B70.b = 0;
        D_800F5B70.g = 0;
        D_800F5B70.r = 0;
        flashValue = effect->AnimationFrame * 0xCC;
    } else if (effect->AnimationFrame >= 0x3C) {
        flashValue = 0x800 - ((effect->AnimationFrame - 0x3C) * 0xCC);
    } else {
        flashValue = 0x800;
    }
    if (effect->AnimationFrame == 0x3E) {
        for (bitIndex = 0; bitIndex < 10; bitIndex++) {
            if ((1 << bitIndex) & D_801EA26C) {
                func_800D5774(bitIndex);
            }
        }
    }
    if (effect->AnimationFrame >= 0x46) {
        flashValue = 0;
        effect->StartFrame = -1;
    }
    D_800F5B74 = flashValue;
    framePointer = &effect->AnimationFrame;
    *framePointer += 1;
}

void func_801B57EC(void) {
    Lv5DeathData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B5258)];
    BattleEntityGetCenter(D_801EA26C, &effect->Pos);
    effect->Pos.vy = -0x600;
    effect->unk10 = 0x900;
    D_801EA270 = effect->Pos;
    BattleAkaoCommand(0x29, BattleEntityGetStereoPan(D_801EA26C), 0xA3);
}

void func_801B58B4(s32 targetMask) {
    D_801EA268 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B5938, 0, 0, 0);
    BattleEffectRegister(func_801B57EC);
    D_801EA26C = targetMask;
    D_801EA278 = 0;
}
