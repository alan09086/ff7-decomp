//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern u16 D_801D2D04;
extern VECTOR D_801D2D08;
extern ModelRenderDesc D_801D2D18;
extern s32 D_801EAD4C;
s32 BattleDetachedRegister(void (*callback)(void));
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* source, SVECTOR* dest, s32* flag);
#endif
void func_801B08F0(void);

extern MATRIX D_801D2D28;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern void* D_80163C74;
extern s32 D_801D2944;
extern u16 D_801D2CE4[2];
extern JinraiData g_BattleDetachedSlots[];
extern s16 g_BattleDetachedCursor;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Scale;
    /* 0x16 */ s16 DepthBias;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000Data;
extern u8 D_801D2D48[2][0xC000];
extern void* D_801EAD48;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B100C();

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B100C(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801EAD48 = D_801D2D48[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
extern s32 D_801D27BC;
extern u16 D_801D2CD8;

void func_801B008C(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s16 frame;
    s32 depth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    depth = BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0)->t[2];
    if (depth > 0) {
        // The original passes the table entry, not its address.
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        frameSlot = &D_801D2CD8;
        desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
        *frameSlot = (u16)effect->AnimationFrame;
        D_801EAD48 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EAD48);
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == D_801D27BC) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0174(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801D2CE4[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D2CE4 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D2944) {
            effect->StartFrame = -1;
        }
    }
}

static MATRIX* func_801B022C(SVECTOR* pos, SVECTOR* rot, s16 scale) {
    VECTOR size;
    RotMatrixYXZ(rot, &D_801D2D28);
    size.vx = size.vy = size.vz = scale;
    ScaleMatrix(&D_801D2D28, &size);
    D_801D2D28.t[0] = pos->vx;
    D_801D2D28.t[1] = pos->vy;
    D_801D2D28.t[2] = pos->vz;
    SetRotMatrix(&D_801D2D28);
    SetTransMatrix(&D_801D2D28);
    return &D_801D2D28;
}

extern s8 D_801D2CEC;
extern s8 D_801D2CED;
extern s8 D_801D2CEE;
extern s16 D_801D2CF4;

void func_801B02DC(void) {
    Hari1000Data* effect;
    s8* slot;
    s16 frame;
    s8 value;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B022C(&effect->Pos, &effect->Velocity, 0x1000);
    slot = &D_801D2CEC;
    value = D_801D2CF4 * 6;
    D_801D2CEE = value;
    D_801D2CED = value;
    *slot = value;
    D_801EAD48 = func_800D4D90((SpriteRenderDesc*)(slot - 4), g_cDb->unk70, 12, D_801EAD48);
    if (D_80062D98 == 0) {
        effect->Velocity.vz += 0x10;
        if (effect->AnimationFrame < 0x10) {
            D_801D2CF4++;
        }
        if (effect->AnimationFrame >= 0x2D) {
            D_801D2CF4--;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B040C(s16 amplitude, s16 rotation, s16 step, s16 shade) {
    SVECTOR corners[4];
    s32 interp;
    s32 flag;
    u16 clut;
    u16 tpage;
    s32 color;
    POLY_FT4* primitive;
    s16 i;
    s32 startX, endX;
    s32 startV, endV;
    s32 depth;

    color = (((shade << 16) | 0x2E000000) | (shade << 8)) | shade;
    tpage = GetTPage(0, 2, 0x380, 0);
    clut = GetClut(0x80, 0x1E3);
    primitive = D_801EAD48;
    for (i = 0; i < 8; i++) {
        startX = (rsin(rotation + i * step) * amplitude) >> 12;
        endX = (rsin(rotation + (i + 1) * step) * amplitude) >> 12;
        corners[0].vx = startX - 63;
        corners[1].vx = startX + 63;
        corners[2].vx = endX - 63;
        corners[3].vx = endX + 63;
        startV = i * 127;
        corners[0].vy = corners[1].vy = startV / 8 - 63;
        endV = (i + 1) * 127;
        corners[2].vy = corners[3].vy = endV / 8 - 63;
        corners[0].vx <<= 3;
        corners[1].vx <<= 3;
        corners[2].vx <<= 3;
        corners[3].vx <<= 3;
        corners[0].vy <<= 3;
        corners[1].vy <<= 3;
        corners[2].vy <<= 3;
        corners[3].vy <<= 3;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        depth = RotTransPers4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&primitive->x0,
                              (long*)&primitive->x1, (long*)&primitive->x2, (long*)&primitive->x3, &interp, &flag);
        if (depth > 0) {
            primitive->tag = 0x09000000;
            PSYZ_TAG_WORD(primitive, 0x09000000);
            *(s32*)&primitive->r0 = color;
            primitive->u0 = primitive->u2 = 0x80;
            primitive->u1 = primitive->u3 = 0xFF;
            primitive->v0 = primitive->v1 = startV / 8;
            primitive->v2 = primitive->v3 = endV / 8;
            primitive->tpage = tpage;
            primitive->clut = clut;
            addPrim(&g_cDb->unk70[depth >> 2], primitive);
            primitive++;
        }
    }
    D_801EAD48 = primitive;
}

void func_801B040C(s16 amplitude, s16 rotation, s16 step, s16 shade);
extern s32 D_801D2A0C;
extern s8 D_801D2CFC;
extern s8 D_801D2CFD;
extern s8 D_801D2CFE;
extern s16 D_801D2D00;

void func_801B0718(void) {
    Hari1000Data* effect;
    SVECTOR* pos;
    u16* frameSlot;
    s16 nextFrame;
    s16 step;
    s32 depth;
    s8 tint;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    step = 8;
    if (effect->AnimationFrame >= 0x1B) {
        step = 0x23 - effect->AnimationFrame;
    }
    pos = &effect->Pos;
    depth = BattleSetBillboardMatrix(pos, 0x1800, 0)->t[2];
    if (depth > 0) {
        BattleAddDrawModePrim((u_long*)OT_LINK(g_cDb->unk70[depth >> 4]), 0x20);
        func_801B040C(8, effect->Rotation, 0x320, (s16)(step * 4));
    }
    BattleSetBillboardMatrix(pos, 0x1800, 0);
    tint = step * 0xC;
    D_801D2CFE = tint;
    D_801D2CFD = tint;
    D_801D2CFC = tint;
    frameSlot = (u16*)&D_801D2D00;
    *frameSlot = (s16)(effect->AnimationFrame % D_801D2A0C);
    D_801EAD48 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801EAD48);
    effect->Rotation = (u16)effect->Rotation + 0x100;
    if (D_80062D98 == 0) {
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x23) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08F0(void) {
    MATRIX matrix;
    s32 unused[8]; // 32 bytes of frame that the function never uses
    SVECTOR rot;
    s32 geomX;
    s32 geomY;
    Hari1000Data* effect;
    s32* frameSlot;
    s16* slot;
    u32** ot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801D2D08.vy;
    ReadGeomOffset(&geomX, &geomY);
    SetGeomOffset(0xA0, 0x64);
    *frameSlot = (effect->AnimationFrame * 0x12C) + 0x2000;
    rot.vx = 0x400;
    rot.vy = (u16)effect->AnimationFrame * 0x10;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, (VECTOR*)((u8*)frameSlot - 4));
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0x1F40;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    slot = &D_801D2D18.color;
    ot = g_cDb->unk70;
    D_801D2D18.color = D_801D2D04 * 0x10;
    D_801EAD48 = func_800D29D4((ModelRenderDesc*)((u8*)slot - 0xA), ot, 0xC, D_801EAD48);
    SetGeomOffset(geomX, geomY);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            D_801D2D04 += 1;
        }
        if (effect->AnimationFrame >= 0x2B) {
            D_801D2D04 -= 1;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x32) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0AA0(void) {
    SVECTOR velocity;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* child;
    s32 angle;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 12) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0718)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            angle = rand() & 0xFFF;
            velocity.vx = (u32)(rcos(angle) * 5) >> 8;
            velocity.vy = (u32)(rsin(angle) * 5) >> 8;
            velocity.vz = 0;
            rotation.vx = rotation.vz = 0;
            rotation.vy = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            RotMatrixYXZ(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&velocity, &velocity, &flag);
            child->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 30 + (u16)velocity.vx;
            child->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 30 + (u16)velocity.vy;
            child->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 30 + (u16)velocity.vz;
            child->Rotation = 50;
        }
        if ((u32)((u16)effect->AnimationFrame - 31) < 9) {
            for (i = 0; i < 10; i++) {
                if ((D_801EAD4C >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    child->Pos.vx += rand() % 800 - 400;
                    child->Pos.vy += rand() % 800 - 400;
                    child->Pos.vz += rand() % 800 - 400;
                    child = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0174)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &child->Pos);
                    child->Pos.vx += rand() % 1200 - 600;
                    child->Pos.vy += rand() % 1200 - 600;
                    child->Pos.vz += rand() % 1200 - 600;
                }
            }
        }
        frame = effect->AnimationFrame;
        if (frame == 30) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B02DC)];
            child->Pos.vx = 0;
            child->Pos.vy = 0;
            child->Pos.vz = 2000;
            child->Velocity.vx = child->Velocity.vy = child->Velocity.vz = 0;
            if (effect->AnimationFrame == frame) {
                BattleEffectRegister(func_801B08F0);
            }
        }
        if (effect->AnimationFrame == 80) {
            for (i = 0; i < 10; i++) {
                if ((D_801EAD4C >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 100) {
            effect->StartFrame = -1;
        }
    }
}

void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B0AA0(void);
extern u_long D_801B10DC[];

void func_801B100C(s32 targetMask, s32 callbackArg) {
    Hari1000Data* effect;

    BattleEffectRegister(func_801B0020);
    D_801EAD4C = targetMask;
    BattleSetLoadTimToVram(D_801B10DC, 0, 0, 0);
    func_800BBA84(0xBA, callbackArg, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0AA0)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->Pos);
    BattleEntityGetCenter(targetMask, &effect->Velocity);
}
