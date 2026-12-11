//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/spadstack.h>
#include "../battle/battle.h"

#include <psxsdk/inline_c.h>

typedef struct {
    /* 0x00 */ s32* Data;
    /* 0x04 */ u_long* OrderingTable;
    /* 0x08 */ s32 OrderingTableBits;
    /* 0x0C */ s32 Result;
    /* 0x10 */ s32 Flags;
    /* 0x14 */ s32 Clip;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 Depth;
    /* 0x20 */ s32 GteFlags;
    /* 0x24 */ char pad24[0x40];
    /* 0x64 */ SVECTOR Vertices[3];
    /* 0x7C */ char pad7C[0x50];
    /* 0xCC */ s32 Fog;
    /* 0xD0 */ s32 Fade;
    /* 0xD4 */ CVECTOR Color;
    /* 0xD8 */ s32 unkD8;
    /* 0xDC */ CVECTOR BaseColor;
    /* 0xE0 */ CVECTOR FarColor;
} BeastRenderContext;

typedef struct {
    /* 0x00 */ u16 vertices[3];
    /* 0x06 */ u16 pad6;
    /* 0x08 */ u32 uv0Clut;
    /* 0x0C */ u16 uv1;
    /* 0x0E */ u16 uv2;
} BeastTriangle;

s32* func_801B0078(BeastRenderContext* context, s32* data, s32* primitives);

void func_801B13EC(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ char pad10[2];
    /* 0x12 */ s16 unk12; // inferred
    /* 0x14 */ char pad14[4];
    /* 0x18 */ s16 unk18; // inferred
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C; // inferred
    /* 0x1E */ char pad1E[2];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ u8 bytes[8];
} Block;

extern u_long D_801B1488[];
extern s32 D_801DB4B8;
extern s32 D_801DB4BC;
extern s32 D_801DB4C8;
extern s32 D_801DB54C;
extern SVECTOR D_801DB4C0;
typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    SVECTOR Velocity;
    s16 Rotation;
    s16 DepthBias;
    s16 Scale;
    s16 Range;
    s16 Counter;
    s16 Index;
} BeastParticleData;

extern VECTOR D_801C3488;
extern SVECTOR D_801DB4CC[];
extern CVECTOR D_800F5B70;
void func_801B0550(void);
void func_801B0D5C(void);

extern void* D_801DB4B0;
extern char D_801C34B0[];
extern char D_801CF4B0[];
extern Lv5DeathData* D_801DB4B4;
extern Lv5DeathData g_BattleEffectSlots[];
extern s32 D_801C2ECC[];
extern s32 D_801C3498[];

static void func_801B0000(void) {
    D_801DB4B0 = g_dbIndex == 0 ? D_801C34B0 : D_801CF4B0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801DB4B4 = -1;
    }
}

static s32 func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B13EC(targetMask, callbackArg);
    return 0;
}

s32* func_801B0078(BeastRenderContext* context, s32* data, s32* primitives) {
    POLY_FT3* poly;
    BeastTriangle* triangle;
    s32 count;
    s32 shift;
    s32 i;

    poly = (POLY_FT3*)context->Result;
    triangle = (BeastTriangle*)(primitives + 1);
    count = *(u16*)primitives;
    shift = 14 - context->OrderingTableBits;

    for (i = 0; i < count; i++, triangle++) {
        *(Block*)&context->Vertices[0] = *(Block*)((u8*)data + triangle->vertices[0]);
        *(Block*)&context->Vertices[1] = *(Block*)((u8*)data + triangle->vertices[1]);
        *(Block*)&context->Vertices[2] = *(Block*)((u8*)data + triangle->vertices[2]);
        gte_ldv3(&context->Vertices[0], &context->Vertices[1], &context->Vertices[2]);
        gte_rtpt();
        setlen(poly, 7);
        *(u32*)&poly->u1 = triangle->uv1 | context->Flags;
        *(u32*)&poly->u0 = triangle->uv0Clut;
        gte_stflg(&context->GteFlags);
        if (!(context->GteFlags & 0x60000)) {
            gte_nclip();
            *(u16*)&poly->u2 = triangle->uv2;
            gte_stopz(&context->Clip);
            if (context->Clip > 0) {
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                gte_avsz3();
                gte_stotz(&context->Depth);
                SetFarColor(context->FarColor.r, context->FarColor.g, context->FarColor.b);
                gte_ldrgb(&context->BaseColor);
                gte_lddp(context->Fog);
                gte_dpcs();
                gte_strgb(&context->Color);
                if (context->Fade) {
                    SetFarColor(0, 0, 0);
                    gte_ldrgb(&context->Color);
                    gte_lddp(context->Fade);
                    gte_dpcs();
                    gte_strgb(&poly->r0);
                    setcode(poly, 0x26);
                } else {
                    *(u32*)&poly->r0 = *(u32*)&context->Color;
                    setcode(poly, 0x26);
                }
                addPrim(OT_ENTRY(context->OrderingTable, context->Depth >> shift), poly);
                poly++;
            }
        }
    }
    context->Result = (s32)poly;
    return (s32*)triangle;
}

s32 func_801B0398(BeastRenderContext* context) {
    s32* data = context->Data + 1;
    s32* primitives = (s32*)((char*)data + context->Data[0]);
    context->Flags = primitives[0] & 0xFFFF0000;
    SetSpadStack(0x1F8003FC);
    func_801B0078(context, data, primitives);
    ResetSpadStack();
    return context->Result;
}

void func_801B0408(void) {
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s16 waitCount;
    s32 product;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    waitCount = effect->unk1C;
    if (waitCount < effect->unk12) {
        if (D_80062D98 == 0) {
            effect->unk1C = waitCount + 1;
        }
    } else {
        product = effect->unk18 * D_801C3498[effect->AnimationFrame];
        BattleSetBillboardMatrix(&effect->Pos, (s32)(product * 0x10) >> 0x10, -(product >> 0xE));
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = D_801C2ECC;
        desc->flags = 0x88;
        desc->uvOffset = 0;
        desc->color = 0;
        desc->tpage = 0;
        desc->clut = 0;
        D_801DB4B0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801DB4B0);
        if (effect->AnimationFrame >= 4) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        }
    }
}

extern s32 D_801C15A8[];

void func_801B0550(void) {
    SVECTOR rotation;
    MATRIX first;
    MATRIX tilt;
    MATRIX second;
    VECTOR scale;
    BeastParticleData* effect;
    BeastRenderContext* context;
    s16 waitCount;
    s32 wave;
    s32 random;

    effect = (BeastParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    waitCount = effect->Counter;
    if (waitCount < effect->Velocity.pad) {
        if (D_80062D98 == 0) {
            effect->Counter = waitCount + 1;
        }
    } else {
        rotation.vx = 0;
        rotation.vy = effect->Rotation;
        rotation.vz = 0;
        RotMatrix(&rotation, &first);
        first.t[0] = effect->Pos.vx;
        first.t[1] = effect->Pos.vy;
        first.t[2] = effect->Pos.vz;
        rotation.vx = 0;
        rotation.vy = -((s16)effect->Rotation >> 1) - 0x400;
        rotation.vz = 0;
        RotMatrix(&rotation, &second);
        second.t[0] = effect->Pos.vx;
        second.t[1] = effect->Pos.vy;
        second.t[2] = effect->Pos.vz;
        rotation.vx = D_801DB4CC[effect->Index].vx;
        rotation.vy = 0;
        rotation.vz = D_801DB4CC[effect->Index].vz;
        RotMatrix(&rotation, &tilt);
        MulMatrix2(&tilt, &first);
        MulMatrix2(&tilt, &second);
        scale.vx = scale.vy = scale.vz = effect->Scale;
        ScaleMatrix(&first, &scale);
        scale.vx = scale.vy = scale.vz = (s16)(effect->Scale / 3) * 2;
        ScaleMatrix(&second, &scale);
        CompMatrix(&g_BattleWorldView.m, &first, &first);
        SetRotMatrix(&first);
        SetTransMatrix(&first);
        context = (BeastRenderContext*)0x1F800000;
        context->Data = D_801C15A8;
        context->OrderingTableBits = 0xC;
        context->OrderingTable = (u_long*)g_cDb->unk70;
        context->Result = (s32)D_801DB4B0;
        if (effect->AnimationFrame >= 20) {
            context->BaseColor.r = context->BaseColor.g = context->BaseColor.b = 0x80;
            context->FarColor.r = 0xC0;
            context->FarColor.g = context->FarColor.b = 0x40;
            context->Fog = (effect->AnimationFrame - 20) * 186;
            if (effect->AnimationFrame >= 26) {
                context->Fade = (effect->AnimationFrame - 26) << 8;
            } else {
                context->Fade = 0;
            }
        } else {
            context->BaseColor.r = context->BaseColor.g = context->BaseColor.b = 0x80;
            context->Fade = 0;
            context->Fog = 0;
        }
        D_801DB4B0 = (void*)func_801B0398(context);
        CompMatrix(&g_BattleWorldView.m, &second, &second);
        SetRotMatrix(&second);
        SetTransMatrix(&second);
        if (effect->AnimationFrame >= 20) {
            context->BaseColor.r = context->BaseColor.g = context->BaseColor.b = 0x60;
            context->FarColor.r = 0x50;
            context->FarColor.g = context->FarColor.b = 0x28;
        }
        D_801DB4B0 = (void*)func_801B0398(context);
        if (effect->AnimationFrame >= 42) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            effect->Rotation += effect->DepthBias;
            if (effect->AnimationFrame < 6) {
                effect->Pos.vx = (u16)effect->Pos.vx + effect->Velocity.vx;
                effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
                effect->Pos.vz = (u16)effect->Pos.vz + effect->Velocity.vz;
                effect->Velocity.vx -= (s16)effect->Velocity.vx >> 2;
                effect->Velocity.vz -= effect->Velocity.vz >> 2;
            } else if (effect->AnimationFrame < 20) {
                wave = rsin(effect->Pos.pad);
                random = rand();
                effect->Pos.vy = (u16)effect->Pos.vy + ((wave * 80) >> 12);
                effect->Pos.pad = (u16)effect->Pos.pad + 150 + random % 44;
            } else {
                effect->DepthBias -= effect->DepthBias >> 3;
                effect->Scale += effect->Range;
                effect->Range -= effect->Range / 5;
                if (effect->Range < 0) {
                    effect->Range = 0;
                }
            }
            if (effect->AnimationFrame == 20 && D_801DB54C == 0) {
                BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801DB4B8), 0x175);
                D_801DB54C = 1;
            }
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        }
    }
}

s32 rand();

void func_801B0AC8(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    Lv5DeathData* effect;
    Lv5DeathData* spawn;
    s16 unk18;
    s32 count;
    s32 spread;
    s32 spreadRange;
    s32 i;
    s32 rnd;
    s32 scaled;
    s32 unitScale;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            count = (rand() % 2) + 5;
            unk18 = effect->unk18;
            spread = unk18 + 0xE0;
            if (spread >= 0x4F3) {
                spread = 0x4F2;
            }
            i = 0;
            spreadRange = spread * 2;
            unitScale = (unk18 << 0xC) / 1300;
            if (count > 0) {
                do {
                    spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0408)];
                    *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
                    spawn->Pos.vx = (u16)spawn->Pos.vx + ((rand() % spreadRange) - spread);
                    spawn->Pos.vy = (u16)spawn->Pos.vy + ((rand() % spreadRange) - spread);
                    spawn->Pos.vz = (u16)spawn->Pos.vz + ((rand() % spreadRange) - spread);
                    rnd = rand();
                    spawn->unk12 = (rnd % 4) + (i * 2);
                    scaled = unitScale * ((rand() % 3072) + 0xE00);
                    i += 1;
                    spawn->unk1C = 0;
                    spawn->unk18 = (s16)(scaled >> 0xC);
                } while (i < count);
            }
        }
        if (effect->AnimationFrame >= 0x10) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0D5C(void) {
    SVECTOR angles;
    SVECTOR target;
    MATRIX rotation;
    VECTOR direction;
    BeastParticleData* effect;
    BeastParticleData* spawn;
    SVECTOR* origin;
    s32 angle;
    s32 radius;
    s32 unitMask;
    s16* intensity = &D_800F5B74;
    s16 brightness;
    s32 frame;
    s32 i;

    if (D_80062D98 == 0) {
        effect = (BeastParticleData*)&g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 25) {
            BattleGetPartPosition(D_801DB4BC, g_BattleModels[D_801DB4BC].boneIndices[10], &D_801DB4C0);
            angle = rand() % 0x1000;
            i = 0;
            origin = &D_801DB4C0;
            angles.vx = angles.vz = 0;
            for (; i < 4; i++) {
                angle += 0x200 + rand() % 0x200;
                angles.vy = angle;
                RotMatrix(&angles, &rotation);
                ApplyMatrixLV(&rotation, &D_801C3488, &direction);
                radius = effect->Scale + rand() % (effect->Scale >> 1);
                target.vx = effect->Pos.vx + ((radius * direction.vx) >> 12);
                target.vy = effect->Pos.vy + rand() % effect->Range - (effect->Range >> 1);
                target.vz = effect->Pos.vz + ((radius * direction.vz) >> 12);
                spawn = (BeastParticleData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0550)];
                *(Block*)&spawn->Pos = *(Block*)origin;
                spawn->Pos.pad = (rand() % 2) << 11;
                spawn->Velocity.vx = ((target.vx - origin->vx) / 6) * 2;
                spawn->Velocity.vy = (target.vy - origin->vy) / 6;
                spawn->Velocity.vz = ((target.vz - origin->vz) / 6) * 2;
                spawn->Velocity.pad = rand() % 7 + i;
                spawn->Rotation = rand() % 0x1000;
                spawn->DepthBias = rand() % 320 + 0x100;
                spawn->Scale = 0x1A00;
                radius = rand() % 1280 + 0xD00;
                spawn->Scale = ((spawn->Scale * radius) >> 12) / 20;
                spawn->Range = spawn->Scale * 6;
                spawn->Counter = 0;
                spawn->Index = D_801DB4C8;
                D_801DB4CC[D_801DB4C8].vx = rand() % 0x1000;
                D_801DB4CC[D_801DB4C8].vz = rand() % 0x1000;
                D_801DB4C8++;
            }
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801DB4C0), 0x14D);
        }
        brightness = 0;
        frame = effect->AnimationFrame;
        if (frame < 8) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
        } else if (frame < 16) {
            brightness = (frame - 8) * 384;
        } else if (frame < 66) {
            brightness = 0xC00;
        } else {
            brightness = 0xC00 - (frame - 66) * 384;
        }
        if (effect->AnimationFrame == 62) {
            i = 0;
            unitMask = 1;
            for (; i < 10; i++) {
                if (D_801DB4B8 & (unitMask << i)) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 74) {
            brightness = 0;
            effect->StartFrame = -1;
        }
        *intensity = brightness;
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1320(void) {
    Lv5DeathData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    BattleGetPartPosition(D_801DB4BC, g_BattleModels[D_801DB4BC].boneIndices[0], &D_801DB4C0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D5C)];
    BattleEntityGetCenter(D_801DB4B8, &effect->Pos);
    effect->Pos.vy = -0x380;
    effect->unk18 = 0x700;
    effect->unk1A = 0x1C0;
}

void func_801B13EC(s32 targetMask, s32 callbackArg) {
    D_801DB4B4 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1488, 0, 0, 0);
    BattleEffectRegister(func_801B1320);
    D_801DB4B8 = targetMask;
    D_801DB4BC = callbackArg;
    D_801DB4C8 = 0;
    D_801DB54C = 0;
}
