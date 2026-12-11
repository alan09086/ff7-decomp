//! PSYQ=3.5 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include "choco0.h"
#include <libc.h>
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
    s16 value;
    s16 counter;
} Lasboss3Clock;

extern SVECTOR D_801BBC88;
extern SVECTOR D_801BBA14;
extern SVECTOR D_801BBA1C;
extern ModelRenderDesc D_801BB9E0;
extern s16 D_801BB9F0;
extern SVECTOR** D_801BB9F4[];
extern s32* D_801BBE44;
extern s32* D_801BBE48;
extern u16 D_801BBC90[2];
extern u16 D_801BBC94[2];
extern ModelRenderDesc D_801BB8DC;
extern s32** D_801BB8EC[];

extern s16 D_801BA9B0;
extern SVECTOR D_801BBC5C;
extern ModelRenderDesc D_801BBC4C;
extern s32* D_801BBDFC;

extern s16 D_801BB4A8[];
extern SpriteRenderDesc D_801BB850;
extern SVECTOR D_801BB85C;
extern VECTOR D_801BB864;
extern SpriteAnim* D_801BBEAC;
extern SVECTOR D_801BBAF0;
extern s16 D_801BBAEA;
extern void* D_801BC6BC;
extern void* D_801BC6C8;
extern u16 D_801BC6CC;

typedef struct {
    s16 frameIndex;
    s16 padding;
} LasbossTextureFrame;

extern SpriteRenderDesc D_801BBA24;
extern LasbossTextureFrame D_801BBA30[];
extern SVECTOR D_801BBA4C;
extern SVECTOR D_801BBA54;
extern VECTOR D_801BBA5C;
extern SpriteAnim* D_801BBEC4;
#ifndef PLATFORM_PSYZ
// PSY-Z's libgte.h declares it returning void; the result is not used
s32 RotTransSV(SVECTOR* source, SVECTOR* dest, s32* flag);
#endif
extern ModelRenderDesc D_801BB8F8;
extern s32* D_801BBE6C;
extern SVECTOR D_801BB950;
extern VECTOR D_801BB940;
extern ModelRenderDesc D_801BB930;
extern s32* D_801BBE90;
extern SVECTOR D_801BB978;
extern VECTOR D_801BB968;
extern ModelRenderDesc D_801BB958;
extern s32* D_801BBE8C;
extern SVECTOR D_801BBC2C;
extern VECTOR D_801BBC0C;
extern ModelRenderDesc D_801BBC1C;
extern s32* D_801BBE04;
extern s16* D_801BC6C0;
extern s16 D_801FC708[2];
extern s16 D_801BBB02;
extern VECTOR D_801BBB08;
extern s32* D_801BBE34;
extern SVECTOR D_801BBEE8[];
extern s16 D_801BC528[];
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
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    union {
        SVECTOR velocity;
        struct {
            s16 unk0C;
            s16 Angle;
        } stars;
        struct {
            s16* Script;
            MATRIX* SceneMatrix;
        } camera;
    } u;
    s16 Scale;
    s16 unk16;
    s16 Size;
    s16 Gravity;
    s32 unk1C;
} Lasboss3Particle;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    u8 padding0C[0xC];
    s16 Scale;
    s16 padding1A;
    s32 padding1C;
} Lasboss3Effect;

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    union {
        SVECTOR Velocity;
        struct {
            s16 unk0C;
            s16 Angle;
        } stars;
    } u;
    s16 Scale;
    s16 unk16;
    s16 unk18;
    s16 Duration;
    s32 unk1C;
} Lasboss3MotionData;
extern Choco0Data g_BattleEffectSlots[];
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
extern SVECTOR D_801BB928;
extern VECTOR D_801BB918;
extern ModelRenderDesc D_801BB908;
extern SVECTOR D_801BBAA4;
extern VECTOR D_801BBB44;
extern ModelRenderDesc D_801BBB54;
extern s32** D_801BBB64[];
extern ModelRenderDesc D_801BBA94;
extern s32** D_801BBAAC[];
extern s32** D_801BB990[];
extern ModelRenderDesc D_801BB980;
extern s32* D_801BBE94;
extern void* D_80163C74;
extern ModelRenderDesc D_801BB9B8;
extern s16 D_801BB9B2;
extern u_long* D_801BB9C8[];
extern s32* D_801BBE30;
extern s32* D_801BBE88;
extern u8 D_801590E4[];
extern s32 D_801590E8[];
extern s16* D_801BC6B8;
extern s16* D_801BC6C4;
extern VECTOR D_801BC6D0;
extern VECTOR D_801BC6E0;
extern s16 D_800F5B74;
extern SVECTOR D_801BBCD4;
extern MATRIX D_801BBD4C;
extern s8 D_800FAFDC;
extern SpriteRenderDesc D_801D4708;
extern SpriteRenderDesc D_801BB82C;
extern SVECTOR D_801BB838;
extern VECTOR D_801BB840;
extern SpriteAnim* D_801BBEB4;
extern s16 D_801BBED4[];
extern s16 D_801BBD6C;
extern s16 D_801BBD70;
extern s16 D_801BBD78;
extern s32* D_801BC700;
extern s32* D_801BC704;
extern s32 D_801BC708;
extern s32 D_801DC708;
void* func_801B057C(
    ModelRenderDesc* desc, u_long** ot, s32 otLength, void* prim, s32 positionsAddr, s32 framesAddr, s32 worldAddr);
void func_801B0464(SVECTOR* pos, u_long** arg1, VECTOR* vec, s32 arg3);
extern SpriteRenderDesc D_801BB7F4;
extern SpriteAnim* D_801BBED0;
extern VECTOR D_801BBB70;
extern SVECTOR D_801BBB90;
extern ModelRenderDesc D_801BBB80;
extern s32* D_801BBE10;
extern s32* D_801BBE0C;
extern VECTOR D_801BBB98;
extern ModelRenderDesc D_801BBBA8;
extern SVECTOR D_801BBBB8;
extern SVECTOR D_801BBA8C;
extern VECTOR D_801BBA7C;
extern ModelRenderDesc D_801BBA6C;
extern s32* D_801BBE38;
extern u8 D_8015190F[][2972];
extern SVECTOR D_801BBCB8;
extern VECTOR D_801BBC98;
extern ModelRenderDesc D_801BBCA8;
extern s16 D_801BBD74;
extern s16 D_801BB7D0;
extern SVECTOR D_801BBBE0;
extern VECTOR D_801BBBC0;
extern ModelRenderDesc D_801BBBD0;
extern s32* D_801BBE08;
extern SVECTOR D_801BBAD8;
extern ModelRenderDesc D_801BBAC8;
extern SpriteAnim** D_801BBAC0[];
s32 func_800C4FC8(s16 r, s16 g, s16 b);
void func_801BA85C(s32 arg0, s32 arg1);
void func_801B1380(void);
void func_801B637C(void);
void func_801BA6A8(void);
void func_801B7FF4(void);
void* func_801B0C18(
    ModelRenderDesc* desc, u_long** ot, s32 otLength, void* prim, s32 positionsAddr, s32 framesAddr, s32 worldAddr);
void func_801B2F80(void);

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
} Lasboss3CameraPath; // size:0x2C
extern Lasboss3CameraPath D_801BBCDC;
extern Lasboss3CameraPath D_801BBD08;
extern Lasboss3CameraPath* D_801BBD34;
extern Lasboss3CameraPath* D_801BBD38;
extern s16 D_80162084;
extern SVECTOR g_BattleCameraPos;
extern SVECTOR g_BattleCameraTarget;

void BattleFixedPointRampUpdateInit(s32 amplitude, s32 frames);
void func_800C610C(void);
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern u8 D_800F8380;
extern SVECTOR D_801BBCC4;
extern SVECTOR D_801BBCCC;
extern s16 D_801BBD3C[3];
extern u_long* D_801BBD7C;
extern u_long* D_801BBD80;
extern u_long* D_801BBD84;
extern u_long* D_801BBD88;
extern u_long* D_801BBD8C;
extern u_long* D_801BBD90;
extern u_long* D_801BBD94;
extern u_long* D_801BBD98;
extern u_long* D_801BBD9C;
extern u_long* D_801BBDA0;
extern u_long* D_801BBDA4;
extern u_long* D_801BBDA8;
extern u_long* D_801BBDAC;
extern u_long* D_801BBDB0;
extern u_long* D_801BBDB4;
extern u_long* D_801BBDB8;
extern u_long* D_801BBDBC;
extern u_long* D_801BBDC0;
extern u_long* D_801BBDC4;
extern u_long* D_801BBDC8;
extern u_long* D_801BBDCC;
extern u_long* D_801BBDD0;
extern u_long* D_801BBDD4;
extern u_long* D_801BBDD8;
extern u_long* D_801BBDDC;
extern u_long* D_801BBDE0;
extern u_long* D_801BBDE4;
extern u_long* D_801BBDE8;
extern u_long* D_801BBDEC;
extern u_long* D_801BBDF0;
extern u_long* D_801BBDF4;
extern u_long* D_801BBDF8;
extern void* D_801BBE14;
extern void* D_801BBE18;
extern void* D_801BBE1C;
extern void* D_801BBE3C;
extern void* D_801BBE40;
extern void* D_801BBE4C;
extern void* D_801BBE50;
extern void* D_801BBE54;
extern void* D_801BBE58;
extern void* D_801BBE5C;
extern void* D_801BBE60;
extern void* D_801BBE64;
extern void* D_801BBE68;
extern void* D_801BBE78;
extern void* D_801BBE7C;
extern void* D_801BBE80;
extern void* D_801BBE84;
extern void* D_801BBE98;
extern void* D_801BBE9C;
extern void* D_801BBEA0;
extern void* D_801BBEB0;
extern void* D_801BBEB8;
extern void* D_801BBEBC;
extern void* D_801BBEC0;
extern u8 D_801D9F08[];
extern u8 D_801F9F08[];

static void func_801B0040(s32 arg0, s32 arg1) { func_801BA85C(arg0, arg1); }

void func_801B0060(s16 targetMask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 i;
    s16 count;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, D_8015190F[i][0], &pos);
            count++;
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

static void func_801B0208(s32 base, s16 range, SVECTOR* out) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;

    offset.vx = offset.vz = 0;
    offset.vy = base + ((rand() % range) * 2 - range);
    rot.vy = 0;
    rot.vx = rand() % 800 - 400;
    rot.vz = rand() % 800 - 400;
    RotMatrix(&rot, &matrix);
    ApplyMatrixSV(&matrix, &offset, out);
}

void func_801B0338(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
    MATRIX matrix;
    MATRIX unused;
    VECTOR normal;
    VECTOR scaleVec;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((depthBias * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((depthBias * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((depthBias * normal.vz) >> 12) + matrix.t[2];
    }
    RotMatrixYXZ(rot, &matrix);
    scaleVec.vx = scaleVec.vy = scaleVec.vz = scale;
    ScaleMatrix(&matrix, &scaleVec);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

void func_801B0464(SVECTOR* pos, u_long** arg1, VECTOR* vec, s32 arg3) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR normal;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (arg3 != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((arg3 * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((arg3 * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((arg3 * normal.vz) >> 12) + matrix.t[2];
    }
    RotMatrixYXZ((SVECTOR*)arg1, &matrix);
    ScaleMatrix(&matrix, vec);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

void* func_801B057C(
    ModelRenderDesc* desc, u_long** ot, s32 otLength, void* prim, s32 positionsAddr, s32 framesAddr, s32 worldAddr) {
    s32 flag;
    s32 winding;
    s32 depth;
    SVECTOR* work;
    MATRIX* local;
    MATRIX* combined;
    VECTOR* scale;
    SVECTOR* positions;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    POLY_FT3* packet;
    void* nextPrim;
    s32 i;
    s32 count;
    u16 tpage;

    work = (SVECTOR*)0x1F800000;
    local = (MATRIX*)0x1F800028;
    combined = (MATRIX*)0x1F800048;
    scale = (VECTOR*)0x1F800068;
    packet = prim;
    nextPrim = prim;
    vertices = (u8*)(desc->model + 1);
    positions = (SVECTOR*)positionsAddr;
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (*(u16*)entry & 0x19F) | desc->tpage;
    entry += 2;
    for (i = 0; i < count; i++) {
        first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)->vertex[0]);
        second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)->vertex[1]);
        third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)->vertex[2]);
        if (((s16*)framesAddr)[i] < 20) {
            work[0].vx = ((s16*)framesAddr)[i] * 256;
            work[0].vy = ((s16*)framesAddr)[i] * 128;
            work[0].vz = 0;
            RotMatrix(work, local);
            scale->vx = scale->vy = scale->vz = 0x1000 - ((s16*)framesAddr)[i] * 200;
            ScaleMatrix(local, scale);
            work[4].vx = ((first->vx + second->vx) + third->vx) / 3;
            work[4].vy = ((first->vy + second->vy) + third->vy) / 3;
            work[4].vz = ((first->vz + second->vz) + third->vz) / 3;
            work[0].vx = first->vx - work[4].vx;
            work[0].vy = first->vy - work[4].vy;
            work[0].vz = first->vz - work[4].vz;
            work[1].vx = second->vx - work[4].vx;
            work[1].vy = second->vy - work[4].vy;
            work[1].vz = second->vz - work[4].vz;
            work[2].vx = third->vx - work[4].vx;
            work[2].vy = third->vy - work[4].vy;
            work[2].vz = third->vz - work[4].vz;
            local->t[0] = work[4].vx + positions->vx;
            local->t[1] = work[4].vy + positions->vy;
            local->t[2] = work[4].vz + positions->vz;
            gte_SetRotMatrix((MATRIX*)worldAddr);
            gte_ldclmv(&local->m[0][0]);
            gte_rtir();
            gte_stclmv(&combined->m[0][0]);
            gte_ldclmv(&local->m[0][1]);
            gte_rtir();
            gte_stclmv(&combined->m[0][1]);
            gte_ldclmv(&local->m[0][2]);
            gte_rtir();
            gte_stclmv(&combined->m[0][2]);
            gte_SetTransMatrix((MATRIX*)worldAddr);
            gte_ldlv0(local->t);
            gte_rtv0tr();
            gte_stlvl(combined->t);
            gte_SetRotMatrix(combined);
            gte_SetTransMatrix(combined);
            gte_ldv3(work, work + 1, work + 2);
            gte_rtpt();
            gte_stflg(&flag);
            gte_nclip();
            if (!(flag & 0x60000)) {
                gte_stopz(&winding);
                if (winding > 0 || ((s16*)framesAddr)[i] > 0) {
                    gte_avsz3();
                    ((POLY_FT3*)nextPrim)->tag = 0x07000000;
                    PSYZ_TAG_WORD(nextPrim, 0x07000000);
                    gte_stotz(&depth);
                    addPrim(OT_ENTRY(ot, depth >> (14 - otLength)), nextPrim);
                    gte_stsxy3(&((POLY_FT3*)nextPrim)->x0, &((POLY_FT3*)nextPrim)->x1, &((POLY_FT3*)nextPrim)->x2);
                    *(u32*)&packet->u0 = ((ModelTexTri*)entry)->uv0Clut;
                    *(u16*)&packet->u1 = ((ModelTexTri*)entry)->uv1;
                    *(u16*)&packet->u2 = ((ModelTexTri*)entry)->uv2;
                    packet->tpage = tpage;
                    if (desc->flags & 0x80) {
                        u32 brightness = ((ModelTexTri*)entry)->brightness;
                        u32 color = brightness << 16;
                        u32 lower = (brightness << 8) | 0x24000000;
                        color |= lower;
                        color |= brightness;
                        *(u32*)&packet->r0 = color;
                    } else {
                        u32 brightness = desc->color;
                        u32 color = brightness << 16;
                        u32 lower = (brightness << 8) | 0x24000000;
                        color |= lower;
                        color |= brightness;
                        *(u32*)&packet->r0 = color;
                    }
                    packet++;
                    nextPrim = (u8*)nextPrim + sizeof(POLY_FT3);
                }
            }
        }
        positions++;
        entry += sizeof(ModelTexTri);
    }
    return nextPrim;
}

void* func_801B0C18(
    ModelRenderDesc* desc, u_long** ot, s32 otLength, void* prim, s32 positionsAddr, s32 framesAddr, s32 worldAddr) {
    s32 flag;
    s32 winding;
    s32 depth;
    SVECTOR* work;
    MATRIX* local;
    MATRIX* combined;
    SVECTOR* positions;
    u8* vertices;
    u8* entry;
    SVECTOR* first;
    SVECTOR* second;
    SVECTOR* third;
    POLY_FT3* packet;
    void* nextPrim;
    s32 count;
    u16 tpage;
    s32 i;

    work = (SVECTOR*)0x1F800000;
    local = (MATRIX*)0x1F800028;
    combined = (MATRIX*)0x1F800048;
    packet = prim;
    nextPrim = prim;
    vertices = (u8*)(desc->model + 1);
    positions = (SVECTOR*)positionsAddr;
    entry = vertices + desc->model[0];
    count = *(s16*)entry;
    entry += 2;
    tpage = (*(u16*)entry & 0x19F) | desc->tpage;
    entry += 2;
    for (i = 0; i < count; i++) {
        first = (SVECTOR*)(vertices + ((ModelTexTri*)entry)->vertex[0]);
        second = (SVECTOR*)(vertices + ((ModelTexTri*)entry)->vertex[1]);
        third = (SVECTOR*)(vertices + ((ModelTexTri*)entry)->vertex[2]);
        work[0].vx = ((s16*)framesAddr)[i] * 256;
        work[0].vy = ((s16*)framesAddr)[i] * 128;
        work[0].vz = 0;
        RotMatrix(work, local);
        work[4].vx = (first->vx + second->vx + third->vx) / 3;
        work[4].vy = (first->vy + second->vy + third->vy) / 3;
        work[4].vz = (first->vz + second->vz + third->vz) / 3;
        work[0].vx = first->vx - work[4].vx;
        work[0].vy = first->vy - work[4].vy;
        work[0].vz = first->vz - work[4].vz;
        work[1].vx = second->vx - work[4].vx;
        work[1].vy = second->vy - work[4].vy;
        work[1].vz = second->vz - work[4].vz;
        work[2].vx = third->vx - work[4].vx;
        work[2].vy = third->vy - work[4].vy;
        work[2].vz = third->vz - work[4].vz;
        local->t[0] = work[4].vx + positions->vx;
        local->t[1] = work[4].vy + positions->vy;
        local->t[2] = work[4].vz + positions->vz;
        gte_SetRotMatrix((MATRIX*)worldAddr);
        gte_ldclmv(&local->m[0][0]);
        gte_rtir();
        gte_stclmv(&combined->m[0][0]);
        gte_ldclmv(&local->m[0][1]);
        gte_rtir();
        gte_stclmv(&combined->m[0][1]);
        gte_ldclmv(&local->m[0][2]);
        gte_rtir();
        gte_stclmv(&combined->m[0][2]);
        gte_SetTransMatrix((MATRIX*)worldAddr);
        gte_ldlv0(local->t);
        gte_rtv0tr();
        gte_stlvl(combined->t);
        gte_SetRotMatrix(combined);
        gte_SetTransMatrix(combined);
        gte_ldv3(work, work + 1, work + 2);
        gte_rtpt();
        gte_stflg(&flag);
        gte_nclip();
        if (!(flag & 0x60000)) {
            gte_stopz(&winding);
            if (winding > 0 || ((s16*)framesAddr)[i] > 0) {
                gte_avsz3();
                ((POLY_FT3*)nextPrim)->tag = 0x07000000;
                PSYZ_TAG_WORD(nextPrim, 0x07000000);
                gte_stotz(&depth);
                addPrim(OT_ENTRY(ot, depth >> (14 - otLength)), nextPrim);
                gte_stsxy3(&((POLY_FT3*)nextPrim)->x0, &((POLY_FT3*)nextPrim)->x1, &((POLY_FT3*)nextPrim)->x2);
                *(u32*)&packet->u0 = ((ModelTexTri*)entry)->uv0Clut;
                *(u16*)&packet->u1 = ((ModelTexTri*)entry)->uv1;
                *(u16*)&packet->u2 = ((ModelTexTri*)entry)->uv2;
                packet->tpage = tpage;
                if (desc->flags & 0x80) {
                    u32 brightness = ((ModelTexTri*)entry)->brightness;
                    u32 color = brightness << 16;
                    u32 lower = (brightness << 8) | 0x24000000;
                    color |= lower;
                    color |= brightness;
                    *(u32*)&packet->r0 = color;
                } else {
                    u32 brightness = desc->color;
                    u32 color = brightness << 16;
                    u32 lower = (brightness << 8) | 0x24000000;
                    color |= lower;
                    color |= brightness;
                    *(u32*)&packet->r0 = color;
                }
                packet++;
                nextPrim = (u8*)nextPrim + sizeof(POLY_FT3);
            }
        }
        positions++;
        entry += sizeof(ModelTexTri);
    }
    return nextPrim;
}

static s32 func_801B1254(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = D_801FC708[-word - 1];
    }
    return word;
}

static s32 func_801B1290(s32 value, s32 curve) {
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

void func_801B1380(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100]; // The camera callback reserves this work area in its original frame.
    s32 flag;

    otherEnd = (SVECTOR*)0x1F800008;
    worldPos = (VECTOR*)0x1F800010;
    effect = (Choco0Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)0x1F800000;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            D_801BBCDC.ActorIndex = -1;
            D_801BBD08.ActorIndex = -1;
            D_801BBCDC.FramesLeft = 0;
            D_801BBD08.FramesLeft = 0;
            effect->AnimationFrame = 1;
        }
        while (D_801BBCDC.FramesLeft == 0 || D_801BBD08.FramesLeft == 0) {
            command = *effect->u.camera.Script++;
            if (command & CAM_EYE) {
                D_801BBD34 = &D_801BBCDC;
                D_801BBD38 = &D_801BBD08;
            } else {
                D_801BBD34 = &D_801BBD08;
                D_801BBD38 = &D_801BBCDC;
            }
            D_801BBD34->Opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (D_801BBD34->Opcode) {
            case CAM_OP_SET_POS:
                D_801BBD34->Pos.vx = *effect->u.camera.Script++;
                D_801BBD34->Pos.vy = *effect->u.camera.Script++;
                D_801BBD34->Pos.vz = *effect->u.camera.Script++;
                break;
            case CAM_OP_MOVE_TO:
                D_801BBD34->FramesLeft = func_801B1254(&effect->u.camera.Script);
                D_801BBD34->Step.vx = (*effect->u.camera.Script++ - D_801BBD34->Pos.vx) / D_801BBD34->FramesLeft;
                D_801BBD34->Step.vy = (*effect->u.camera.Script++ - D_801BBD34->Pos.vy) / D_801BBD34->FramesLeft;
                D_801BBD34->Step.vz = (*effect->u.camera.Script++ - D_801BBD34->Pos.vz) / D_801BBD34->FramesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = D_801BBD38->Pos.vx - D_801BBD34->Pos.vx;
                delta->vy = D_801BBD38->Pos.vy - D_801BBD34->Pos.vy;
                delta->vz = D_801BBD38->Pos.vz - D_801BBD34->Pos.vz;
                D_801BBD34->u.dolly.Distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                D_801BBD34->StartPos = D_801BBD34->Pos;
                D_801BBD34->FramesLeft = func_801B1254(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++;
                delta->vy = *effect->u.camera.Script++;
                delta->vz = *effect->u.camera.Script++;
                D_801BBD34->Step.vx = (delta->vx - D_801BBD34->Pos.vx) / D_801BBD34->FramesLeft;
                D_801BBD34->Step.vy = (delta->vy - D_801BBD34->Pos.vy) / D_801BBD34->FramesLeft;
                D_801BBD34->Step.vz = (delta->vz - D_801BBD34->Pos.vz) / D_801BBD34->FramesLeft;
                if (D_801BBD38->Opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = D_801BBD38->Pos.vx + D_801BBD38->Step.vx * D_801BBD38->FramesLeft;
                    otherEnd->vy = D_801BBD38->Pos.vy + D_801BBD38->Step.vy * D_801BBD38->FramesLeft;
                    otherEnd->vz = D_801BBD38->Pos.vz + D_801BBD38->Step.vz * D_801BBD38->FramesLeft;
                } else {
                    otherEnd->vx = D_801BBD38->Pos.vx;
                    otherEnd->vy = D_801BBD38->Pos.vy;
                    otherEnd->vz = D_801BBD38->Pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                D_801BBD34->u.dolly.DistanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     D_801BBD34->u.dolly.Distance) /
                    D_801BBD34->FramesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                D_801BBD34->FramesLeft = func_801B1254(&effect->u.camera.Script);
                delta->vx = *effect->u.camera.Script++ - D_801BBD34->Pos.vx;
                delta->vy = *effect->u.camera.Script++ - D_801BBD34->Pos.vy;
                delta->vz = *effect->u.camera.Script++ - D_801BBD34->Pos.vz;
                D_801BBD34->StartPos.vx = ((delta->vx - D_801BBD34->Step.vx * D_801BBD34->FramesLeft) * 2) /
                                          (D_801BBD34->FramesLeft * D_801BBD34->FramesLeft);
                D_801BBD34->StartPos.vy = ((delta->vy - D_801BBD34->Step.vy * D_801BBD34->FramesLeft) * 2) /
                                          (D_801BBD34->FramesLeft * D_801BBD34->FramesLeft);
                D_801BBD34->StartPos.vz = ((delta->vz - D_801BBD34->Step.vz * D_801BBD34->FramesLeft) * 2) /
                                          (D_801BBD34->FramesLeft * D_801BBD34->FramesLeft);
                break;
            case CAM_OP_EASE_TO:
                D_801BBD34->FramesLeft = func_801B1254(&effect->u.camera.Script);
                D_801BBD34->Curve = *effect->u.camera.Script++;
                D_801BBD34->u.ease.Progress = 0;
                D_801BBD34->StartPos.vx = D_801BBD34->Pos.vx;
                D_801BBD34->StartPos.vy = D_801BBD34->Pos.vy;
                D_801BBD34->StartPos.vz = D_801BBD34->Pos.vz;
                D_801BBD34->u.ease.ProgressStep = 0x1000 / D_801BBD34->FramesLeft;
                D_801BBD34->Step.vx = *effect->u.camera.Script++ - D_801BBD34->Pos.vx;
                D_801BBD34->Step.vy = *effect->u.camera.Script++ - D_801BBD34->Pos.vy;
                D_801BBD34->Step.vz = *effect->u.camera.Script++ - D_801BBD34->Pos.vz;
                break;
            case CAM_OP_ATTACH:
                D_801BBD34->ActorIndex = *effect->u.camera.Script++;
                if (D_801BBD34->ActorIndex == 0) {
                    D_801BBD34->ActorIndex = effect->Scale;
                }
                D_801BBD34->PartIndex = *effect->u.camera.Script++;
                break;
            case CAM_OP_DETACH:
                D_801BBD34->ActorIndex = -1;
                break;
            case CAM_OP_HOLD:
            case 9:
                D_801BBD34->FramesLeft = func_801B1254(&effect->u.camera.Script);
                break;
            case 8:
                D_80162084 = *effect->u.camera.Script++;
                break;
            default:
                effect->StartFrame = -1;
                return;
            }
        }
        D_801BBD34 = &D_801BBCDC;
        D_801BBD38 = &D_801BBD08;
        for (i = 0; i < 2; i++) {
            switch (D_801BBD34->Opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                D_801BBD34->Step.vx += D_801BBD34->StartPos.vx;
                D_801BBD34->Step.vy += D_801BBD34->StartPos.vy;
                D_801BBD34->Step.vz += D_801BBD34->StartPos.vz;
            case CAM_OP_MOVE_TO:
                D_801BBD34->Pos.vx += D_801BBD34->Step.vx;
                D_801BBD34->Pos.vy += D_801BBD34->Step.vy;
                D_801BBD34->Pos.vz += D_801BBD34->Step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                D_801BBD34->StartPos.vx += D_801BBD34->Step.vx;
                D_801BBD34->StartPos.vy += D_801BBD34->Step.vy;
                D_801BBD34->StartPos.vz += D_801BBD34->Step.vz;
                D_801BBD34->u.dolly.Distance += D_801BBD34->u.dolly.DistanceStep;
                worldPos->vx = D_801BBD38->Pos.vx - D_801BBD34->StartPos.vx;
                worldPos->vy = D_801BBD38->Pos.vy - D_801BBD34->StartPos.vy;
                worldPos->vz = D_801BBD38->Pos.vz - D_801BBD34->StartPos.vz;
                VectorNormalS(worldPos, delta);
                D_801BBD34->Pos.vx = D_801BBD38->Pos.vx - ((delta->vx * D_801BBD34->u.dolly.Distance) >> 12);
                D_801BBD34->Pos.vy = D_801BBD38->Pos.vy - ((delta->vy * D_801BBD34->u.dolly.Distance) >> 12);
                D_801BBD34->Pos.vz = D_801BBD38->Pos.vz - ((delta->vz * D_801BBD34->u.dolly.Distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = D_801BBD34->u.ease.Progress += D_801BBD34->u.ease.ProgressStep;
                t = func_801B1290(t, D_801BBD34->Curve);
                D_801BBD34->Pos.vx = D_801BBD34->StartPos.vx + ((D_801BBD34->Step.vx * t) >> 12);
                D_801BBD34->Pos.vy = D_801BBD34->StartPos.vy + ((D_801BBD34->Step.vy * t) >> 12);
                D_801BBD34->Pos.vz = D_801BBD34->StartPos.vz + ((D_801BBD34->Step.vz * t) >> 12);
                break;
            }
            D_801BBD34->FramesLeft--;
            D_801BBD34 = &D_801BBD08;
            D_801BBD38 = &D_801BBCDC;
        }
    }
    if (effect->u.camera.SceneMatrix) {
        if (D_801BBCDC.Opcode != 9) {
            SetRotMatrix(effect->u.camera.SceneMatrix);
            SetTransMatrix(effect->u.camera.SceneMatrix);
            if (D_801BBCDC.ActorIndex == -1) {
                RotTrans(&D_801BBCDC.Pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801BBCDC.Pos, worldPos);
                if (D_801BBCDC.PartIndex != -1) {
                    BattleGetPartPosition(D_801BBCDC.ActorIndex, D_801BBCDC.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801BBCDC.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801BBCDC.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801BBCDC.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->u.camera.SceneMatrix);
                SetTransMatrix(effect->u.camera.SceneMatrix);
            }
        }
        if (D_801BBD08.Opcode != 9) {
            if (D_801BBD08.ActorIndex == -1) {
                RotTrans(&D_801BBD08.Pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
                ApplyRotMatrix(&D_801BBD08.Pos, worldPos);
                if (D_801BBD08.PartIndex != -1) {
                    BattleGetPartPosition(D_801BBD08.ActorIndex, D_801BBD08.PartIndex, delta);
                } else {
                    delta->vx = g_BattleModels[D_801BBD08.ActorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[D_801BBD08.ActorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[D_801BBD08.ActorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
            }
        }
    } else {
        if (D_801BBCDC.Opcode != 9) {
            g_BattleCameraPos = D_801BBCDC.Pos;
        }
        if (D_801BBD08.Opcode != 9) {
            g_BattleCameraTarget = D_801BBD08.Pos;
        }
    }
}

static void func_801B23A8(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B1380)];
    effect->u.camera.Script = script;
    effect->u.camera.SceneMatrix = sceneMatrix;
    effect->Scale = callbackArg;
}

extern u8* D_801BC6F4[2];
extern s32 D_801BC6FC;

static void func_801B240C(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BC6FC = D_801BC6F4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B246C(void) {
    Choco0Data* effect;
    s16 frame;
    s32 x;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    x = ((rsin(D_801BB7D0 * 51) * 255) << 4) >> 16;
    D_80163C74 = func_800C4FC8(x, x, x);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= effect->unk16 - 0x14) {
            D_801BB7D0 = (u16)D_801BB7D0 - 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == effect->unk16) {
            D_801BB7D0 = 0x14;
            effect->StartFrame = -1;
        }
    }
}

void func_801B2554(void) {
    Choco0Data* effect;
    s16 frame;
    s32 angle;
    s32 x;
    Lasboss3Clock* clock;

    clock = (Lasboss3Clock*)&D_801BB7D0;
    angle = clock->counter * 51;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    x = ((rsin(angle) * 255) << 4) >> 16;
    D_80163C74 = func_800C4FC8(x, x, x);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x14) {
            clock->counter++;
        }
        if (effect->AnimationFrame >= effect->unk16 - 0x14) {
            clock->counter--;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == effect->unk16) {
            effect->StartFrame = -1;
        }
    }
}

extern s16 (*D_801BBD48)[6];

void func_801B265C(void) {
    s16 i = 0;
    s32 a;
    s32 b;
    s16* p;

    do {
        if (D_801BBD48[i][0] == 0) {
            rand();
            p = D_801BBD48[i];
            p[0] = 1;
            p[1] = 0;
            a = rand();
            D_801BBD48[i][2] = a % 3000 - 1500;
            b = rand();
            D_801BBD48[i][4] = 12000;
            D_801BBD48[i][3] = b % 3000 - 1500;
            return;
        }
        i++;
    } while (i < 256);
}

void ReadGeomOffset(s32* x, s32* y);
extern MATRIX D_801BB7D4;

void func_801B279C(void) {
    s32 oldGeomX;
    s32 oldGeomY;
    s32 projectedDepth;
    s32 flag;
    s32 depth;
    Choco0Data* effect;
    s16 (*points)[6];
    TILE_1* tile;
    s16* point;
    s16 angle;
    s16 i;
    s16 nextIndex;
    s16 nextFrame;
    u32 alpha;
    u32 color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = effect->AnimationFrame - 0x3C;
    alpha = 0x80;
    if (angle >= 0) {
        alpha = (u32)rcos(angle * 0x66) >> 5;
    }
    ReadGeomOffset(&oldGeomX, &oldGeomY);
    SetGeomOffset(0xA0, 0x5A);
    SetRotMatrix(&D_801BB7D4);
    SetTransMatrix(&D_801BB7D4);
    i = 0;
    color = alpha;
    for (; i < 256; i++) {
        point = D_801BBD48[i];
        if (point[0] == 1) {
            tile = (TILE_1*)D_801BC6FC;
            depth = RotTransPers((SVECTOR*)&point[2], (long*)&tile->x0, (long*)&projectedDepth, (long*)&flag);
            if (depth > 0) {
                SetTile1(tile);
                SetSemiTrans(tile, 1);
                tile->b0 = color;
                tile->g0 = color;
                tile->r0 = color;
                AddPrim(&g_cDb->unk70[depth >> 2], tile);
                D_801BC6FC = (s32)(tile + 1);
            }
        }
    }
    SetGeomOffset(oldGeomX, oldGeomY);
    if (D_80062D98 == 0) {
        for (i = 0; i < 8; i++) {
            func_801B265C();
        }
        i = 0;
        points = D_801BBD48;
        for (; i < 256; i++) {
            point = (s16*)((s32)(i * 12) + (s32)points);
            if (point[0] != 0) {
                point[4] -= 0x258;
                nextFrame = point[1] + 1;
                point[1] = nextFrame;
                if (nextFrame == 0x14) {
                    point[0] = 0;
                }
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B2A08(void) {
    Choco0Data* effect;
    s16 index;
    s32 frameOffset;
    s16 frameEnd;
    s16 candidate;
    s16 nearestIndex;
    u32 distance;
    u32 nearestDistance;
    u8* script;
    u8* scriptEntries;
    SVECTOR* scratchA;
    SVECTOR* scratchB;
    SVECTOR* average;
    SVECTOR* point;
    s32* delta;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        for (index = 0; index < (s16)D_801BC6CC; index++) {
            SVECTOR* offsets = (SVECTOR*)D_801BC6B8;
            SVECTOR* positions = D_801BC6BC;
            s16* flags = (s16*)D_801BC6C4;
            flags[index] = 0;
            positions[index].vz = 0;
            positions[index].vy = 0;
            positions[index].vx = 0;
            offsets[index].vz = 0;
            offsets[index].vy = 0;
            offsets[index].vx = 0;
        }
        effect->AnimationFrame++;
    } else {
        scratchA = (SVECTOR*)0x1F800008;
        scratchB = (SVECTOR*)0x1F800010;
        average = (SVECTOR*)0x1F800018;
        delta = (s32*)0x1F800020;
        frameOffset = (effect->AnimationFrame - 1) << 6;
        frameEnd = frameOffset + 64;
        script = (u8*)D_801BC6C8 + 4;
        scriptEntries = script + *((s32*)D_801BC6C8);
        scriptEntries += 4;
        if (frameEnd > (s16)D_801BC6CC) {
            frameEnd = (s16)D_801BC6CC;
        }
        index = frameOffset;
        if (index < frameEnd) {
            do {
                nearestDistance = -1U;
                for (candidate = 0; candidate < (s16)D_801BC6CC; candidate++) {
                    if (((s16*)D_801BC6C4)[candidate] == 0) {
                        point = (SVECTOR*)(script + *(s16*)(scriptEntries + candidate * 16));
                        average->vx = (point->vx + scratchA->vx + scratchB->vx) / 3;
                        average->vy = (point->vy + scratchA->vy + scratchB->vy) / 3;
                        average->vz = (point->vz + scratchA->vz + scratchB->vz) / 3;
                        delta[0] = average->vx - effect->Pos.vx;
                        delta[1] = average->vy - effect->Pos.vy;
                        delta[2] = average->vz - effect->Pos.vz;
                        distance = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
                        if (distance < nearestDistance) {
                            nearestDistance = distance;
                            nearestIndex = candidate;
                        }
                    }
                }
                D_801BC6C0[index] = nearestIndex;
                ((s16*)D_801BC6C4)[nearestIndex] = 1;
                index++;
            } while (index < frameEnd);
        }
        effect->AnimationFrame++;
        if (index == (s16)D_801BC6CC) {
            for (index = 0; index < (s16)D_801BC6CC; index++) {
                ((s16*)D_801BC6C4)[index] = 0;
            }
            effect->StartFrame = -1;
        }
    }
}
void func_801B2A08(void);

void func_801B2DCC(s32* arg0, u16* arg1) {
    Choco0Data* effect;
    u8* p;

    D_801BC6C8 = arg0;
    p = (u8*)arg0 + arg0[0];
    D_801BC6CC = *(u16*)(p + 4);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2A08)];
    effect->Pos.vx = arg1[0];
    effect->Pos.vy = arg1[1];
    effect->Pos.vz = arg1[2];
}

void func_801B2E4C(s32* arg0, s16 arg1) {
    u8* base;
    u8* ptr;
    u8* entry;
    s16 count;
    s16 i;
    s16* src;
    u8* dst;
    u8* out;

    i = 0;
    D_801BC6C8 = arg0;
    base = (u8*)arg0 + 4;
    ptr = base + arg0[0];
    count = *(u16*)ptr;
    ptr += 4;
    if (count > 0) {
        out = D_801BC6BC;
        do {
            entry = (u8*)((i << 4) + (s32)ptr);
            src = (s16*)(base + *(s16*)entry);
            dst = (u8*)((i << 3) + (s32)out);
            ((s16*)dst)[0] = src[0] / arg1;
            ((s16*)dst)[1] = src[1] / arg1;
            ((s16*)dst)[2] = src[2] / arg1;
            i++;
        } while (i < count);
    }
}

void func_801B2F80(void) {
    s16 count;
    s16 index;
    s16* timers;
    u8* positionsBase;
    SVECTOR* position;
    SVECTOR* velocity;
    s32 offset;

    count = *(s16*)&D_801BC6CC;
    for (index = 0; index < count; index++) {
        timers = (s16*)D_801BC6C4;
        positionsBase = (u8*)D_801BC6B8;

        if (timers[index] > 0) {
            offset = index * 8;
            position = (SVECTOR*)(offset + (s32)positionsBase);
            velocity = (SVECTOR*)((u8*)D_801BC6BC + offset);
            position->vx = position->vx + velocity->vx;
            position->vy = position->vy + velocity->vy;
            position->vz = position->vz + velocity->vz;
            velocity->vx = (s16)velocity->vx - (s16)velocity->vx / 10;
            velocity->vy = (s16)velocity->vy - (s16)velocity->vy / 10;
            velocity->vz = (s16)velocity->vz - (s16)velocity->vz / 10;
            timers[index] = timers[index] + 1;
        }
    }
}

static void func_801B30D0(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    D_801BB7F4.frames = D_801BBED0;
    D_80163C74 = func_800D4D90(&D_801BB7F4, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vy -= 50;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801BB814;
extern VECTOR D_801BB81C;
extern SpriteAnim** D_801BB80C[];
extern SpriteRenderDesc D_801BB800;

void func_801B31C0(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s32 raw;
    s16 phase;
    u8 color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BB814, &matrix);
    ScaleMatrix(&matrix, &D_801BB81C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BB800.frames = *D_801BB80C[effect->unk16];
    raw = (rsin((0x800 / effect->Scale) * effect->AnimationFrame) << 7) >> 12;
    phase = raw;
    if ((s16)raw >= 0x81) {
        phase = 0x80;
    }
    color = phase;
    D_801BB800.color.b = color;
    D_801BB800.color.g = color;
    D_801BB800.color.r = color;
    D_80163C74 = func_800D4D90(&D_801BB800, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == effect->Scale) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3360(void) {
    MATRIX mat;
    Choco0Data* effect;
    s32 raw;
    s16 phase;
    u8 color;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BB838, &mat);
    ScaleMatrix(&mat, &D_801BB840);
    mat.t[0] = effect->Pos.vx;
    mat.t[1] = effect->Pos.vy;
    mat.t[2] = effect->Pos.vz;
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    D_801BB82C.frames = D_801BBEB4;
    D_801BB82C.frameIndex = effect->unk16;
    raw = (rsin(effect->AnimationFrame * 0x44) << 7) >> 12;
    phase = raw;
    if ((s16)raw >= 0x81) {
        phase = 0x80;
    }
    color = phase;
    D_801BB82C.color.b = color;
    D_801BB82C.color.g = color;
    D_801BB82C.color.r = color;
    D_80163C74 = func_800D4D90(&D_801BB82C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B34C0(void) {
    Choco0Data* effect;
    Choco0Data* spawn;
    s32 base;
    s32 vy;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame % 5 == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B3360)];
            spawn->Pos.vx = 200;
            base = (effect->unk16 * 35) << 2;
            vy = base - 300;
            if (effect->unk16 == 3) {
                vy = base - 160;
            }
            spawn->Pos.vy = vy;
            spawn->Pos.vz = 4000;
            spawn->unk16 = effect->unk16;
            effect->unk16++;
            if (effect->unk16 == 4) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B35E4(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 brightness;
    u8 color;
    s16 timer;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BB85C, &matrix);
    ScaleMatrix(&matrix, &D_801BB864);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = &D_801BB850;
    desc->frames = D_801BBEAC;
    D_801BB850.frameIndex = (u16)effect->unk16;
    brightness = (rcos(effect->AnimationFrame * 20) << 8) >> 12;
    if (brightness > 0x80) {
        brightness = 0x80;
    }
    color = brightness;
    D_801BB850.color.b = color;
    D_801BB850.color.g = color;
    D_801BB850.color.r = color;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        timer = ((u16*)&effect->unk18)[1];
        ((u16*)&effect->unk18)[1] = timer + 1;
        if (timer < 8) {
            effect->Pos.vx += effect->u.velocity.vx;
            effect->u.velocity.vx -= effect->u.velocity.vx / 8;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B35E4(void);

void func_801B3790(void) {
    Choco0Data* slot;
    Choco0Data* newSlot;
    s32 unk16;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (((slot->AnimationFrame % 10) << 0x10) == 0) {
            newSlot = &g_BattleEffectSlots[BattleEffectRegister(func_801B35E4)];
            newSlot->Pos.vx = -3000;
            unk16 = slot->unk16;
            newSlot->Pos.vz = 4000;
            newSlot->u.velocity.vx = 350;
            newSlot->Pos.vy = unk16 * 100 - 800;
            newSlot->AnimationFrame = slot->unk16 * 10;
            newSlot->unk16 = slot->unk16;
            ((s16*)&newSlot->unk18)[1] = 0;
            slot->unk16++;
            if (slot->unk16 == 4) {
                slot->StartFrame = -1;
            }
        }
        slot->AnimationFrame++;
    }
}

extern SVECTOR D_801BB884;
extern VECTOR D_801BB88C;
extern SpriteAnim* D_801BB874;
extern s16 D_801BB87E;
extern SVECTOR D_801BB8C4;
extern VECTOR D_801BB8CC;
extern s32 D_801BB8B8;
extern u8 D_801BB8BC;
extern u8 D_801BB8BD;
extern u8 D_801BB8BE;
extern SpriteAnim* D_801BBEC8;
extern SpriteAnim* D_801BBEA4;
extern SpriteAnim* D_801BBECC;
extern s32 D_801BB89C;
extern VECTOR D_801BB8A8;
extern u8 D_801BB8A0;
extern u8 D_801BB8A1;
extern u8 D_801BB8A2;

void func_801B38C8(void) {
    Choco0Data* effect;
    MATRIX matrix;
    s32 geomX;
    s32 geomY;
    u32 alpha;
    s16 angle;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    alpha = 0x80;
    angle = effect->AnimationFrame - 60;
    if (angle >= 0) {
        alpha = (u32)rcos(angle * 102) >> 5;
    }
    ReadGeomOffset(&geomX, &geomY);
    SetGeomOffset(0xA0, 0x5A);
    D_801BB884.vz = effect->AnimationFrame * 4;
    RotMatrix(&D_801BB884, &matrix);
    ScaleMatrix(&matrix, &D_801BB88C);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0xFA0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (SpriteRenderDesc*)&D_801BB874;
    D_801BB87E = alpha;
    desc->frames = D_801BBEA4;
    D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
    SetGeomOffset(geomX, geomY);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3A30(void) {
    Choco0Data* effect;
    MATRIX matrix;
    SVECTOR rot;
    s32 geomX;
    s32 geomY;
    u32 alpha;
    s16 angle;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    alpha = 0x80;
    angle = effect->AnimationFrame - 60;
    if (angle >= 0) {
        alpha = (u32)rcos(angle * 102) >> 5;
    }
    ReadGeomOffset(&geomX, &geomY);
    SetGeomOffset(0xA0, 0x5A);
    desc = (SpriteRenderDesc*)&D_801BB89C;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = effect->AnimationFrame * 8;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801BB8A8);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0x1770;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc->frames = D_801BBECC;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk4070, 1, D_80163C74);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -effect->AnimationFrame * 8;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &D_801BB8A8);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0x1770;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BB8A0 = D_801BB8A1 = D_801BB8A2 = alpha;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk4070, 1, D_80163C74);
    SetGeomOffset(geomX, geomY);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3C4C(void) {
    MATRIX matrix;
    s32 geomX;
    s32 geomY;
    u32 alpha;
    Choco0Data* effect;
    SpriteRenderDesc* desc;
    s16 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    alpha = 0x80;
    angle = effect->AnimationFrame - 60;
    if (angle >= 0) {
        alpha = (u32)rcos(angle * 102) >> 5;
    }
    ReadGeomOffset(&geomX, &geomY);
    SetGeomOffset(0xA0, 0x5A);
    RotMatrix(&D_801BB8C4, &matrix);
    ScaleMatrix(&matrix, &D_801BB8CC);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0x1770;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (SpriteRenderDesc*)&D_801BB8B8;
    D_801BB8BC = D_801BB8BD = D_801BB8BE = alpha;
    desc->frames = D_801BBEC8;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk4070, 1, D_80163C74);
    SetGeomOffset(geomX, geomY);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x46) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B3DB8(void) {
    MATRIX matrix;
    SVECTOR rotation;
    VECTOR scale;
    Lasboss3Particle* effect;
    s16 nextFrame;
    u16 currentFrame;
    u16 lifetime;
    s32 rotationFrame;
    s32 velocityX;
    s32 velocityY;
    s32 velocityZ;

    effect = (Lasboss3Particle*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotationFrame = effect->AnimationFrame;
    rotation.vx = -(rotationFrame << 8);
    rotation.vy = effect->AnimationFrame * 100;
    rotation.vz = effect->AnimationFrame * 20;
    RotMatrixYXZ(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->Size;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BB8DC.model = D_801BB8EC[effect->unk16][0];
    currentFrame = effect->AnimationFrame;
    lifetime = effect->Scale;
    if (effect->AnimationFrame < effect->Scale - 8) {
        D_801BB8DC.flags = 0;
        D_801BB8DC.color = 0x80;
    } else {
        D_801BB8DC.flags = 8;
        D_801BB8DC.color = (u32)rsin((s16)(lifetime - currentFrame) << 7) >> 5;
    }
    D_80163C74 = func_800D29D4(&D_801BB8DC, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        velocityX = (effect->u.velocity.vx * D_801BA9B0) >> 12;
        velocityY = (effect->u.velocity.vy * D_801BA9B0) >> 12;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        velocityZ = (effect->u.velocity.vz * D_801BA9B0) >> 12;
        effect->u.velocity.vx = velocityX;
        effect->u.velocity.vy = velocityY;
        effect->u.velocity.vz = velocityZ;
        effect->u.velocity.vy = (u16)effect->u.velocity.vy + (u16)effect->Gravity;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->u.velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
        if (nextFrame == effect->Scale) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4004(void) {
    Choco0Data* effect;
    Lasboss3Particle* particle;
    s16 size;
    s16 randomValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x8C) {
            if (!(effect->AnimationFrame % 2)) {
                particle = (Lasboss3Particle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3DB8)];
                size = rand() % 4000;
                randomValue = rand() % 6000;
                particle->Pos.vy = 0;
                particle->Pos.vz = size - 1000;
                particle->Pos.vx = randomValue - 3000;
                particle->u.velocity.vx = 0;
                particle->u.velocity.vy = -500 - (rand() % 1500);
                particle->u.velocity.vz = 0;
                particle->Size = (rand() % 14336) + 2048;
                particle->Gravity = 0;
                particle->unk16 = rand() % 3;
                particle->Scale = 0x14;
            }
        } else {
            D_801BA9B0 = 0xF00;
            if (!(effect->AnimationFrame % 2)) {
                particle = (Lasboss3Particle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3DB8)];
                particle->Pos.vx = (rand() % 10000) - 5000;
                particle->Pos.vy = (rand() % 500) - 500;
                particle->Pos.vz = (rand() % 2000) - 2000;
                particle->u.velocity.vx = 0;
                particle->u.velocity.vy = -50 - (rand() % 200);
                particle->u.velocity.vz = 780 - (rand() % 400);
                particle->Size = (rand() % 11264) + 1024;
                particle->Gravity = 0;
                particle->unk16 = rand() % 3;
                particle->Scale = 0x14;
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xDC) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B43CC(void) {
    MATRIX matrix;
    s32 unused[7];
    VECTOR scale;
    SVECTOR rotation;
    SVECTOR offset;
    Choco0Data* effect;
    Choco0Data* particle;
    ModelRenderDesc* descriptor;
    void* nextBuffer;
    s16 scaleValue;
    s16 i;
    s16 frame;
    s32 randomValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    descriptor = &D_801BB8F8;
    rotation.vx = (s16)effect->AnimationFrame * 32;
    rotation.vy = (s16)effect->AnimationFrame * 16;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scaleValue = effect->unk18;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    descriptor->flags = 0;
    descriptor->color = 0x80;
    descriptor->model = D_801BBE6C;
    nextBuffer = func_800D29D4(descriptor, (u32**)&g_cDb->unk70[0xFFF], 0, D_80163C74);
    D_80163C74 = nextBuffer;
    rotation.vx = (s16)effect->AnimationFrame * 32;
    rotation.vy = -((s16)effect->AnimationFrame * 32);
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scaleValue = effect->unk18;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    descriptor->flags = 8;
    descriptor->color = 0x80;
    descriptor->model = D_801BBE6C;
    D_80163C74 = func_800D29D4(descriptor, (u32**)&g_cDb->draw.dr_env.code[0xC], 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        i = 0;
        do {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B30D0)];
            rotation.vx = 0;
            randomValue = rand();
            rotation.vy = randomValue % 0x800 - 0x400;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = ((s16)(u16)effect->unk18 / 2) + 0x1F4;
            ApplyMatrixSV(&matrix, &offset, &offset);
            particle->Pos.vx = (u16)effect->Pos.vx + offset.vx;
            particle->Pos.vy = 0;
            particle->Pos.vz = (u16)effect->Pos.vz + offset.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 0xC8;
            ApplyMatrixSV(&matrix, &offset, &particle->u.velocity);
        } while (++i < 3);
        *(u16*)&effect->unk18 += 0x40;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF0) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B4704(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s32 unused[8];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801BB928, &matrix);
    ScaleMatrix(&matrix, &D_801BB918);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BB908.model = D_801BBE94;
    D_80163C74 = func_800D29D4(&D_801BB908, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x77) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4804(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 frame;
    s16 frameOffset;
    s16 i;
    s32 unused[8];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BB930.model = D_801BBE90;
    RotMatrixYXZ(&D_801BB950, &matrix);
    ScaleMatrix(&matrix, &D_801BB940);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    frame = effect->AnimationFrame;
    if (frame < 0x1F) {
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_80163C74 = func_800D29D4(&D_801BB930, g_cDb->unk70, 12, D_80163C74);
    } else {
        D_80163C74 =
            func_801B0C18(&D_801BB930, g_cDb->unk70, 12, D_80163C74, (s32)D_801BC6B8, (s32)D_801BC6C4, (s32)&matrix);
    }
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0x1E) {
        func_801B2E4C(D_801BBE90, 2);
    }
    frameOffset = (u16)effect->AnimationFrame;
    if (((u16)frameOffset - 0x1E) < 0x10U) {
        frameOffset -= 0x1E;
        for (i = 0; i < 0x14; i++) {
            ((s16*)D_801BC6C4)[D_801BC6C0[frameOffset * 20 + i]] = 1;
        }
    }
    if (effect->AnimationFrame >= 0x1E) {
        func_801B2F80();
    }
    frame = (u16)effect->AnimationFrame + 1;
    effect->AnimationFrame = frame;
    if (frame == 0x5A) {
        effect->StartFrame = -1;
    }
}

void func_801B4A28(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 frame;
    s16 frameOffset;
    s16 i;
    s32 unused[8];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801BB958.model = D_801BBE8C;
    RotMatrixYXZ(&D_801BB978, &matrix);
    ScaleMatrix(&matrix, &D_801BB968);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    frame = effect->AnimationFrame;
    if (frame < 0x1F) {
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_80163C74 = func_800D29D4(&D_801BB958, g_cDb->unk70, 12, D_80163C74);
    } else {
        D_80163C74 =
            func_801B0C18(&D_801BB958, g_cDb->unk70, 12, D_80163C74, (s32)D_801BC6B8, (s32)D_801BC6C4, (s32)&matrix);
    }
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0x1E) {
        func_801B2E4C(D_801BBE8C, 2);
    }
    frameOffset = (u16)effect->AnimationFrame;
    if (((u16)frameOffset - 0x1E) < 0x10U) {
        frameOffset -= 0x1E;
        for (i = 0; i < 0x14; i++) {
            ((s16*)D_801BC6C4)[D_801BC6C0[frameOffset * 20 + i]] = 1;
        }
    }
    if (effect->AnimationFrame >= 0x1E) {
        func_801B2F80();
    }
    frame = (u16)effect->AnimationFrame + 1;
    effect->AnimationFrame = frame;
    if (frame == 0x5A) {
        effect->StartFrame = -1;
    }
}

void func_801B4C4C(void) {
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 1) {
        D_80163C74 = func_800C4FC8(0xFF, 0xFF, 0xFF);
    } else {
        BattleSetBillboardMatrix(&effect->Pos, 0x7F00, 0);
        D_801BB980.model = *D_801BB990[effect->AnimationFrame];
        D_801BB980.color = (effect->AnimationFrame == 4) << 12;
        D_80163C74 = func_800D29D4(&D_801BB980, &g_cDb->unk4080[1], 3, D_80163C74);
    }
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 6) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4D54(void) {
    Choco0Data* effect;
    s16* color;
    s16 angle;
    s16 frame;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = rsin(effect->AnimationFrame << 7) * 3;
    BattleSetBillboardMatrix(&effect->Pos, angle, -1000);
    color = &D_801BB9B2;
    desc = (ModelRenderDesc*)((s32)color - 0xA);
    desc->model = D_801BBE88;
    desc->color = 0;
    D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B4E28(void) {
    VECTOR vec;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    vec.vx = (rsin(effect->AnimationFrame << 7) << 12) >> 12;
    vec.vy = (rcos(effect->AnimationFrame << 7) << 5) >> 12;
    vec.vz = 0;
    func_801B0464(&effect->Pos, D_801BB9C8, &vec, -1000);
    D_801BB9B8.color = 0;
    D_801BB9B8.model = D_801BBE30;
    D_80163C74 = func_800D29D4(&D_801BB9B8, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        s16 frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801BB9D0;
extern s32* D_801BBE70;
extern s32* D_801BBE74;

void func_801B4F20(void) {
    MATRIX matrix;
    s32 unused[7];
    VECTOR scale;
    SVECTOR rotation;
    Lasboss3Effect* effect;
    ModelRenderDesc* descriptor;
    void* nextBuffer;
    s16 frame;

    effect = (Lasboss3Effect*)&g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = effect->AnimationFrame * 32;
    rotation.vy = effect->AnimationFrame * 0x10;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    descriptor = &D_801BB9D0;
    descriptor->flags = 0;
    descriptor->color = 0x80;
    descriptor->model = D_801BBE6C;
    nextBuffer = func_800D29D4(descriptor, &g_cDb->unk70[0x20], 0xC, D_80163C74);
    rotation.vx = effect->AnimationFrame * 32;
    rotation.vy = -(effect->AnimationFrame * 32);
    rotation.vz = 0;
    D_80163C74 = nextBuffer;
    RotMatrixYXZ(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->Scale;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    descriptor->flags = 8;
    descriptor->color = 0x80;
    descriptor->model = D_801BBE6C;
    nextBuffer = func_800D29D4(descriptor, &g_cDb->draw.dr_env.code[0xC], 0xC, D_80163C74);
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->AnimationFrame * 0x10;
    D_80163C74 = nextBuffer;
    func_801B0338(&effect->Pos, &rotation, (effect->Scale * 0xF800) >> 16, 0);
    descriptor->color = 0x40;
    descriptor->model = D_801BBE70;
    nextBuffer = func_800D29D4(descriptor, g_cDb->unk70, 0xC, D_80163C74);
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = -(effect->AnimationFrame * 0x10);
    D_80163C74 = nextBuffer;
    func_801B0338(&effect->Pos, &rotation, (effect->Scale * 0xF800) >> 16, 0);
    descriptor->color = 0x40;
    descriptor->model = D_801BBE74;
    D_80163C74 = func_800D29D4(descriptor, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x18) {
            effect->Scale = (u16)effect->Scale + 0x12;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x16C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5270(void) {
    MATRIX matrix;
    // Preserve the original unused rotation work area.
    SVECTOR unusedRotation;
    VECTOR scale;
    Choco0Data* effect;
    ModelRenderDesc* descriptor;
    s32* flags;
    SVECTOR* vertices;
    SVECTOR* current;
    SVECTOR* next;
    SVECTOR* output;
    SVECTOR* first;
    SVECTOR* second;
    s16 frame;
    s16 keyframe;
    s16 fraction;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801BBA14, &matrix);
    scale.vx = scale.vy = scale.vz = 0x4000;
    RotMatrixYXZ(&D_801BBA14, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    flags = &D_801BB9E0.flags;
    *flags = 0;
    D_801BB9E0.model = D_801BBE44;
    D_801BB9E0.color = ((rsin(effect->AnimationFrame * 46) * 128) >> 12) + 127;
    descriptor = &D_801BB9E0;
    D_80163C74 = func_800D29D4(descriptor, g_cDb->unk70, 12, D_80163C74);
    RotMatrixYXZ(&D_801BBA1C, &matrix);
    scale.vx = scale.vy = scale.vz = 0x3C00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    descriptor->flags = 0x88;
    D_801BB9E0.color = 0;
    D_801BB9E0.model = D_801BBE48;
    D_80163C74 = func_800D29D4(descriptor, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = ++effect->AnimationFrame;
        if (frame == 20) {
            effect->StartFrame = -1;
        } else {
            keyframe = frame / 3;
            current = D_801BB9F4[keyframe][0];
            vertices = (SVECTOR*)(D_801BBE44 + 1);
            if (frame == 21) {
                for (i = 0; i < 624; i++) {
                    first = current + i;
                    output = vertices + i;
                    output->vx = first->vx;
                    output->vy = first->vy;
                    output->vz = first->vz;
                }
            } else {
                fraction = D_801BB9F0 = frame % 3;
                next = D_801BB9F4[effect->AnimationFrame / 3 + 1][0];
                for (i = 0; i < 624; i++) {
                    first = current + i;
                    second = next + i;
                    output = vertices + i;
                    output->vx = first->vx + ((second->vx - first->vx) * fraction) / 3;
                    output->vy = first->vy + ((second->vy - first->vy) * fraction) / 3;
                    output->vz = first->vz + ((second->vz - first->vz) * fraction) / 3;
                }
            }
        }
    }
}

void func_801B567C(void) {
    SVECTOR translatedPosition;
    MATRIX matrix;
    MATRIX* transform;
    s32 flag;
    Choco0Data* effect;
    LasbossTextureFrame* frame;
    s16 i;
    s16 nextFrame;
    u8 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransSV(&D_801BBA4C, &translatedPosition, &flag);
    i = 1;
    transform = &matrix;
    do {
        RotMatrix(&D_801BBA54, transform);
        ScaleMatrix(transform, &D_801BBA5C);
        matrix.t[0] = translatedPosition.vx + (effect->Pos.vx * i) / 6;
        matrix.t[1] = translatedPosition.vy + (effect->Pos.vy * i) / 6;
        matrix.t[2] = translatedPosition.vz + (effect->Pos.vz * i) / 6;
        SetRotMatrix(transform);
        SetTransMatrix(transform);
        D_801BBA24.frames = D_801BBEC4;
        frame = &D_801BBA30[i];
        D_801BBA24.frameIndex = (frame->frameIndex - 1) | 0x8000;
        D_801BBA24.clutBias = (frame->frameIndex - 1) << 6;
        brightness = (u16)rcos(effect->AnimationFrame * 34) >> 5;
        D_801BBA24.color.b = brightness;
        D_801BBA24.color.g = brightness;
        D_801BBA24.color.r = brightness;
        D_80163C74 = func_800D4D90(&D_801BBA24, (u32**)&g_cDb->unk4080[1], 3, D_80163C74);
    } while (++i < 7);
    if (D_80062D98 == 0) {
        effect->u.velocity.vx -= effect->u.velocity.vx / 6;
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        effect->u.velocity.vy -= effect->u.velocity.vy / 6;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->u.velocity.vx;
        effect->u.velocity.vz -= effect->u.velocity.vz / 6;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B5978(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s32 unused[8];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixZYX(&D_801BBA8C, &matrix);
    ScaleMatrix(&matrix, &D_801BBA7C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBA6C.model = D_801BBE38;
    D_80163C74 = func_800D29D4(&D_801BBA6C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x5A) {
            effect->Pos.vx = -0xC8;
            effect->Pos.vy = 0x384;
            effect->Pos.vz = 0x3E80;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x76) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B5A9C(void) {
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale.vx = scale.vy = scale.vz = (s16)effect->unk18;
    RotMatrixYXZ(&D_801BBAA4, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBA94.model = *D_801BBAAC[effect->unk16];
    D_80163C74 = func_800D29D4(&D_801BBA94, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x76) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5BB8(void) {
    Choco0Data* effect;
    MATRIX* matrix;
    SpriteRenderDesc* desc;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(&effect->Pos, (s16)effect->unk18, 0);
    if (effect->unk16 == 0) {
        matrix->t[2] = 0x4E20;
        SetTransMatrix(matrix);
    }
    desc = (SpriteRenderDesc*)((u8*)&D_801BBAC8 - 0x14);
    desc->frames = *D_801BBAC0[effect->unk16];
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x76) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5C98(void) {
    MATRIX rotation;
    MATRIX unused;
    VECTOR scale;
    s32 flag;
    Choco0Data* effect;
    ModelRenderDesc* desc;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)rotation.t, &flag);
    RotMatrixYXZ(&D_801BBAD8, &rotation);
    scale.vx = scale.vy = scale.vz = ((rsin(effect->AnimationFrame * 51) * (s16)effect->unk18) >> 12);
    ScaleMatrix(&rotation, &scale);
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    desc = &D_801BBAC8;
    desc->model = D_801BBE30;
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(desc, &g_cDb->unk4080[1], 3, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5DE8(void) {
    MATRIX rotation;
    MATRIX unused;
    VECTOR scale;
    s32 flag;
    s32 brightness;
    Choco0Data* effect;
    s16* colorSlot;
    ModelRenderDesc* desc;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)rotation.t, &flag);
    RotMatrixYXZ(&D_801BBAF0, &rotation);
    scale.vx = scale.vy = scale.vz = (rsin(effect->AnimationFrame * 34) * (s16)effect->unk18) >> 12;
    ScaleMatrix(&rotation, &scale);
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    brightness = rsin(effect->AnimationFrame * 34);
    colorSlot = &D_801BBAEA;
    desc = (ModelRenderDesc*)((u8*)colorSlot - 10);
    desc->model = D_801BBE30;
    *colorSlot = brightness;
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)colorSlot - 10), &g_cDb->unk4080[1], 3, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B5F54(void) {
    MATRIX matrix;
    MATRIX unused;
    Choco0Data* effect;
    ModelRenderDesc* desc;
    s16* colorSlot;
    s16 frame;
    s16 angle;
    s32 flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    RotMatrixZYX(&effect->u.velocity, &matrix);
    D_801BBB08.vx = (rsin(effect->AnimationFrame * 45) * (s16)effect->unk18) >> 12;
    ScaleMatrix(&matrix, &D_801BBB08);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    angle = rsin(effect->AnimationFrame * 22);
    colorSlot = &D_801BBB02;
    *colorSlot = angle;
    desc = (ModelRenderDesc*)((u8*)colorSlot - 10);
    desc->model = D_801BBE34;
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(desc, &g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x2D) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801BBB18;
extern SVECTOR D_801BBB28;
extern s16 D_801BBB30;
extern s32* D_801BBE24;
extern SVECTOR* D_801BBE28;
extern SVECTOR* D_801BBE2C;

void func_801B60C4(void) {
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;
    s32 frame;
    s16 transition;
    s16 blendFactor;
    s16 nextFrame;
    s16 index;
    s32 intensity;
    s32 step;
    SVECTOR* startPoint;
    SVECTOR* endPoint;
    SVECTOR* outputPoint;
    SVECTOR* startArray;
    SVECTOR* endArray;
    SVECTOR* outputArray;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 0x47) {
        frame = 0x46;
    }
    intensity = (frame << 14) / 70;
    scale.vx = intensity;
    scale.vy = intensity;
    scale.vz = intensity;
    transition = effect->AnimationFrame - 0x46;
    if (transition > 0) {
        scale.vx += transition << 7;
        scale.vy = scale.vx;
        scale.vz = scale.vx;
    }
    RotMatrixZYX(&D_801BBB28, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    frame = effect->AnimationFrame;
    if (frame >= 0x55) {
        D_801BBB18.color = ((frame - 0x55) * 0x7F) / 54 + 0x80;
    }
    D_801BBB18.model = D_801BBE24;
    D_80163C74 = func_800D29D4(&D_801BBB18, (u32**)g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x46) {
            step = (0x100 - D_801BBB30) / 2;
            if ((step << 16) > 0) {
                blendFactor = step + D_801BBB30;
                D_801BBB30 = blendFactor;
                startArray = D_801BBE28;
                endArray = D_801BBE2C;
                outputArray = (SVECTOR*)((u8*)D_801BBE24 + 4);
                for (index = 0; index < 0x438; index++) {
                    startPoint = &startArray[index];
                    endPoint = &endArray[index];
                    outputPoint = &outputArray[index];
                    outputPoint->vx = startPoint->vx + (((s32)(endPoint->vx - startPoint->vx) * blendFactor) >> 8);
                    outputPoint->vy = startPoint->vy + (((s32)(endPoint->vy - startPoint->vy) * blendFactor) >> 8);
                    outputPoint->vz = startPoint->vz + (((s32)(endPoint->vz - startPoint->vz) * blendFactor) >> 8);
                }
            }
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x8B) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801BBB34;
extern s32* D_801BBE20;
extern s16* D_801BBD44;

void func_801B637C(void) {
    Choco0Data* effect;
    s32 unused[2];
    s32 scale;
    s32 diff;
    s16 value;
    s32 result;
    s16* timer;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, *(s16*)&effect->unk18, -500);
    D_801BBB34.model = D_801BBE20;
    D_801BBB34.color = 0;
    SetFarColor(0, 0, 0);
    D_80163C74 = func_800D29D4(&D_801BBB34, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        scale = *(s16*)&effect->unk18;
        value = scale;
        diff = 0x1000 - scale;
        result = value + diff / 4;
        timer = D_801BBD44;
        *(s16*)&effect->unk18 = result;
        if (*timer == 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B6470(Choco0Data* arg) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&arg->u.velocity, &matrix);
    ScaleMatrix(&matrix, &D_801BBB44);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBB54.model = *D_801BBB64[effect->unk16];
    D_80163C74 = func_800D29D4(&D_801BBB54, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == ((s16*)&effect->unk18)[1]) {
            arg = &g_BattleEffectSlots[BattleEffectRegister(func_801B637C)];
            arg->Pos.vx = effect->Pos.vx;
            arg->Pos.vy = effect->Pos.vy;
            arg->Pos.vz = effect->Pos.vz;
            ((s16*)&arg->unk18)[0] = 0;
            ((s16*)&arg->unk18)[1] = 0;
            effect->StartFrame = -1;
        }
    }
}

static void func_801B65C4(void) {
    MATRIX matrix;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixZYX(&D_801BBB90, &matrix);
    ScaleMatrix(&matrix, &D_801BBB70);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBB80.model = D_801BBE10;
    D_80163C74 = func_800D29D4(&D_801BBB80, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x5F) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B66C4(void) {
    MATRIX matrix;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixZYX(&D_801BBBB8, &matrix);
    ScaleMatrix(&matrix, &D_801BBB98);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBBA8.model = D_801BBE0C;
    D_80163C74 = func_800D29D4(&D_801BBBA8, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x5F) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B67C4(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixZYX(&D_801BBBE0, &matrix);
    ScaleMatrix(&matrix, &D_801BBBC0);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBBD0.model = D_801BBE0C;
    D_80163C74 = func_800D29D4(&D_801BBBD0, g_cDb->unk70, 12, D_80163C74);
    D_801BBBD0.model = D_801BBE08;
    D_80163C74 = func_800D29D4(&D_801BBBD0, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x30) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801BBBF4;
extern VECTOR D_801BBBFC;
extern SpriteRenderDesc D_801BBBE8;

void func_801B6900(void) {
    MATRIX matrix;
    Choco0Data* effect;
    CVECTOR* color;
    s16 brightness;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BBBF4, &matrix);
    ScaleMatrix(&matrix, &D_801BBBFC);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    brightness = (rsin(effect->AnimationFrame * 68) << 9) >> 12;
    if (brightness > 128) {
        brightness = 128;
    }
    color = &D_801BBBE8.color;
    color->r = color->g = color->b = brightness;
    D_801BBBE8.frameIndex = effect->unk16;
    D_80163C74 = func_800D4D90(&D_801BBBE8, &g_cDb->unk4080[1], 3, D_80163C74);
    if (D_80062D98 == 0) {
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B6A48(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s16 frame;
    s16 frameOffset;
    s16 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801BBC2C, &matrix);
    ScaleMatrix(&matrix, &D_801BBC0C);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    {
        ModelRenderDesc* desc;

        desc = &D_801BBC1C;
        desc->model = D_801BBE04;
        if (effect->AnimationFrame < 0x33) {
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            D_80163C74 = func_800D29D4(desc, g_cDb->unk70, 12, D_80163C74);
        } else {
            D_80163C74 =
                func_801B0C18(desc, g_cDb->unk70, 12, D_80163C74, (s32)D_801BC6B8, (s32)D_801BC6C4, (s32)&matrix);
        }
    }
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame == 0x32) {
        func_801B2E4C(D_801BBE04, 2);
    }
    if ((u16)effect->AnimationFrame == 0x32) {
        s16* indices;
        s16* flags;

        indices = D_801BC6C0;
        frameOffset = (u16)effect->AnimationFrame;
        flags = (s16*)D_801BC6C4;
        frameOffset -= 0x32;
        for (i = 0; i < 0x140; i++) {
            flags[indices[frameOffset * 320 + i]] = 1;
        }
    }
    if (effect->AnimationFrame >= 0x32) {
        func_801B2F80();
    }
    frame = (u16)effect->AnimationFrame + 1;
    effect->AnimationFrame = frame;
    if (frame == 0x53) {
        effect->StartFrame = -1;
    }
}

MATRIX* MulMatrix0(MATRIX* first, MATRIX* second, MATRIX* result);
extern ModelRenderDesc D_801BBC34;
extern s16 D_801BBC48;
extern s32* D_801BBE00;

void func_801B6C6C(void) {
    MATRIX matrix;
    MATRIX direction;
    VECTOR scale;
    Lasboss3MotionData* effect;
    s16* rotationAngle;
    s32 angle;
    s16 frame;

    effect = (Lasboss3MotionData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->u.Velocity, &direction);
    rotationAngle = &D_801BBC48;
    *rotationAngle = effect->AnimationFrame * 32;
    RotMatrixYXZ((SVECTOR*)(rotationAngle - 2), &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = ((D_801BC6E0.vx - D_801BC6D0.vx) * effect->AnimationFrame) / effect->Duration + D_801BC6D0.vx;
    scale.vy = ((D_801BC6E0.vy - D_801BC6D0.vy) * effect->AnimationFrame) / effect->Duration + D_801BC6D0.vy;
    scale.vz = ((D_801BC6E0.vz - D_801BC6D0.vz) * effect->AnimationFrame) / effect->Duration + D_801BC6D0.vz;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = (s16)effect->Pos.vx;
    matrix.t[1] = (s16)effect->Pos.vy;
    matrix.t[2] = (s16)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBC34.model = D_801BBE00;
    D_80163C74 = func_800D29D4(&D_801BBC34, g_cDb->unk70, 0xC, D_80163C74);
    angle = effect->AnimationFrame;
    *rotationAngle = (-angle) << 5;
    RotMatrixYXZ((SVECTOR*)(rotationAngle - 2), &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx -= scale.vx / 3;
    scale.vy -= scale.vy / 3;
    scale.vz -= scale.vz / 3;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = (s16)effect->Pos.vx;
    matrix.t[1] = (s16)effect->Pos.vy;
    matrix.t[2] = (s16)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801BBC34.model = D_801BBE00;
    D_80163C74 = func_800D29D4(&D_801BBC34, g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.Velocity.vx;
        effect->Pos.vy += effect->u.Velocity.vy;
        effect->Pos.vz += effect->u.Velocity.vz;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == effect->Duration) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7028(void) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR scale;
    Choco0Data* effect;
    s32 frame;
    s32 scaleValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 0x5B) {
        frame = 0x5A;
    }
    scaleValue = ((frame * 3) << 13) / 90;
    scale.vx = scaleValue;
    scale.vy = scaleValue;
    scale.vz = scaleValue;
    RotMatrixYXZ(&effect->u.velocity, &matrix);
    RotMatrixYXZ(&D_801BBC5C, &rotation);
    MulMatrix2(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &rotation);
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    D_801BBC4C.model = D_801BBDFC;
    D_80163C74 = func_800D29D4(&D_801BBC4C, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 != 0) {
        return;
    }
    // Target-preserving self-stores.
    effect->u.velocity.vx += 0;
    effect->u.velocity.vy -= 8;
    effect->u.velocity.vz += 0;
    D_801BBC5C.vx -= 3;
    D_801BBC5C.vy += 0;
    D_801BBC5C.vz += 2;
    effect->AnimationFrame++;
    if (effect->AnimationFrame == 0x87) {
        effect->StartFrame = -1;
    }
}

extern SVECTOR D_801BBC70;
extern VECTOR D_801BBC78;
extern s32 D_801BBC64;
extern SpriteAnim* D_801BBEA8;
extern u8 D_801BBC68;
extern u8 D_801BBC69;
extern u8 D_801BBC6A;

void func_801B71EC(void) {
    MATRIX matrix;
    Choco0Data* effect;
    s32 x;
    s16 value;
    u8 byte;
    s16 y;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801BBC70, &matrix);
    ScaleMatrix(&matrix, &D_801BBC78);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    x = (rsin(effect->AnimationFrame * 34) << 7) >> 12;
    value = x;
    if ((s16)x > 0x80) {
        value = 0x80;
    }
    byte = value;
    D_801BBC6A = byte;
    D_801BBC69 = byte;
    D_801BBC68 = byte;
    ((SpriteRenderDesc*)&D_801BBC64)->frames = D_801BBEA8;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)&D_801BBC64, g_cDb->unk4070, 1, D_80163C74);
    if (D_80062D98 == 0) {
        y = (u16)effect->Pos.vy - 0x14;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        effect->Pos.vy = y;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7340(void) {
    MATRIX unusedMatrix;
    MATRIX matrix;
    long projection;
    long flag;
    long depth;
    Choco0Data* effect;
    POLY_FT4* quad;
    u16 tpage;
    u16 clut;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    tpage = GetTPage(0, 1, 0x2C0, 0x100);
    clut = GetClut(0x80, 0x1FE);
    RotMatrix(&D_801BBC88, &matrix);
    MulMatrix0(&g_BattleWorldView.m, &matrix, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    quad = D_80163C74;
    gte_ldv0(&effect->Pos);
    gte_rtps();
    gte_stsxy(&quad->x0);
    gte_stdp(&projection);
    gte_stflg(&flag);
    gte_stszotz(&depth);
    if (depth > 0 && !(flag & 0x60000)) {
        *(u32*)&quad->r0 = 0x2E808080;
        quad->tag = 0x09000000;
        PSYZ_TAG_WORD(quad, 0x09000000);
        quad->clut = clut + (effect->unk16 << 6);
        quad->tpage = tpage;
        quad->u0 = quad->u2 = 0;
        quad->u1 = quad->u3 = (u8)D_801BBC94[effect->unk16];
        quad->v0 = quad->v1 = (u8)D_801BBC90[effect->unk16];
        quad->v2 = quad->v3 = (u8)D_801BBC90[effect->unk16] + (u8)D_801BBC94[effect->unk16];
        quad->x2 = quad->x0;
        quad->x1 = quad->x3 = (u16)quad->x0 + D_801BBC94[effect->unk16];
        quad->y1 = quad->y0;
        quad->y2 = quad->y3 = (u16)quad->y0 + D_801BBC94[effect->unk16];
        addPrim(&g_cDb->unk4070[depth >> 13], quad);
        D_80163C74 = quad + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (D_801BBD74 == 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7610(void) {
    MATRIX matrix;
    SVECTOR rot;
    SVECTOR offset;
    s16 i;

    i = 0;
    do {
        s32 random5;
        s32 random3;

        offset.vx = 0;
        offset.vy = 0;
        offset.vz = rand() % 20000 + 10000;
        rot.vx = rand() % 4096;
        rot.vy = rand() % 4096;
        rot.vz = 0;
        RotMatrix(&rot, &matrix);
        ApplyMatrixSV(&matrix, &offset, &D_801BBEE8[i]);
        random5 = rand();
        random3 = rand();
        D_801BC528[i] = (random5 % 5) + ((random3 % 3) << 4);
    } while (++i < 200);
}

void func_801B7798(void) {
    SVECTOR rotation;
    // Preserve the original unused transform work area on the stack.
    MATRIX unusedMatrix;
    SVECTOR unusedVector;
    MATRIX matrix;
    long projection;
    long flag;
    long depth;
    Choco0Data* effect;
    POLY_FT4* quad;
    s16 turn;
    s16 i;
    u16 tpage;
    u16 clut;
    s32 x;
    s32 y;
    s32 u;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    tpage = GetTPage(0, 1, 0x2C0, 0x100);
    clut = GetClut(0x80, 0x1E1);
    for (turn = 0; turn < 4; turn++) {
        rotation.vx = 0;
        rotation.vy = turn * 1024;
        rotation.vz = 0;
        RotMatrix(&rotation, &matrix);
        MulMatrix0(&g_BattleWorldView.m, &matrix, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        for (i = 0; i < 200; i++) {
            quad = D_80163C74;
            gte_ldv0(&D_801BBEE8[i]);
            gte_rtps();
            gte_stsxy(&quad->x0);
            gte_stdp(&projection);
            gte_stflg(&flag);
            gte_stszotz(&depth);
            if (depth > 0 && !(flag & 0x60000)) {
                *(u32*)&quad->r0 = 0x2E808080;
                quad->tag = 0x09000000;
                PSYZ_TAG_WORD(quad, 0x09000000);
                quad->clut = clut + ((D_801BC528[i] & 0xF0) << 2);
                x = (u16)quad->x0;
                y = (u16)quad->y0;
                quad->tpage = tpage;
                u = (D_801BC528[i] & 0xF) << 4;
                quad->v0 = quad->v1 = 0;
                quad->v2 = quad->v3 = 0x10;
                quad->u0 = quad->u2 = u;
                quad->u1 = quad->u3 = u + 0x10;
                quad->x0 = quad->x2 = x - 8;
                quad->x1 = quad->x3 = x + 8;
                quad->y0 = quad->y1 = y - 8;
                quad->y2 = quad->y3 = y + 8;
                D_80163C74 = quad + 1;
                addPrim(&g_cDb->unk4070[depth >> 13], quad);
            }
        }
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (D_801BBD74 == 0) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B7A94(void) {
    MATRIX matrix;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801BBCB8, &matrix);
    ScaleMatrix(&matrix, &D_801BBC98);
    MulMatrix0(&g_BattleWorldView.m, &matrix, &matrix);
    matrix.t[1] = 0;
    matrix.t[0] = 0;
    matrix.t[2] = 2000;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_80163C74 = func_800D29D4(&D_801BBCA8, g_cDb->unk4070, 1, D_80163C74);
    if (D_80062D98 == 0) {
        if (D_801BBD74 == 0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7B74(void) {
    s16 n;
    s16 i;
    s16* counts;
    s16* dst;
    s16* src;

    n = (s16)D_801BC6CC;
    for (i = 0; i < n && (counts = (s16*)D_801BC6C4, dst = (s16*)D_801BC6B8, src = (s16*)D_801BC6BC, 1); i++) {
        if (counts[i] > 0) {
            dst[i * 4 + 2] += src[i * 4 + 2];
            counts[i]++;
        }
    }
}

void func_801B7C18(BattleModelSub* modelSub) {
    s32 flag;

    *(void**)0x1F800020 = modelSub->parentMatrix;
    *(MATRIX*)0x1F800024 = **(MATRIX**)0x1F800020;
    MulMatrix2((MATRIX*)0x1F800024, &modelSub->m);
    SetRotMatrix((MATRIX*)0x1F800024);
    SetTransMatrix((MATRIX*)0x1F800024);
    RotTrans(&modelSub->trans, (VECTOR*)modelSub->m.t, &flag);
    SetRotMatrix(&modelSub->m);
    SetTransMatrix(&modelSub->m);
}

void func_801B7CD8(s32 arg0, u_long** arg1, s32 arg2, s32 arg3, s32 arg4) {
    ModelRenderDesc* desc;
    s32 offset;
    u8 semiTrans;
    s32 unused[10];

    desc = (ModelRenderDesc*)0x1F800320;
    offset = D_801590E8[arg0];
    arg3 |= MODEL_PRIM_PACKET_BITS | MODEL_DEPTH_CUE;
    desc->tpage = 0x20;
    desc->clut = 0;
    desc->uvOffset = 0;
    desc->model = (s32*)((offset & 0x7FFFFFFF) + (s32)D_801590E4);
    semiTrans = offset < 0;
    desc->flags = (semiTrans << 3) | arg3;
    desc->color = D_800F5B74;
    D_80163C74 = func_801B057C(desc, arg1, arg2, D_80163C74, (s32)D_801BC6B8, (s32)D_801BC6C4, arg4);
}

extern u16 D_800F81B0;
extern s16 D_800F81B6;
extern u16 D_800F81E4;
extern s16 D_800F81EA;
extern u16 D_800F8218;
extern s16 D_800F821E;

void func_801B7DA0(void) {
    Choco0Data* effect;
    u8* scratch;
    s32 modelAngle;
    BattleModelSub* firstSub;
    BattleModelSub* secondSub;
    SVECTOR* finalRotation;
    s16* animationIndices;
    s16* workValues;
    s16 frame;
    s16 nextFrame;
    s32 unused[8];

    scratch = (u8*)&D_800F81B0;
    modelAngle = -0x9C4;
    firstSub = (BattleModelSub*)(scratch - 0x24);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_800F81B6 = modelAngle;
    *(u16*)scratch += 8;
    RotMatrixYXZ(&firstSub->rot, &firstSub->m);
    func_801B7C18(firstSub);
    func_801B7CD8(6, (u32**)g_cDb->unk4070, 0, 0, (s32)firstSub);

    secondSub = (BattleModelSub*)(scratch + 0x10);
    D_800F81EA = modelAngle;
    D_800F81E4 += 6;
    RotMatrixYXZ(&secondSub->rot, &secondSub->m);
    func_801B7C18(secondSub);
    func_801B7CD8(7, (u32**)g_cDb->unk4070, 0, 0, (s32)secondSub);

    finalRotation = (SVECTOR*)(scratch + 0x64);
    scratch += 0x44;
    D_800F821E = modelAngle;
    D_800F8218 += 4;
    RotMatrixYXZ(finalRotation, (MATRIX*)scratch);
    func_801B7C18((BattleModelSub*)scratch);
    func_801B7CD8(8, (u32**)g_cDb->unk4070, 0, 0, (s32)scratch);

    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x28) {
            animationIndices = D_801BC6C0;
            workValues = (s16*)D_801BC6BC;
            workValues[animationIndices[frame * 2] * 4 + 2] = ~frame * 0x1E;
            ((s16*)D_801BC6C4)[animationIndices[effect->AnimationFrame * 2]] = 1;
            frame = effect->AnimationFrame;
            workValues[animationIndices[frame * 2 + 1] * 4 + 2] = ~frame * 0x1E;
            ((s16*)D_801BC6C4)[animationIndices[effect->AnimationFrame * 2 + 1]] = 1;
        }
        func_801B7B74();
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B7FF4(void) {
    SVECTOR position;
    SVECTOR rotation;
    MATRIX matrix;
    Choco0Data* effect;
    Lasboss3MotionData* child;
    s16* event;
    s32 animationFrame;
    s16 frame;
    s16 transition;
    u16 sprayFrame;
    s16 i;
    s32 random;
    s16* savedPositions;
    s16 pointIndex;
    s32 shakeFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        animationFrame = (u16)effect->AnimationFrame;
        frame = animationFrame - 1;
        if (frame < 0x14) {
            if (frame == 1) {
                BattleAkaoCommand(0x28, 0x40, 0x29);
            }
            if (frame == 0) {
                D_801BC6C0 = (s16*)D_801F9F08;
                D_801BC6C4 = (s16*)(D_801F9F08 + 0x400);
                D_801BC6B8 = (s16*)(D_801F9F08 + 0x800);
                D_801BC6BC = D_801F9F08 + 0x1800;
                g_BattleModels[D_801BBD70].animControlFlags |= 2;
                event = BattleEventQueuePush(7);
                event[8] = 0x1D;
                ((s32**)event)[3] = D_801BC700;
            }
            if (frame == 1) {
                position.vx = 0;
                position.vy = 0;
                position.vz = -0x7D00;
                func_801B2DCC((s32*)((D_801590E8[6] & 0x7FFFFFFF) + (s32)(D_801590E8 - 1)), (u16*)&position);
            }
            if (frame == 0xA) {
                func_800C610C();
                D_801BBD80 = (u_long*)((s32)D_801BC700 + D_801BC700[0]);
                D_801BBD8C = (u_long*)((s32)D_801BC700 + D_801BC700[1]);
                D_801BBD94 = (u_long*)((s32)D_801BC700 + D_801BC700[2]);
                D_801BBD90 = (u_long*)((s32)D_801BC700 + D_801BC700[3]);
                BattleSetLoadTimToVram(D_801BBD80, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBD8C, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBD94, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBD90, 0, 0, 0);
                event = BattleEventQueuePush(7);
                event[8] = 0x1E;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x13) {
                func_800C610C();
                D_801BBD98 = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDFC = (s32*)((s32)D_801BC704 + D_801BC704[1]);
                D_801BBE00 = (s32*)((s32)D_801BC704 + D_801BC704[2]);
                D_801BBD7C = (u_long*)((s32)D_801BC704 + D_801BC704[3]);
                D_801BBD84 = (u_long*)((s32)D_801BC704 + D_801BC704[4]);
                D_801BBD88 = (u_long*)((s32)D_801BC704 + D_801BC704[5]);
                D_801BBEA8 = (SpriteAnim*)((s32)D_801BC704 + D_801BC704[6]);
                D_801BBEAC = (SpriteAnim*)((s32)D_801BC704 + D_801BC704[7]);
                D_801BBEB0 = (void*)((s32)D_801BC704 + D_801BC704[8]);
                D_801BBEB4 = (SpriteAnim*)((s32)D_801BC704 + D_801BC704[9]);
                D_801BBEB8 = (void*)((s32)D_801BC704 + D_801BC704[10]);
                BattleSetLoadTimToVram(D_801BBD98, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBD7C, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBD84, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBD88, 0, 0, 0);
                D_800F8380 |= 7;
            }
        } else if ((frame = animationFrame - 0x15) < 0x3C) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x1F7);
                BattleAkaoCommand(0x29, 0x40, 0x2A4);
                BattleEffectRegister(func_801B7DA0);
                func_801B7610();
                BattleEffectRegister(func_801B7798);
                D_801BBD74 = 1;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7A94)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7340)];
                child->Pos.vx = 0xBB8;
                child->Pos.vy = 0;
                child->Pos.vz = 0xBB8;
                child->unk16 = 0;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7340)];
                child->Pos.vx = -0x7D0;
                child->Pos.vy = 0;
                child->Pos.vz = -0x7D0;
                child->unk16 = 1;
            }
        } else if ((frame = animationFrame - 0x51) < 0x14) {
            if (frame == 0x13) {
                for (i = 0; i < 10; i++) {
                    g_BattleModels[i].specialFlags |= 2;
                }
            }
        } else if ((frame = animationFrame - 0x65) < 0x3C) {
            if (frame == 0xA) {
                BattleAkaoCommand(0x28, 0x40, 0x2D4);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B71EC)];
                child->Pos.vy = 0x190;
                child->Pos.vx = 0;
                child->Pos.vz = 0xFA0;
            }
        } else if ((frame = animationFrame - 0xA1) < 0x4B) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x2A8);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B3790)];
                child->unk16 = 0;
            }
            if (frame == 0x32) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B34C0)];
                child->unk16 = 0;
            }
        } else if ((frame = animationFrame - 0xEC) < 0x5A) {
            if (frame == 0) {
                BattleAkaoCommand(0x29, 0x40, 0x132);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B31C0)];
                child->Pos.vx = -0x2BC;
                child->Pos.vy = -0x190;
                child->Pos.vz = 0xFA0;
                child->unk16 = 0;
                child->Scale = 0x1E;
            }
            if (frame == 0x1E) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B31C0)];
                child->Pos.vy = 0x64;
                child->Pos.vz = 0xFA0;
                child->unk16 = 1;
                child->Pos.vx = 0;
                child->Scale = 0x1E;
            }
            if (frame == 0) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6C6C)];
                child->Pos.vy = -0x1388;
                child->Pos.vz = -0x2710;
                child->u.Velocity.vx = -1;
                child->u.Velocity.vy = 0x1B;
                child->u.Velocity.vz = -0x36;
                child->Pos.vx = 0;
                D_801BC6D0.vx = 0x1000;
                D_801BC6D0.vy = 0x1000;
                D_801BC6E0.vx = 0x1000;
                D_801BC6E0.vy = 0x1000;
                D_801BC6E0.vz = 0x1000;
                D_801BC6D0.vz = 0;
                child->Duration = 0x5A;
            }
        } else if ((frame = animationFrame - 0x146) < 0x87) {
            if (frame == 0) {
                BattleAkaoCommand(0x2A, 0x40, 0x28C);
            }
            if (frame == 0xF) {
                BattleAkaoCommand(0x28, 0x40, 0x132);
            }
            if (frame == 0x73) {
                BattleAkaoCommand(0x28, 0x40, 0x130);
            }
            if (frame == 0) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B7028)];
                child->Pos.vz = -0x4E20;
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->u.Velocity.vx = 0;
                child->u.Velocity.vy = 0;
                child->u.Velocity.vz = 0x800;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6C6C)];
                child->Pos.vx = -0x96;
                child->Pos.vy = -0x9F6;
                child->Pos.vz = -0x3A34;
                child->u.Velocity.vx = -1;
                child->u.Velocity.vy = 0x1B;
                child->u.Velocity.vz = -0x36;
                D_801BC6D0.vx = 0x1000;
                D_801BC6D0.vy = 0x1000;
                D_801BC6D0.vz = 0x1000;
                D_801BC6E0.vx = 0;
                D_801BC6E0.vy = 0;
                D_801BC6E0.vz = 0;
                child->Duration = 0x5A;
            }
            if (frame == 0x73) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2554)];
                child->unk16 = 0x3C;
            }
        } else if ((frame = animationFrame - 0x1CD) < 0x14) {
            if (frame == 0) {
                event = BattleEventQueuePush(7);
                event[8] = 0x1F;
                ((s32**)event)[3] = D_801BC700;
            }
            if (frame == 9) {
                func_800C610C();
                D_801BBE00 = (s32*)((s32)D_801BC700 + D_801BC700[0]);
                D_801BBE04 = (s32*)((s32)D_801BC700 + D_801BC700[1]);
                D_801BBE08 = (s32*)((s32)D_801BC700 + D_801BC700[2]);
                D_801BBE0C = (s32*)((s32)D_801BC700 + D_801BC700[3]);
                D_801BBE10 = (s32*)((s32)D_801BC700 + D_801BC700[4]);
                D_801BBE14 = (void*)((s32)D_801BC700 + D_801BC700[5]);
                D_801BBE18 = (void*)((s32)D_801BC700 + D_801BC700[6]);
                D_801BBE1C = (void*)((s32)D_801BC700 + D_801BC700[7]);
                D_801BBE20 = (s32*)((s32)D_801BC700 + D_801BC700[8]);
                D_801BBE24 = (s32*)((s32)D_801BC700 + D_801BC700[9]);
                D_801BBE28 = (SVECTOR*)((s32)D_801BC700 + D_801BC700[10]);
                D_801BBE2C = (SVECTOR*)((s32)D_801BC700 + D_801BC700[11]);
                D_801BBE34 = (s32*)((s32)D_801BC700 + D_801BC700[12]);
                D_801BBE30 = (s32*)((s32)D_801BC700 + D_801BC700[13]);
            }
            if (frame == 0xA) {
                event = BattleEventQueuePush(7);
                event[8] = 0x20;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x13) {
                func_800C610C();
                D_801BBD9C = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDA0 = (u_long*)((s32)D_801BC704 + D_801BC704[1]);
                BattleSetLoadTimToVram(D_801BBD9C, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDA0, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x1E1) < 0x55) {
            if (frame == 0) {
                BattleAkaoCommand(0x29, 0x40, 0x75);
            }
            if (frame == 0x1E) {
                BattleAkaoCommand(0x28, 0x40, 0x1B5);
            }
            if (frame == 0x32) {
                BattleAkaoCommand(0x28, 0x40, 0x291);
            }
            if (frame == 0) {
                D_801BC6C0 = (s16*)D_801D9F08;
                D_801BC6C4 = (s16*)(D_801D9F08 + 0x400);
                D_801BC6B8 = (s16*)(D_801D9F08 + 0x800);
                D_801BC6BC = D_801D9F08 + 0x1800;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6A48)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                position.vx = 0;
                position.vy = 0;
                position.vz = 0x2710;
                func_801B2DCC(D_801BBE04, (u16*)&position);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6C6C)];
                child->Pos.vz = 0x2EE0;
                child->u.Velocity.vz = -0xF0;
                child->Duration = 0x55;
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->u.Velocity.vx = 0;
                child->u.Velocity.vy = 0;
                D_801BC6D0.vx = 0x3F00;
                D_801BC6D0.vy = 0x3F00;
                D_801BC6D0.vz = 0x3F00;
                D_801BC6E0.vx = 0;
                D_801BC6E0.vy = 0;
                D_801BC6E0.vz = 0;
            }
            if (frame == 0x14) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6900)];
                child->Pos.vx = 0x1F4;
                child->Pos.vy = 0xC8;
                child->Pos.vz = 0xFA0;
                child->unk16 = 0;
            }
            if (frame == 0x32) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5DE8)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child->unk18 = 0x3000;
            }
            if (frame == 0x41) {
                event = BattleEventQueuePush(7);
                event[8] = 0x21;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x54) {
                func_800C610C();
                D_801BBDA4 = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDA8 = (u_long*)((s32)D_801BC704 + D_801BC704[1]);
                BattleSetLoadTimToVram(D_801BBDA4, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDA8, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x236) < 0x32) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x6F);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B67C4)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6900)];
                child->Pos.vx = 0x1F4;
                child->Pos.vy = 0xC8;
                child->Pos.vz = 0xFA0;
                child->unk16 = 1;
            }
            if (frame == 0x1E) {
                event = BattleEventQueuePush(7);
                event[8] = 0x22;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x31) {
                func_800C610C();
                D_801BBDAC = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDB0 = (u_long*)((s32)D_801BC704 + D_801BC704[1]);
                D_801BBDB4 = (u_long*)((s32)D_801BC704 + D_801BC704[2]);
                BattleSetLoadTimToVram(D_801BBDAC, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDB0, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x268) < 0x5F) {
            if (frame == 0x28) {
                BattleAkaoCommand(0x28, 0x40, 0x1B5);
            }
            if (frame == 0x46 || frame == 0x4B || frame == 0x50) {
                BattleAkaoCommand(0x28, 0x40, 0xFA);
            }
            if (frame == 0) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B66C4)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                rotation.vx = 0;
                rotation.vy = 0;
                rotation.vz = 0x100;
                RotMatrix(&rotation, &matrix);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B65C4)];
                position.vx = 0x7D0;
                position.vy = 0;
                position.vz = 0;
                ApplyMatrixSV(&matrix, &position, &position);
                child->Pos.vx = (s16)position.vx;
                child->Pos.vy = (s16)position.vy;

                child->Pos.vz = position.vz + 0x7D0;
                for (i = 0; i < 0x20; i++) {
                    child =
                        (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister((void (*)(void))func_801B6470)];
                    child->Pos.vx = i * 130 - 580;
                    child->Pos.vy = (rand() % 500) * 2 - 500;
                    child->Pos.vz = (rand() % 2500) * 2 + 1000;
                    child->u.Velocity.vx = rand() % 1024;
                    child->u.Velocity.vy = rand() % 1024;
                    child->u.Velocity.vz = rand() % 1024;
                    ApplyMatrixSV(&matrix, &child->Pos, &child->Pos);
                    random = rand();
                    child->Duration = ((i * 3) >> 1) + 45;
                    child->unk16 = random % 3;
                }
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6C6C)];

                child->Pos.vx = -0x406C;
                D_801BBD44 = &child->StartFrame;
                child->Pos.vy = 0;
                child->Pos.vz = -0x116D;
                ApplyMatrixSV(&matrix, &child->Pos, &child->Pos);

                child->u.Velocity.vx = 0x6400;
                child->u.Velocity.vy = 0;
                child->u.Velocity.vz = 0x3E80;
                ApplyMatrixSV(&matrix, &child->u.Velocity, &child->u.Velocity);
                child->Duration = 0x5F;
                child->u.Velocity.vx = (child->u.Velocity.vx - child->Pos.vx) / 95;
                child->u.Velocity.vy = (child->u.Velocity.vy - child->Pos.vy) / 95;
                child->u.Velocity.vz = (child->u.Velocity.vz - child->Pos.vz) / 95;
                D_801BC6D0.vx = 0x4F00;
                D_801BC6D0.vy = 0x4F00;
                D_801BC6D0.vz = 0x7E00;
                D_801BC6E0.vx = 0x4F00;
                D_801BC6E0.vy = 0x4F00;
                D_801BC6E0.vz = 0x7E00;
            }
            if (frame == 0x5E) {
                BattleSetLoadTimToVram(D_801BBDB4, 0, 0, 0);
            }
        } else if ((frame = (s16)(sprayFrame = animationFrame - 0x2C7)) < 0x8C) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x117);
                BattleAkaoCommand(0x29, 0x40, 0x73);
            }
            if (frame == 0x46) {
                BattleAkaoCommand(0x2A, 0x40, 0xA3);
            }
            if (frame == 0x64) {
                BattleAkaoCommand(0x28, 0x40, 0x82);
            }
            if (frame == 0) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B60C4)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6C6C)];
                child->Pos.vz = 0x61A8;
                child->u.Velocity.vz = -0x165;
                child->Duration = 0x64;
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->u.Velocity.vx = 0;
                child->u.Velocity.vy = 0;
                D_801BC6D0.vx = 0x1000;
                D_801BC6D0.vy = 0x1000;
                D_801BC6D0.vz = 0x2000;
                D_801BC6E0.vx = 0x1000;
                D_801BC6E0.vy = 0x1000;
                D_801BC6E0.vz = 0x2000;
            }
            if (frame == 5) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6900)];
                child->Pos.vx = 0x1F4;
                child->Pos.vy = 0xC8;
                child->Pos.vz = 0xFA0;
                child->unk16 = 2;
            }
            if ((u16)(sprayFrame - 0x64) < 0x1E) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5F54)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child->u.Velocity.vx = 0x200 - rand() % 1024;
                child->u.Velocity.vy = 0;
                child->u.Velocity.vz = rand() % 4096;
                child->unk18 = rand() % 7936 + 0x6000;
            }

            if (frame == 0x78) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5C98)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child->unk18 = 0x7F00;
            }
            if (frame == 0x8B) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B246C)];
                child->unk16 = 0x28;
            }
        } else if ((frame = animationFrame - 0x353) < 0x14) {
            if (frame == 0) {
                event = BattleEventQueuePush(7);
                event[8] = 0x23;
                ((s32**)event)[3] = D_801BC700;
            }
            if (frame == 0xA) {
                func_800C610C();
                D_801BBE00 = (s32*)((s32)D_801BC700 + D_801BC700[0]);
                D_801BBE38 = (s32*)((s32)D_801BC700 + D_801BC700[1]);
                D_801BBE3C = (void*)((s32)D_801BC700 + D_801BC700[2]);
                D_801BBE40 = (void*)((s32)D_801BC700 + D_801BC700[3]);
                D_801BBEBC = (void*)((s32)D_801BC700 + D_801BC700[4]);
                D_801BBEC0 = (void*)((s32)D_801BC700 + D_801BC700[5]);
                D_801BBEC4 = (SpriteAnim*)((s32)D_801BC700 + D_801BC700[6]);
                event = BattleEventQueuePush(7);
                event[8] = 0x24;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x13) {
                func_800C610C();
                D_801BBDB8 = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDBC = (u_long*)((s32)D_801BC704 + D_801BC704[1]);
                D_801BBDC0 = (u_long*)((s32)D_801BC704 + D_801BC704[2]);
                D_801BBDC4 = (u_long*)((s32)D_801BC704 + D_801BC704[3]);
                D_801BBDC8 = (u_long*)((s32)D_801BC704 + D_801BC704[4]);
                D_801BBDCC = (u_long*)((s32)D_801BC704 + D_801BC704[5]);
                BattleSetLoadTimToVram(D_801BBDB8, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDBC, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDC0, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDC4, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDC8, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDCC, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x367) < 0x78) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x23C);
            }
            if (frame == 0x5A) {
                BattleAkaoCommand(0x28, 0x40, 0x189);
            }
            if (frame == 0) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5BB8)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child->unk18 = 0x3000;
                child->unk16 = 0;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5BB8)];
                child->Pos.vx = 0x5DC;
                child->Pos.vy = 0x258;
                child->Pos.vz = 0x7D0;
                child->unk18 = 0x2000;
                child->unk16 = 1;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5A9C)];
                child->Pos.vx = -0x708;
                child->Pos.vy = 0;
                child->Pos.vz = 0x1F40;
                child->unk18 = 0x4000;
                child->unk16 = 0;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5A9C)];
                child->Pos.vx = 0x708;
                child->Pos.vy = -0x258;
                child->Pos.vz = 0x2EE0;
                child->unk18 = 0x4000;
                child->unk16 = 1;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5978)];
                child->Pos.vx = -0xC8;
                child->Pos.vy = 0x190;
                child->Pos.vz = 0x3A98;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6C6C)];
                child->Pos.vy = 0x320;
                child->Pos.vz = 0x4E20;
                child->u.Velocity.vx = -5;
                child->u.Velocity.vy = -0xA;
                child->u.Velocity.vz = -0x158;
                child->Duration = 0x3C;
                child->Pos.vx = 0x190;
                D_801BC6D0.vx = 0x3000;
                D_801BC6D0.vy = 0x3000;
                D_801BC6D0.vz = 0x6000;
                D_801BC6E0.vx = 0;
                D_801BC6E0.vy = 0;
                D_801BC6E0.vz = 0;
            }
            if (frame == 2) {
                event = BattleEventQueuePush(7);
                event[8] = 0x25;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x5A) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B567C)];
                child->u.Velocity.vx = 0x12C;
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child->u.Velocity.vy = -0x12C;
                child->u.Velocity.vz = -0x12C;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B246C)];
                child->unk16 = 0x14;
            }
            if (frame == 0x77) {
                func_800C610C();
                D_801BBDD0 = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBE44 = (s32*)((s32)D_801BC704 + D_801BC704[1]);
                D_801BBE4C = (void*)((s32)D_801BC704 + D_801BC704[2]);
                D_801BBE50 = (void*)((s32)D_801BC704 + D_801BC704[3]);
                D_801BBE54 = (void*)((s32)D_801BC704 + D_801BC704[4]);
                D_801BBE58 = (void*)((s32)D_801BC704 + D_801BC704[5]);
                D_801BBE5C = (void*)((s32)D_801BC704 + D_801BC704[6]);
                D_801BBE60 = (void*)((s32)D_801BC704 + D_801BC704[7]);
                D_801BBE64 = (void*)((s32)D_801BC704 + D_801BC704[8]);
                D_801BBE68 = (void*)((s32)D_801BC704 + D_801BC704[9]);
                D_801BBE48 = (s32*)((s32)D_801BC704 + D_801BC704[10]);
                BattleSetLoadTimToVram(D_801BBDD0, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x3DF) < 0x16) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x17F);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B5270)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
            }
            if (frame == 2) {
                event = BattleEventQueuePush(7);
                event[8] = 0x26;
                ((s32**)event)[3] = D_801BC700;
            }
            if (frame == 0x10) {
                func_800C610C();
                D_801BBDD4 = (u_long*)((s32)D_801BC700 + D_801BC700[0]);
                D_801BBDD8 = (u_long*)((s32)D_801BC700 + D_801BC700[1]);
                D_801BBDDC = (u_long*)((s32)D_801BC700 + D_801BC700[2]);
                D_801BBDE0 = (u_long*)((s32)D_801BC700 + D_801BC700[3]);
                D_801BBDE4 = (u_long*)((s32)D_801BC700 + D_801BC700[4]);
                event = BattleEventQueuePush(7);
                event[8] = 0x27;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x15) {
                func_800C610C();
                D_801BBE6C = (s32*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBE70 = (s32*)((s32)D_801BC704 + D_801BC704[1]);
                D_801BBE74 = (s32*)((s32)D_801BC704 + D_801BC704[2]);
                D_801BBE78 = (void*)((s32)D_801BC704 + D_801BC704[3]);
                D_801BBE7C = (void*)((s32)D_801BC704 + D_801BC704[4]);
                D_801BBE80 = (void*)((s32)D_801BC704 + D_801BC704[5]);
                D_801BBE84 = (void*)((s32)D_801BC704 + D_801BC704[6]);
                D_801BBE30 = (s32*)((s32)D_801BC704 + D_801BC704[7]);
                D_801BBE88 = (s32*)((s32)D_801BC704 + D_801BC704[8]);
                BattleSetLoadTimToVram(D_801BBDD4, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDD8, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDDC, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDE0, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDE4, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x3F5) < 0x16D) {
            if (frame == 8) {
                BattleAkaoCommand(0x28, 0x40, 0x182);
            }
            if (frame == 0) {
                D_801BC6C0 = (s16*)D_801F9F08;
                D_801BC6C4 = (s16*)(D_801F9F08 + 0x400);
                D_801BC6B8 = (s16*)(D_801F9F08 + 0x800);
                D_801BC6BC = D_801F9F08 + 0x1800;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4F20)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                child->unk18 = 0x200;
            }
            if (frame == 8) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4E28)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                event = BattleEventQueuePush(7);
                event[8] = 0x28;
                ((s32**)event)[3] = D_801BC700;
            }
            if (frame == 0xA) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4D54)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
            }
            if (frame == 0x12) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4C4C)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0;
                func_800C610C();
                D_801BBE8C = (s32*)((s32)D_801BC700 + D_801BC700[0]);
                D_801BBE90 = (s32*)((s32)D_801BC700 + D_801BC700[1]);
                D_801BBE94 = (s32*)((s32)D_801BC700 + D_801BC700[2]);
            }
            if (frame == 0x41) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6900)];
                child->Pos.vx = 0x1F4;
                child->Pos.vy = 0xC8;
                child->Pos.vz = 0xFA0;
                child->unk16 = 3;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4A28)];
                child->Pos.vz = 0x384;
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                position.vx = 0;
                position.vy = 0;
                position.vz = 0x7D00;
                RotMatrix(&D_801BBCC4, &matrix);
                ApplyMatrixSV(&matrix, &position, &position);
                func_801B2DCC(D_801BBE8C, (u16*)&position);
            }
            if (frame == 0x9B) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B6900)];
                child->Pos.vx = 0x1F4;
                child->Pos.vy = 0xC8;
                child->Pos.vz = 0xFA0;
                child->unk16 = 4;
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4804)];
                child->Pos.vz = 0x672;
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                position.vx = 0;
                position.vy = 0;
                position.vz = -0x7D00;
                RotMatrix(&D_801BBCCC, &matrix);
                ApplyMatrixSV(&matrix, &position, &position);
                func_801B2DCC(D_801BBE90, (u16*)&position);
            }
            if (frame == 0xF5) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B4704)];
                child->Pos.vx = 0;
                child->Pos.vy = 0;
                child->Pos.vz = 0xDAC;
            }
            if (frame == 0x159) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2554)];
                child->unk16 = 0x3C;
            }
        } else if ((frame = animationFrame - 0x562) < 0x14) {
            if (frame == 0) {
                event = BattleEventQueuePush(7);

                event[8] = 0x29;
                ((s32**)event)[3] = D_801BC700;
                for (i = 0; i < 10; i++) {
                    g_BattleModels[i].specialFlags = D_801BBED4[i];
                    g_BattleModels[i].animControlFlags |= 4;
                }
                D_801BBD74 = 0;
            }

            if (frame == 0xA) {
                func_800C610C();
                D_801BBE6C = (s32*)((s32)D_801BC700 + D_801BC700[0]);
                D_801BBE98 = (void*)((s32)D_801BC700 + D_801BC700[1]);
                D_801BBE9C = (void*)((s32)D_801BC700 + D_801BC700[2]);
                D_801BBEA0 = (void*)((s32)D_801BC700 + D_801BC700[3]);
                D_801BBEC8 = (SpriteAnim*)((s32)D_801BC700 + D_801BC700[4]);
                D_801BBECC = (SpriteAnim*)((s32)D_801BC700 + D_801BC700[5]);
                D_801BBEA4 = (SpriteAnim*)((s32)D_801BC700 + D_801BC700[6]);
                D_801BBED0 = (SpriteAnim*)((s32)D_801BC700 + D_801BC700[7]);
                event = BattleEventQueuePush(7);
                event[8] = 0x2A;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x13) {
                func_800C610C();
                D_801BBDE8 = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDD4 = (u_long*)((s32)D_801BC704 + D_801BC704[1]);
                BattleSetLoadTimToVram(D_801BBDE8, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDD4, 0, 0, 0);
            }
        } else if ((frame = animationFrame - 0x576) < 0xF0) {
            if (frame == 0) {
                BattleAkaoCommand(0x29, 0x40, 0);
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B43CC)];
                child->Pos.vy = -4000;
                child->Pos.vz = -8000;
                child->Pos.vx = 0;
                child->unk18 = 0x2000;
                BattleEffectRegister(func_801B4004);
            }
            if (frame >= 0x8C) {
                transition = animationFrame - 0x602;
                if (transition == 0) {
                    for (i = 0; i < 3; i++) {
                        D_801BBD3C[i] = g_BattleModels[i].rootTrans.vz;
                    }
                }
                for (i = 0; i < 3; i++) {
                    shakeFrame = frame;
                    savedPositions = D_801BBD3C;
                    if ((shakeFrame + i) & 1) {
                        g_BattleModels[i].rootTrans.vz = savedPositions[i] + (s16)(transition * 5 + 10);
                    } else {
                        g_BattleModels[i].rootTrans.vz = savedPositions[i] + (s16)(transition * 5 - 10);
                    }
                }
                if (frame == 0xEF) {
                    for (i = 0; i < 3; i++) {
                        g_BattleModels[i].rootTrans.vz = D_801BBD3C[i];
                    }
                }
            }
            if (frame == 0xDC) {
                child = (Lasboss3MotionData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B2554)];
                child->unk16 = 0x32;
            }
        } else if ((frame = animationFrame - 0x666) < 0xA) {
            if (frame == 0) {
                event = BattleEventQueuePush(7);
                event[8] = 0x2B;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 9) {
                pointIndex = 0;

                func_800C610C();
                D_801BBDEC = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                D_801BBDF0 = (u_long*)((s32)D_801BC704 + D_801BC704[1]);
                D_801BBDF4 = (u_long*)((s32)D_801BC704 + D_801BC704[2]);
                BattleSetLoadTimToVram(D_801BBDEC, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDF0, 0, 0, 0);
                BattleSetLoadTimToVram(D_801BBDF4, 0, 0, 0);
                do {
                    ((s16*)D_801BBD48)[pointIndex * 6] = 0;
                    pointIndex++;
                } while (pointIndex < 0x100);
            }
        } else if ((frame = animationFrame - 0x670) < 0x46) {
            if (frame == 0) {
                BattleAkaoCommand(0x28, 0x40, 0x2AE);
                BattleAkaoCommand(0x29, 0x40, 0x2B0);
                BattleEffectRegister(func_801B3C4C);
                BattleEffectRegister(func_801B3A30);
                BattleEffectRegister(func_801B38C8);
                BattleEffectRegister(func_801B279C);
                D_800F5B72 = 0;
                D_800F5B71 = 0;
                D_800F5B70 = 0;
                BattleFixedPointRampUpdateInit(0x1000, 1);
            }
            if (frame == 0x1E) {
                for (i = 0; i < 10; i++) {
                    if ((D_801BBD6C >> i) & 1) {
                        func_800D5774(i);
                    }
                }
            }

            if (frame == 0x3C) {
                event = BattleEventQueuePush(7);
                event[8] = 0x2C;
                ((s32**)event)[3] = D_801BC704;
            }
            if (frame == 0x45) {
                func_800C610C();
                D_801BBDF8 = (u_long*)((s32)D_801BC704 + D_801BC704[0]);
                BattleSetLoadTimToVram(D_801BBDF8, 0, 0, 0);
                D_801BBD78 = 1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (D_801BBD78 != 0) {
            BattleFixedPointRampUpdateInit(0, 0x1E);
            D_800FAFDC = 0;
            effect->StartFrame = -1;
            D_800F8380 &= 0xF8;
        }
    }
}

void func_801BA6A8(void) {
    Choco0Data* effect;
    s16 separatedPairs;
    s16 angleDifference;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    separatedPairs = 0;

    {
        s16 firstAngle = D_800F81B0 & 0xFFF;
        s16 secondAngle = D_800F81E4 & 0xFFF;

        if (firstAngle - secondAngle >= 0) {
            angleDifference = firstAngle - secondAngle;
        } else {
            angleDifference = secondAngle - firstAngle;
        }
        if (angleDifference >= 0x801) {
            angleDifference = 0x1000 - angleDifference;
        }
        if (angleDifference >= 0x101) {
            separatedPairs++;
        }
    }

    {
        s16 firstAngle = D_800F81B0 & 0xFFF;
        s16 secondAngle = D_800F8218 & 0xFFF;

        if (firstAngle - secondAngle >= 0) {
            angleDifference = firstAngle - secondAngle;
        } else {
            angleDifference = secondAngle - firstAngle;
        }
        if (angleDifference >= 0x801) {
            angleDifference = 0x1000 - angleDifference;
        }
        if (angleDifference >= 0x101) {
            separatedPairs++;
        }
    }

    {
        s16 firstAngle = D_800F81E4 & 0xFFF;
        s16 secondAngle = D_800F8218 & 0xFFF;

        if (firstAngle - secondAngle >= 0) {
            angleDifference = firstAngle - secondAngle;
        } else {
            angleDifference = secondAngle - firstAngle;
        }
        if (angleDifference >= 0x801) {
            angleDifference = 0x1000 - angleDifference;
        }
        if (angleDifference >= 0x101) {
            separatedPairs++;
        }
    }

    if (separatedPairs != 0) {
        func_801B23A8(D_801BB4A8, &D_801BBD4C, D_801BBD70);
        BattleEffectRegister(func_801B7FF4);
        effect->StartFrame = -1;
    }
}

void func_801BA85C(s32 arg0, s32 arg1) {
    const u8* base;
    s16 i;

    base = (const u8*)&D_801D4708;
    D_801BC6F4[0] = (u8*)base;
    D_801BC6F4[1] = (u8*)(base + 0x4000);
    BattleEffectRegister(func_801B240C);
    D_801BBD48 = (s16 (*)[6])(base - 0x4000);
    D_801BBD6C = arg0;
    D_801BBD70 = arg1;
    BattleEffectRegister(func_801BA6A8);
    RotMatrixYXZ(&D_801BBCD4, &D_801BBD4C);
    D_801BC700 = &D_801BC708;
    D_801BBD4C.t[2] = 0;
    D_801BBD4C.t[1] = 0;
    D_801BBD4C.t[0] = 0;
    D_801BC704 = &D_801DC708;
    for (i = 0; i < 10; i++) {
        D_801BBED4[i] = D_8015190F[i][-6];
    }
    D_801BBD74 = 0;
    D_801BBD78 = 0;
    D_800FAFDC = 1;
}
