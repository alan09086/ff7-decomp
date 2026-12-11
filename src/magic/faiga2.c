//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"
#include <psxsdk/spadstack.h>
#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[0x10];
} Lv5DeathData; // size:0x20

extern void* D_801DBABC;
extern s32 D_801C32E0[];
extern char D_801C3ABC[];
extern char D_801CFABC[];
extern Lv5DeathData* D_801DBAC0;

void func_801B1770(s32 targetMask);

typedef struct {
    /* 0x00 */ s16 State;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;
    /* 0x0C */ char padC[4];
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ char pad18[8];
} HeistScopeData; // size:0x20

// 8 bytes with alignment 1: a copy of one compiles to lwl/lwr pairs
typedef struct {
    u8 bytes[8];
} Block;

extern u_long D_801B1808[];
extern CVECTOR D_800F5B70;
extern s32 D_801DBAC4;
void func_801B162C(void);
extern HeistScopeData g_BattleEffectSlots[];

typedef struct {
    u8 bytes[8];
} FaigaVertex;

typedef struct {
    u16 vertexOffset[3];
    u16 pad6;
    u32 color[3];
} FaigaFace;

typedef struct {
    u16 vertexOffset[3];
    u8 brightness;
    u8 attribute;
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
} FaigaTexFace;

typedef struct {
    PRIM_TAG(tag);
    u32 color0;
    u32 xy0;
    u32 color1;
    u32 xy1;
    u32 color2;
    u32 xy2;
} FaigaPrim;

typedef struct {
    /* 0x00 */ u8* Model;
    /* 0x04 */ u_long** ot;
    /* 0x08 */ s32 otLen;
    /* 0x0C */ s32 Result;
    /* 0x10 */ u32 Flags;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ FaigaVertex unk2C;
    /* 0x34 */ FaigaVertex unk34;
    /* 0x3C */ FaigaVertex unk3C;
    /* 0x44 */ FaigaVertex unk44;
} FaigaRenderContext;

static void func_801B0030(void) {
    D_801DBABC = g_dbIndex == 0 ? D_801C3ABC : D_801CFABC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DBAC0 = -1;
    }
}

static void func_801B0084(s32 targetMask) { func_801B1770(targetMask); }

s32 func_801B00A4(FaigaRenderContext* context, u8* model, s32* data, s32 arg3) {
    FaigaTexFace* face = (FaigaTexFace*)(data + 1);
    POLY_FT3* prim = (POLY_FT3*)context->Result;
    u16 faceCount = *data;
    s32 i;
    s32 otShift = 0xE - context->otLen;

    for (i = 0; i < faceCount;) {
        context->unk2C = *(FaigaVertex*)(model + face->vertexOffset[0]);
        context->unk34 = *(FaigaVertex*)(model + face->vertexOffset[1]);
        context->unk3C = *(FaigaVertex*)(model + face->vertexOffset[2]);
        gte_ldv3(&context->unk2C, &context->unk34, &context->unk3C);
        gte_rtpt();
        setlen(prim, 7);
        *(u32*)&prim->u1 = face->uv1 | context->Flags;
        *(u32*)&prim->u0 = face->uv0Clut;
        gte_nclip();
        *(u16*)&prim->u2 = face->uv2;
        gte_stopz(&context->unk14);
        i++;
        if (context->unk14 > 0) {
            u8 brightness;
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            gte_stotz(&context->unk1C);
            brightness = face->brightness;
            context->unk24 = (brightness << 16) | (brightness << 8) | brightness;
            gte_ldrgb(&context->unk24);
            gte_lddp(arg3);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, 0x26);
            addPrim(OT_ENTRY(context->ot, context->unk1C >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

typedef struct {
    u16 vertexOffset[4];
    u32 uv0Clut;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u8 brightness;
    u8 attribute;
} FaigaTexQuad;

s32 func_801B0308(FaigaRenderContext* context, u8* model, s32 arg2, s32 arg3) {
    FaigaTexQuad* face = (FaigaTexQuad*)(arg2 + 4);
    POLY_FT4* prim = (POLY_FT4*)context->Result;
    u16 faceCount = *(s32*)arg2;
    s32 i;
    s32 otShift = 0xE - context->otLen;

    for (i = 0; i < faceCount;) {
        context->unk2C = *(FaigaVertex*)(model + face->vertexOffset[0]);
        context->unk34 = *(FaigaVertex*)(model + face->vertexOffset[1]);
        context->unk3C = *(FaigaVertex*)(model + face->vertexOffset[2]);
        context->unk44 = *(FaigaVertex*)(model + face->vertexOffset[3]);
        gte_ldv3(&context->unk2C, &context->unk34, &context->unk3C);
        gte_rtpt();
        setlen(prim, 9);
        *(u32*)&prim->u1 = face->uv1 | context->Flags;
        *(u32*)&prim->u0 = face->uv0Clut;
        gte_nclip();
        *(u16*)&prim->u2 = face->uv2;
        *(u16*)&prim->u3 = face->uv3;
        gte_stopz(&context->unk14);
        i++;
        if (context->unk14 > 0) {
            u8 brightness;
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->unk44);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->unk1C);
            brightness = face->brightness;
            context->unk24 = (brightness << 16) | (brightness << 8) | brightness;
            gte_ldrgb(&context->unk24);
            gte_lddp(arg3);
            gte_dpcs();
            gte_strgb(&prim->r0);
            setcode(prim, 0x2E);
            addPrim(OT_ENTRY(context->ot, context->unk1C >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B05CC(FaigaRenderContext* context, u8* model, s32 arg2, s32 arg3) {
    FaigaFace* face = (FaigaFace*)(arg2 + 4);
    FaigaPrim* prim = (FaigaPrim*)context->Result;
    s32 faceCount = *(s32*)arg2;
    s32 i;
    s32 otShift = 0xE - context->otLen;

    for (i = 0; i < faceCount; i++) {
        context->unk2C = *(FaigaVertex*)(model + face->vertexOffset[0]);
        context->unk34 = *(FaigaVertex*)(model + face->vertexOffset[1]);
        context->unk3C = *(FaigaVertex*)(model + face->vertexOffset[2]);
        gte_ldv3(&context->unk2C, &context->unk34, &context->unk3C);
        gte_rtpt();
        prim->color0 = face->color[0];
        prim->color1 = face->color[1];
        prim->color2 = face->color[2];
        gte_nclip();
        gte_stopz(&context->unk14);
        if (context->unk14 > 0) {
            gte_stsxy3(&prim->xy0, &prim->xy1, &prim->xy2);
            gte_avsz3();
            gte_stotz(&context->unk1C);
            gte_ldrgb3(&face->color[0], &face->color[1], &face->color[2]);
            gte_ldrgb(&face->color[2]);
            gte_lddp(arg3);
            gte_dpct();
            gte_strgb3(&prim->color0, &prim->color1, &prim->color2);
            ((u8*)&prim->tag)[3] = 6;
            PSYZ_TAG_LEN(prim, 6);
            ((u8*)&prim->color0)[3] = 0x32;
            addPrim(OT_ENTRY(context->ot, context->unk1C >> otShift), prim);
            prim += 1;
        }
        face += 1;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

typedef struct {
    u16 vertexOffset[4];
    u32 color[4];
} FaigaQuad;

s32 func_801B082C(FaigaRenderContext* context, u8* model, s32 arg2, s32 arg3) {
    FaigaQuad* face = (FaigaQuad*)(arg2 + 4);
    POLY_G4* prim = (POLY_G4*)context->Result;
    u16 faceCount = *(s32*)arg2;
    s32 i;
    s32 otShift = 0xE - context->otLen;
    u32* color0;
    u32* color1;
    u32* color2;

    for (i = 0; i < faceCount;) {
        context->unk2C = *(FaigaVertex*)(model + face->vertexOffset[0]);
        context->unk34 = *(FaigaVertex*)(model + face->vertexOffset[1]);
        context->unk3C = *(FaigaVertex*)(model + face->vertexOffset[2]);
        context->unk44 = *(FaigaVertex*)(model + face->vertexOffset[3]);
        gte_ldv3(&context->unk2C, &context->unk34, &context->unk3C);
        gte_rtpt();
        *(u32*)&prim->r0 = face->color[0];
        *(u32*)&prim->r1 = face->color[1];
        *(u32*)&prim->r2 = face->color[2];
        *(u32*)&prim->r3 = face->color[3];
        gte_nclip();
        gte_stopz(&context->unk14);
        i++;
        if (context->unk14 > 0) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&context->unk44);
            gte_rtps();
            gte_stsxy(&prim->x3);
            gte_avsz4();
            gte_stotz(&context->unk1C);
            // One pointer for the third color serves both loads, as in the original.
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
            setcode(prim, 0x3A);
            addPrim(OT_ENTRY(context->ot, context->unk1C >> otShift), prim);
            prim++;
        }
        face++;
    }
    context->Result = (s32)prim;
    return (s32)face;
}

s32 func_801B00A4(FaigaRenderContext* context, u8* model, s32* data, s32 arg3);
s32 func_801B0308(FaigaRenderContext* context, u8* model, s32 arg2, s32 arg3);
s32 func_801B05CC(FaigaRenderContext* context, u8* model, s32 arg2, s32 arg3);
s32 func_801B082C(FaigaRenderContext* context, u8* model, s32 arg2, s32 arg3);

s32 func_801B0B08(FaigaRenderContext* context, s32 arg1) {
    u8* model;
    s32 offset;
    s32* data;

    model = context->Model;
    offset = *(s32*)model;
    model += 4;
    data = (s32*)(model + offset);
    context->Flags = *data & 0xFFFF0000;
    context->unk28 = 0;
    SetSpadStack(0x1F8003FC);
    func_801B082C(context, model,
                  func_801B05CC(context, model,
                                func_801B0308(context, model, func_801B00A4(context, model, data, arg1), arg1), arg1),
                  arg1);
    ResetSpadStack();
    return context->Result;
}

extern s32 D_801C1928;

void func_801B0BD0(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    HeistScopeData* effect;
    FaigaRenderContext* context;
    s16 animFrame;
    s32 fade;
    u16 frame;
    u16 speed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->unk4, (s32)(s16)effect->unk12, 0);
    animFrame = effect->AnimationFrame;
    fade = 0;
    if (animFrame >= 0xC) {
        fade = (animFrame - 0xC) * 0x155;
    }
    context = (FaigaRenderContext*)0x1F800000;
    context->Model = (u8*)&D_801C1928;
    context->otLen = 0xC;
    context->ot = g_cDb->unk70;
    context->Result = (s32)D_801DBABC;
    SetFarColor(0, 0, 0);
    D_801DBABC = func_801B0B08(context, fade);
    if (effect->AnimationFrame >= 0x18) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->unk12 += effect->unk14;
        speed = effect->unk14;
        effect->unk14 = speed - ((s32)(speed << 0x10) >> 0x13);
        effect->AnimationFrame = frame;
    }
}

void func_801B0D0C(void) {
    SVECTOR rotation;
    MATRIX transform;
    VECTOR scale;
    HeistScopeData* effect;
    ModelRenderDesc* desc;
    s16 scaleValue;
    s16 frame;

    rotation.vx = -0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &transform);
    transform.t[0] = effect->unk4.vx;
    transform.t[1] = 0;
    transform.t[2] = effect->unk4.vz;
    scaleValue = effect->unk12;
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    ScaleMatrix(&transform, &scale);
    CompMatrix(&g_BattleWorldView.m, &transform, &transform);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801C32E0;
    desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame < 6) {
        desc->color = 0x1000 - (frame * 0x255);
    } else if (frame >= 0xC) {
        desc->color = (frame - 0xC) * 0x12A;
    } else {
        desc->color = 0x200;
    }
    SetFarColor(0, 0, 0);
    D_801DBABC = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBABC);
    if (effect->AnimationFrame >= 0x18) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk12 += effect->unk14;
        effect->AnimationFrame++;
    }
}

void func_801B0EF4(void) {
    HeistScopeData* spawn;
    HeistScopeData* effect;
    s16 fadeValue;
    s16 fade;
    s32 scale;
    u32 target;
    s16* intensity = &D_800F5B74;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0x20) {
            scale = (s16)effect->unk12 << 0xC;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BD0)];
            *(Block*)&spawn->unk4 = *(Block*)&effect->unk4;
            spawn->unk12 = 0;
            spawn->unk14 = scale / 2600;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D0C)];
            *(Block*)&spawn->unk4 = *(Block*)&effect->unk4;
            spawn->unk12 = 0;
            spawn->unk14 = scale / 2900;
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.r = 0x20;
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            fade = effect->AnimationFrame * 0x1C0;
        } else {
            fade = 0xE00;
            if (effect->AnimationFrame >= 0x3A) {
                fadeValue = 0xE00 - ((effect->AnimationFrame - 0x3A) * 0x255);
                fade = fadeValue;
                if (fadeValue < 0) {
                    fade = 0;
                }
            }
        }
        if (effect->AnimationFrame == 0x39) {
            target = 0;
            do {
                if ((1 << target) & D_801DBAC4) {
                    func_800D5774(target);
                }
                target += 1;
            } while ((s32)target < 0xA);
        }
        if (effect->AnimationFrame >= 0x42) {
            fade = 0;
            D_800F5B70.r = 0;
            effect->State = -1;
        }
        *intensity = fade;
        effect->AnimationFrame++;
    }
}

void BattleFixedPointRampReconfigure(s32 arg0);
void func_800D5138(s32 arg0);
extern s32 D_801C2D04;

void func_801B1128(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    HeistScopeData* effect;
    ModelRenderDesc* desc;
    s32 unk12;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    unk12 = effect->unk12;
    BattleSetBillboardMatrix(&effect->unk4, (s16)unk12, -((s32)(unk12 << 0x10) >> 0x13));

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C2D04;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801DBABC = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBABC);
    if (effect->AnimationFrame >= 0xC) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        switch (effect->AnimationFrame) {
        case 2:
        case 6:
            func_800D5138(1);
        case 0:
        case 1:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
            effect->unk12 -= effect->unk14;
            break;
        case 3:
            BattleFixedPointRampReconfigure(2);
            effect->unk12 -= effect->unk14;
            break;
        case 4:
            effect->unk12 = effect->unk16;
            break;
        case 7:
            BattleFixedPointRampReconfigure(4);
            effect->unk12 -= effect->unk14;
            break;
        }
        effect->AnimationFrame += 1;
    }
}

void func_801B128C(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    HeistScopeData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->unk4, (s16)effect->unk12, -((s16)effect->unk12 >> 3));

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801C2D04;
    desc->flags = MODEL_SEMI_TRANS | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    desc->color = effect->AnimationFrame * 0x2AA;
    SetFarColor(0, 0, 0);
    D_801DBABC = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DBABC);
    if (effect->AnimationFrame >= 5) {
        effect->State = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk12 -= effect->unk14;
        effect->AnimationFrame++;
    }
}

s32 rand();

void func_801B13C4(void) {
    s32 spread;
    HeistScopeData* effect;
    HeistScopeData* spawned;
    s32 range;
    s32 scale;
    s32 count;
    s32 value;
    s32 offset;
    s32 baseUnk14;
    s32 nextUnk14;
    s32 nextUnk12;
    s32 frac;
    u16 speed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 3) < 0x20U) {
            count = 0;
            speed = effect->unk12;
            spread = (s32)(speed << 0x10) >> 0x10;
            scale = (spread << 0xC) / 2000;
            spread += (s32)(speed << 0x10) >> 0x11;
            range = spread * 2;
            do {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B128C)];
                *(Block*)&spawned->unk4 = *(Block*)&effect->unk4;
                spawned->unk4.vx = (u16)spawned->unk4.vx + ((rand() % range) - spread);
                spawned->unk4.vy = (u16)spawned->unk4.vy + ((rand() % range) - spread);
                spawned->unk4.vz = (u16)spawned->unk4.vz + ((rand() % range) - spread);
                value = rand();
                offset = value;
                baseUnk14 = (s16)effect->unk14;
                if (offset < 0) {
                    value = offset + 0xFFF;
                }
                frac = offset - ((value >> 0xC) << 0xC);
                frac += 0x800;
                nextUnk14 = baseUnk14 + frac;
                nextUnk12 = (s32)(nextUnk14 * scale) >> 0xC;
                count += 1;
                spawned->unk12 = (u16)nextUnk12;
                spawned->unk14 = (s16)nextUnk12 / 6;
            } while (count < 3);
            effect->unk14 += effect->unk16;
        }
        if (effect->AnimationFrame >= 0x2E) {
            effect->State = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B162C(void) {
    HeistScopeData* effect;
    HeistScopeData* slot;
    s32 i;
    s32 index;

    // index is overwritten before any use: the compiler drops the body and keeps the empty loop.
    for (i = 0; i < 10; i++) {
        if ((1 << i) & D_801DBAC4) {
            index = i;
        }
    }
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->State = -1;
    index = BattleEffectRegister(func_801B1128);
    effect = &g_BattleEffectSlots[index];
    BattleEntityGetCenter(D_801DBAC4, &effect->unk4);
    effect->unk4.vy = -0x700;
    effect->unk12 = 0x2ABD;
    effect->unk14 = 0x557;
    effect->unk10 = 0x300;
    effect->unk16 = effect->unk12;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0EF4)];
    *(Block*)&slot->unk4 = *(Block*)&effect->unk4;
    slot->unk12 = 0x600;
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B13C4)];
    *(Block*)&slot->unk4 = *(Block*)&effect->unk4;
    slot->unk12 = 0x600;
    slot->unk14 = 0;
    slot->unk16 = 0x80;
}

void func_801B1770(s32 targetMask) {
    D_801DBAC0 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0030)].State;
    BattleSetLoadTimToVram(D_801B1808, 0, 0, 0);
    BattleEffectRegister(func_801B162C);
    D_801DBAC4 = targetMask;
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0xA9);
}
