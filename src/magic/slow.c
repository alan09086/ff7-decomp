//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ u16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

extern ThunderData g_BattleEffectSlots[];
extern void* D_801DB148;
extern u8 D_801BB148[2][MAGIC_PAGE_SIZE];

extern u_long D_801B0A28[];
extern s32 D_801B6C6C[];
extern s32 D_801B4A88[];
extern s16 D_801BB11C;
extern SVECTOR D_801BB120;
extern MATRIX D_801BB128;
extern SVECTOR D_801B96E0[];
extern SVECTOR D_801B9F70[];
extern SVECTOR D_801BA864;
typedef struct {
    s32 flags;
    u16 uvOffset;
    s16 color;
    s16 tpage;
    s16 clut;
} SlowRenderTail;

extern SlowRenderTail D_801BA870;
extern SlowRenderTail D_801BA880;

void func_801B01B8(void);
void func_801B07FC(s32 targetMask);

static void func_801B0000(s32 targetMask) { func_801B07FC(targetMask); }

extern s16 D_801BA88C;
extern s16 D_801BA88E;
extern s16 D_801BA890;

void func_801B0020(SVECTOR* arg0, SVECTOR* arg1, s32 arg2) {
    s32 offset;

    offset = 0;
    do {
        *(s16*)((u8*)&D_801BA88C + offset) = (arg1->vx - arg0->vx) / arg2;
        *(s16*)((u8*)&D_801BA88E + offset) = (arg1->vy - arg0->vy) / arg2;
        *(s16*)((u8*)&D_801BA890 + offset) = (arg1->vz - arg0->vz) / arg2;
        arg0++;
        arg1++;
        offset += 8;
    } while (offset < 0x890);
}

void func_801B013C(SVECTOR* points) {
    s32 offset;

    for (offset = 0; offset < 0x890; offset += sizeof(SVECTOR), points++) {
        points->vx += *(u16*)((u8*)&D_801BA88C + offset);
        points->vy += *(u16*)((u8*)&D_801BA88E + offset);
        points->vz += *(u16*)((u8*)&D_801BA890 + offset);
    }
}

void func_801B01B8(void) {
    MATRIX view;
    MATRIX rotation;
    SVECTOR angles;
    VECTOR scale;
    VECTOR xAxis;
    VECTOR yAxis;
    VECTOR zAxis;
    ThunderData* effect;
    ModelRenderDesc* desc;
    SlowRenderTail* tail;
    s32 frame;
    s32 remaining;
    s32 fade;
    s32 renderFlags;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 30) {
        if (D_80062D98 == 0) {
            if (frame == 0) {
                func_801B0020((SVECTOR*)&D_801B4A88[1], D_801B96E0, 30);
            }
            func_801B013C((SVECTOR*)&D_801B4A88[1]);
            effect->Pos.vx += effect->unk0C.vx;
            effect->Pos.vy += effect->unk0C.vy;
            effect->Pos.vz += effect->unk0C.vz;
        }
        fade = 0;
        renderFlags = 0;
        scale.vx = scale.vy = scale.vz = 4096;
    } else if ((frame -= 30) < 15) {
        fade = 0;
        renderFlags = 0;
        scale.vx = scale.vy = scale.vz = 4096;
    } else if ((frame -= 15) < 15) {
        if (D_80062D98 == 0) {
            if (frame == 0) {
                func_801B0020((SVECTOR*)&D_801B4A88[1], D_801B9F70, 15);
                for (i = 0; i < 10; i++) {
                    if ((D_801BB11C >> i) & 1) {
                        func_800D5774(i);
                    }
                }
                D_801BA864.vx = D_801BA864.vy = D_801BA864.vz = 0;
            }
            func_801B013C((SVECTOR*)&D_801B4A88[1]);
            D_801BA864.vx += 260;
            D_801BA864.vy += 135;
        }
        fade = (frame << 12) / 15;
        renderFlags = 8;
        scale.vx = scale.vy = scale.vz = 4096 + ((frame * 3) << 12) / 15;
    } else {
        effect->StartFrame = -1;
        return;
    }
    D_801BB128.t[0] = effect->Pos.vx;
    D_801BB128.t[1] = effect->Pos.vy;
    D_801BB128.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801BB128, &view);
    frame = effect->AnimationFrame;
    if (frame >= 30) {
        frame -= 30;
        if (frame < 15) {
            remaining = 15 - frame;
            xAxis.vx = ((frame << 12) + view.m[0][0] * remaining) / 15;
            xAxis.vy = (view.m[1][0] * remaining) / 15;
            xAxis.vz = (view.m[2][0] * remaining) / 15;
            VectorNormal(&xAxis, &xAxis);
            view.m[0][0] = xAxis.vx;
            view.m[1][0] = xAxis.vy;
            view.m[2][0] = xAxis.vz;
            yAxis.vx = (view.m[0][1] * remaining) / 15;
            yAxis.vy = view.m[1][1];
            yAxis.vz = view.m[2][1];
            VectorNormal(&yAxis, &yAxis);
            view.m[0][1] = yAxis.vx;
            view.m[1][1] = yAxis.vy;
            view.m[2][1] = yAxis.vz;
            OuterProduct12(&xAxis, &yAxis, &zAxis);
            VectorNormal(&zAxis, &zAxis);
            view.m[0][2] = zAxis.vx;
            view.m[1][2] = zAxis.vy;
            view.m[2][2] = zAxis.vz;
        } else {
            xAxis.vx = view.m[0][0] = 4096;
            xAxis.vz = view.m[2][0] = 0;
            xAxis.vy = view.m[1][0] = 0;
            yAxis.vx = 0;
            yAxis.vy = view.m[1][1];
            yAxis.vz = view.m[2][1];
            VectorNormal(&yAxis, &yAxis);
            view.m[0][1] = yAxis.vx;
            view.m[1][1] = yAxis.vy;
            view.m[2][1] = yAxis.vz;
            OuterProduct12(&xAxis, &yAxis, &zAxis);
            VectorNormal(&zAxis, &zAxis);
            view.m[0][2] = zAxis.vx;
            view.m[1][2] = zAxis.vy;
            view.m[2][2] = zAxis.vz;
            RotMatrixYXZ(&D_801BA864, &rotation);
            MulMatrix(&view, &rotation);
        }
    }
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    tail = &D_801BA870;
    desc = (ModelRenderDesc*)((u8*)tail - 4);
    tail->flags = renderFlags | 0x80;
    tail->color = fade;
    D_801DB148 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DB148);
    angles.vx = angles.vy = 0;
    angles.vz = -(effect->AnimationFrame << 8);
    RotMatrixYXZ(&angles, &rotation);
    rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
    CompMatrix(&view, &rotation, &rotation);
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    SetFarColor(0, 0, 0);
    tail = &D_801BA880;
    desc = (ModelRenderDesc*)((u8*)tail - 4);
    tail->flags = renderFlags | 0x80;
    tail->color = fade;
    D_801DB148 = func_800D29D4(desc, g_cDb->unk70, 12, D_801DB148);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

static void func_801B079C(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DB148 = D_801BB148[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

void func_801B07FC(s32 targetMask) {
    SVECTOR offset;
    SVECTOR direction;
    MATRIX viewInverse;
    VECTOR screenPos;
    s32 screenDepth;
    ThunderData* slot;
    s16 stepX;
    s16 stepY;
    s16 stepZ;
    s32 height;
    s32 word;
    s32 bytesCopied;
    s32* destination;
    s32* source;

    BattleSetLoadTimToVram(D_801B0A28, 0, 0, 0);
    BattleEffectRegister(func_801B079C);
    source = D_801B6C6C;
    destination = D_801B4A88;
    bytesCopied = 0;
    do {
        word = *source;
        source++;
        bytesCopied += 4;
        *destination = word;
        destination++;
    } while (bytesCopied < 0x21E4);
    D_801BB11C = targetMask;
    BattleEntityGetCenter(targetMask, &D_801BB120);
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B01B8)];
    RotTrans(&D_801BB120, &screenPos, &screenDepth);
    if (screenPos.vx < 0) {
        offset.vx = 0x7D0;
    } else {
        offset.vx = -0x7D0;
    }
    if (screenPos.vy < 0) {
        offset.vy = 0x3E8;
    } else {
        offset.vy = -0x3E8;
    }
    offset.vx -= g_BattleWorldView.m.t[0];
    offset.vy -= g_BattleWorldView.m.t[1];
    offset.vz = -g_BattleWorldView.m.t[2];
    TransposeMatrix(&g_BattleWorldView.m, &viewInverse);
    ApplyMatrixSV(&viewInverse, &offset, &slot->Pos);
    stepX = (D_801BB120.vx - slot->Pos.vx) / 30;
    slot->unk0C.vx = stepX;
    direction.vx = stepX;
    height = slot->Pos.vy + 0x3E8;
    stepY = (D_801BB120.vy - height) / 30;
    slot->unk0C.vy = stepY;
    direction.vy = stepY;
    stepZ = (D_801BB120.vz - slot->Pos.vz) / 30;
    slot->unk0C.vz = stepZ;
    direction.vz = stepZ;
    BattleMatrixFromDirection(&direction, &D_801BB128);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x41);
}
