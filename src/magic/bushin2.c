//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"
#include <psxsdk/inline_o.h>
extern EffectModel D_801D8A00;
typedef struct {
    SVECTOR rootTrans;
    char padding[0xB9C - sizeof(SVECTOR)];
} BushinModelPosition;
extern s16 D_801F3390;
extern SVECTOR D_801F3398;
extern u_long D_801B378C;
extern u8 D_801517F0[];
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u8 D_800FAFDC;
void func_801B20A4(void);
#ifdef PLATFORM_PSYZ
// the original calls it before its definition, with no declaration
static s16 func_801B34BC(void);
#endif
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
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
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Choco0Data;
typedef struct {
    /* 0x000 */ u16 span;
    /* 0x002 */ char pad002[0x17];
    /* 0x019 */ u8 part;
    /* 0x01A */ char pad01A[0x1F - 0x1A];
    /* 0x01F */ u8 unk1F;
    /* 0x020 */ char pad020[4];
    /* 0x024 */ u8 handPart;
    /* 0x025 */ char pad025[0x150 - 0x25];
    /* 0x150 */ s16 positionSide;
    /* 0x152 */ char pad152[2972 - 0x152];
} BushinPartEntry;
extern BushinPartEntry D_801518F6[];
typedef struct {
    char pad00[0xC];
    u16 flags;
    char pad0E[0x74 - 0xE];
} BushinActorFlags;
typedef struct {
    s16 r;
    s16 g;
    s16 b;
} BushinFlashColor;
extern BushinActorFlags D_80151200[];
extern u8 D_800F8380;
extern MATRIX D_800FA6E0[][2];
extern s16 D_801DB1F4[16];
extern s16 D_801DB214[16];
extern u16 D_801DB234[16];
extern u16 D_801DB254[16];
extern u16 D_801DB274[16];
extern u16 D_801DB294[16];
extern u16 D_801DB2B4[16];
extern u16 D_801DB2D4[16];
extern BushinFlashColor D_801DB2F4[];
extern s16 D_801DB34E;
extern s16 D_801DB350;
extern SVECTOR D_801DB374;
extern SVECTOR D_801DB37C;
extern s16 D_801DB384;
extern s16 D_801DB388;
void BattleSpawnBlinkEffect(MATRIX* matrix, s16 duration, u32 color, s32 mode, s32 frames);
#define BUSHIN_MODEL_POSITION(index) (((BushinModelPosition*)&g_BattleModels[0].rootTrans)[index].rootTrans)

extern void* D_801DB058[2];
extern u16 D_801DB160[2];
extern u16 D_801DB154;
extern s32 D_801D8728;
extern s32 D_801D87F0;
extern void* D_80163C74;
extern void* D_801F338C;
extern Choco0Data g_BattleEffectSlots[];
extern MATRIX D_801DB354;
extern Choco0Data D_801F33A0[];
extern u16 D_801F4CA0;
extern s16 D_801DB054;
extern u16 D_801DB146;
extern s16 D_801DB1F2;
extern SVECTOR D_801DB0C8;
extern VECTOR D_801DB0B8;
extern SVECTOR D_801DB0F0;
extern VECTOR D_801DB0E0;
extern ModelRenderDesc D_801DB0D0;
extern ModelRenderDesc D_801DB0A8;
extern VECTOR D_801DB090;
extern ModelRenderDesc D_801DB080;
extern s16 D_801DB1CA;
extern s16 D_801DB1C2;
extern s32 D_801DB1D0;
extern s32 D_801DB1D8;
extern s16 D_801DB1A2;
extern s16 D_801DB19A;
extern s32 D_801DB1A8;
extern s32 D_801DB1B0;
extern s16 D_801DB07A;
extern s16 D_801DB06A;
extern s16 D_801F3394;
extern ModelRenderDesc D_801DB128;
extern s32 D_801DB138;
extern s16 D_801DB176;
extern s32 D_801DB180;
extern s32 D_801DB184;
extern s32 D_801DB18C;
void func_801B1580(s16 scale);
void func_801B352C(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0008(s32 targetMask, s32 callbackArg) {
    func_801B352C(targetMask, callbackArg);
    return &D_801D8A00;
}

static void func_801B0030(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F338C = D_801DB058[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static MATRIX* func_801B0094(SVECTOR* pos, SVECTOR* rot, s16 scale) {
    VECTOR size;
    RotMatrixYXZ(rot, &D_801DB354);
    size.vx = size.vy = size.vz = scale;
    ScaleMatrix(&D_801DB354, &size);
    D_801DB354.t[0] = pos->vx;
    D_801DB354.t[1] = pos->vy;
    D_801DB354.t[2] = pos->vz;
    SetRotMatrix(&D_801DB354);
    SetTransMatrix(&D_801DB354);
    return &D_801DB354;
}

void func_801B0144(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    Choco0Data* effect;
    s16* frameSlot;
    s32 scaleValue;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&effect->u.velocity, &rotation);
    scaleValue = effect->unk18 * effect->unk1A / 100;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801DB06A;
    *frameSlot = effect->AnimationFrame * 0x199;
    D_801F338C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        effect->unk1A += (0x64 - effect->unk1A) / effect->Scale;
        if (nextFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B02F0(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    Choco0Data* effect;
    s32 scaleValue;
    s16 nextFrame;
    s16* angleSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&effect->u.velocity, &matrix);
    scaleValue = effect->unk18 * effect->unk1A / 150;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    angleSlot = &D_801DB07A;
    *angleSlot = effect->AnimationFrame * 0x111;
    D_80163C74 = func_800D29D4((ModelRenderDesc*)((u8*)angleSlot - 0xA), g_cDb->unk70, 0xC, D_80163C74);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->unk1A += (0x96 - effect->unk1A) / effect->Scale;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0494(void) {
    MATRIX matrix;
    MATRIX view;
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->u.velocity, &matrix);
    D_801DB090.vz = (rsin(effect->AnimationFrame * 204) * effect->unk18) >> 12;
    ScaleMatrix(&matrix, &D_801DB090);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801F338C = func_800D29D4(&D_801DB080, g_cDb->unk70, 12, D_801F338C);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B060C(void) {
    MATRIX rotation;
    s32 unused[8];
    s32 flag;
    Choco0Data* effect;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)rotation.t, &flag);
    D_801DB0C8.vz = (u16)effect->Scale;
    RotMatrixYXZ(&D_801DB0C8, &rotation);
    D_801DB0B8.vx = ((rsin(effect->AnimationFrame << 8) * 127) << 8) >> 12;
    ScaleMatrix(&rotation, &D_801DB0B8);
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    SetFarColor(0, 0, 0);
    D_801F338C = func_800D29D4(&D_801DB0A8, (u32**)g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0740(void) {
    MATRIX rotation;
    s32 unused[8];
    s32 flag;
    Choco0Data* effect;
    s16 nextFrame;
    u16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)rotation.t, &flag);
    D_801DB0F0.vz = (u16)effect->Scale;
    RotMatrixYXZ(&D_801DB0F0, &rotation);
    D_801DB0E0.vx = ((rsin(effect->AnimationFrame << 8) * 127) << 8) >> 12;
    D_801DB0E0.vy = effect->unk18;
    ScaleMatrix(&rotation, &D_801DB0E0);
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    SetFarColor(0, 0, 0);
    D_801DB0D0.color = 0x1000 - ((rsin(effect->AnimationFrame << 8) << 12) >> 12);
    D_801F338C = func_800D29D4(&D_801DB0D0, (u32**)g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        scale = (u16)effect->Scale + 0x60;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        effect->Scale = scale;
        if (nextFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void ReadGeomOffset(s32* x, s32* y);
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* matrix);
extern ModelRenderDesc D_801DB0F8;
extern s32 D_801DB10C;

void func_801B08B4(void) {
    MATRIX rotation;
    MATRIX transform;
    SVECTOR angles;
    s32 geomX;
    s32 geomY;
    Choco0Data* effect;
    s16 nextFrame;
    s32* scale;

    effect = &D_801F33A0[(s16)D_801F4CA0];
    ReadGeomOffset(&geomX, &geomY);
    SetGeomOffset(0xA0, 0x5A);
    BattleMatrixFromDirection(&effect->u.velocity, &transform);
    angles.vx = -0x400;
    angles.vy = (u16)effect->Scale + 0x400;
    angles.vz = 0;
    RotMatrix(&angles, &rotation);
    MulMatrix0(&transform, &rotation, &rotation);
    scale = &D_801DB10C;
    *scale = effect->unk18;
    ScaleMatrix(&rotation, (VECTOR*)(scale - 1));
    rotation.t[0] = (s32)effect->Pos.vx;
    rotation.t[1] = (s32)effect->Pos.vy;
    rotation.t[2] = (s32)effect->Pos.vz;
    SetRotMatrix(&rotation);
    SetTransMatrix(&rotation);
    SetFarColor(0, 0, 0);
    D_801F338C = func_800D29D4(&D_801DB0F8, g_cDb->unk4070, 1, D_801F338C);
    SetGeomOffset(geomX, geomY);
    if (D_80062D98 == 0) {
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->u.velocity.vz;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xC) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801B0000;
extern s16 D_801DB118;
extern s8 D_801DB120;
extern s8 D_801DB121;
extern s8 D_801DB122;

void func_801B0A30(void) {
    s32 unused[8];
    SVECTOR rotation;
    s32 stackRemainder[2];
    Choco0Data* effect;
    Choco0Data* particle;
    s8* red;
    s16 animationFrame;
    s16 particleCount;
    s16 nextFrame;
    s8 firstIntensity;
    s8 secondIntensity;
    s32 i;
    s32 particleOffset;
    s32 randomValue;
    s32 angle;
    s32 radius;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation = D_801B0000;
    rotation.vz = -effect->AnimationFrame * 0x20;
    func_801B0094(&effect->Pos, &rotation, 0x4000);
    red = &D_801DB120;
    firstIntensity = D_801DB118 * 8;
    D_801DB122 = firstIntensity;
    D_801DB121 = firstIntensity;
    *red = firstIntensity;
    D_801F338C = func_800D4D90((SpriteRenderDesc*)(red - 4), (u32**)g_cDb->unk4070, 1, D_801F338C);
    animationFrame = effect->AnimationFrame;
    rotation.vz = animationFrame * 0x20;
    func_801B0094(&effect->Pos, &rotation, 0x3000);
    secondIntensity = D_801DB118 * 8;
    D_801DB122 = secondIntensity;
    D_801DB121 = secondIntensity;
    *red = secondIntensity;
    D_801F338C = func_800D4D90((SpriteRenderDesc*)(red - 4), (u32**)g_cDb->unk4070, 1, D_801F338C);
    i = 0;
    if (D_80062D98 == 0) {
        particleCount = 8 - ((rsin((effect->AnimationFrame * 0xE) + 0x400) * 8) >> 12);
        if (particleCount > 0) {
            do {
                particleOffset = ((s32)(s16)func_801B34BC() << 16) >> 11;
                particle = (Choco0Data*)((u8*)D_801F33A0 + particleOffset);
                particle->Pos.vz = 0x36B0;
                particle->Pos.vx = 0;
                particle->Pos.vy = 0;
                particle->u.velocity.vz = -0x4B0;
                particle->unk18 = (effect->AnimationFrame * 0x78) + 0x800;
                randomValue = rand();
                angle = randomValue % 0x1000;
                particle->Scale = angle;
                radius = (rand() % 500) + 0x1F4;
                particle->Pos.vx = (u16)particle->Pos.vx + ((rcos(angle) * radius) >> 12);
                particle->Pos.vy = (u16)particle->Pos.vy + ((rsin(angle) * radius) >> 12);
                i++;
            } while (i < particleCount);
        }
        if (effect->AnimationFrame < 0x10) {
            D_801DB118 = (u16)D_801DB118 + 1;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x55) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D34(void) {
    struct {
        char pad[0x40];
        u16 pos[4];
    } local;
    u16* pos;
    Choco0Data* effect;
    Choco0Data* fx;

    pos = local.pos;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleGetPartPosition(D_801F3394, D_801518F6[D_801F3394].unk1F, (SVECTOR*)pos);
    pos[1] -= 0x2BC;
    BattleSetBillboardMatrix((SVECTOR*)pos, effect->unk18, 200);
    SetFarColor(0, 0, 0);
    D_801F338C = func_800D29D4(&D_801DB128, g_cDb->unk70, 12, D_801F338C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 10) {
            effect->unk18 = effect->unk18 * 192 / 256;
            D_801DB138++;
        } else if (effect->AnimationFrame < 0x1C) {
            fx = &g_BattleEffectSlots[BattleEffectRegister(func_801B060C)];
            fx->Pos.vx = pos[0];
            fx->Pos.vy = pos[1];
            fx->Pos.vz = pos[2];
            fx->Scale = rand() % 0x1000;
        }
        if (effect->AnimationFrame >= 0x20) {
            effect->unk18 = effect->unk18 * 224 / 256;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F3C(void) {
    Choco0Data* effect;
    u16* frameSlot;
    s16 animFrame;
    s32 unused[16];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, 0);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801DB146;
    *frameSlot = effect->unk1A;
    D_801F338C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 2 || (effect->unk18 = (u16)effect->unk18 + 0x2000, effect->AnimationFrame >= 2)) {
            effect->unk1A = (u16)effect->unk1A + 0x2A8;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B103C(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, 0);
    frameSlot = &D_801DB154;
    *frameSlot = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->u.velocity.vx;
        effect->Pos.vy += effect->u.velocity.vy;
        effect->Pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vx = effect->u.velocity.vx * 192 / 256;
        effect->u.velocity.vy = effect->u.velocity.vy * 192 / 256;
        effect->u.velocity.vz = effect->u.velocity.vz * 192 / 256;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == D_801D87F0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B118C(u16* src, s16 scale, s16 vy, s16 count) {
    Choco0Data* effect;
    s16 i;
    s16 angle;
    s32 r;

    for (i = 0; i < count; i++) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B103C)];
        effect->Pos.vx = src[0];
        effect->Pos.vy = src[1];
        effect->Pos.vz = src[2];
        angle = rand() % 4096;
        effect->u.velocity.vx = (rsin(angle) * scale) >> 12;
        effect->u.velocity.vz = (rcos(angle) * scale) >> 12;
        r = rand();
        effect->u.velocity.vy = vy;
        effect->unk18 = r % 6144 + 4096;
    }
}

static void func_801B12E4(void) {
    Choco0Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, effect->unk18, 0);
    D_801DB160[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801DB160 - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D8728) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B139C(void) {
    Choco0Data* effect;
    Choco0Data* fx;
    u16 span;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        fx = &g_BattleEffectSlots[BattleEffectRegister(func_801B12E4)];
        BattleGetPartPosition(effect->TargetIndex, D_801518F6[effect->TargetIndex].part, &fx->Pos);
        span = D_801518F6[effect->TargetIndex].span;
        fx->Pos.vx += 2 * (rand() % (s16)span) - span;
        fx->Pos.vy += 2 * (rand() % (s16)span) - span;
        fx->Pos.vz += 2 * (rand() % (s16)span) - span;
        fx->unk18 = effect->unk18;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == effect->Scale) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1580(s16 scale) {
    SVECTOR corners[4];
    POLY_FT4* primitive;
    s32 interp;
    s32 flag;
    s32 angle;
    s32 color;
    s32 depth;
    s16 i;
    u16 tpage;
    u16 clut;
    u8 textureU;
    s32 nextU;
    u8 bottomU;

    tpage = GetTPage(0, 1, 0x340, 0);
    clut = GetClut(0x80, 0x1E5);
    color = scale | (scale << 8) | (scale << 16);
    primitive = D_801F338C;
    for (i = 0; i < 0x20; i++) {
        angle = (s16)i << 7;
        corners[0].vx = corners[2].vx = (u32)(rsin(angle) * 0x19) >> 10;
        corners[0].vz = corners[2].vz = (u32)(rcos(angle) * 0x19) >> 10;
        angle = i + 1;
        angle <<= 7;
        corners[1].vx = corners[3].vx = (u32)(rsin(angle) * 0x19) >> 10;
        corners[1].vz = corners[3].vz = (u32)(rcos(angle) * 0x19) >> 10;
        corners[0].vy = corners[1].vy = -0x190;
        corners[2].vy = corners[3].vy = 0;
        depth = RotTransPers4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&primitive->x0,
                              (long*)&primitive->x1, (long*)&primitive->x2, (long*)&primitive->x3, &interp, &flag);
        if (depth > 0) {
            textureU = i * 8;
            nextU = i * 8 + 8;
            primitive->tag = 0x09000000;
            PSYZ_TAG_WORD(primitive, 0x09000000);
            *(u32*)&primitive->r0 = color | 0x2E000000;
            primitive->u1 = nextU;
            primitive->u2 = textureU;
            primitive->u0 = textureU;
            if (primitive->u1 == 0) {
                bottomU = 0xFF;
            } else {
                bottomU = nextU;
            }
            primitive->v1 = 0x80;
            primitive->v0 = 0x80;
            primitive->u3 = bottomU;
            primitive->u1 = bottomU;
            primitive->v3 = 0xFF;
            primitive->v2 = 0xFF;
            primitive->tpage = tpage;
            primitive->clut = clut;
            addPrim(&g_cDb->unk70[depth >> 2], primitive);
            primitive++;
        }
    }
    D_801F338C = primitive;
}

void func_801B1818(void) {
    MATRIX rotation;
    MATRIX modelView;
    Choco0Data* effect;
    MATRIX* worldView;
    VECTOR* scale;
    s16* angleSlot;
    s16* scaleSlot;
    SVECTOR* rotationVector;
    s32 frame;
    s16 nextFrame;

    angleSlot = &D_801DB176;
    rotationVector = (SVECTOR*)((u8*)angleSlot - 2);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scaleSlot = (s16*)&D_801DB18C;
    scale = (VECTOR*)((u8*)&D_801DB180 - 4);
    rotationVector->vy = effect->AnimationFrame * 0x80;
    RotMatrix(rotationVector, &rotation);
    D_801DB184 = 0x6000;
    scale->vx = 0x6000;
    ScaleMatrix(&rotation, scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    worldView = &g_BattleWorldView.m;
    CompMatrix(worldView, &rotation, &modelView);
    SetRotMatrix(&modelView);
    SetTransMatrix(&modelView);
    func_801B1580(*scaleSlot);
    frame = effect->AnimationFrame;
    rotationVector->vy = frame * 0xC4;
    RotMatrix(rotationVector, &rotation);
    D_801DB184 = 0x7000;
    scale->vx = 0x7000;
    ScaleMatrix(&rotation, scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(worldView, &rotation, &modelView);
    SetRotMatrix(&modelView);
    SetTransMatrix(&modelView);
    func_801B1580(*scaleSlot);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame < 0x14) {
            D_801DB180 += (0x14 - frame) * 0x64;
        }
        if (effect->AnimationFrame < 0x30) {
            func_801B118C((u16*)&effect->Pos, 0x258, -0x64, 4);
        }
        if (effect->AnimationFrame >= 0x34) {
            D_801DB18C -= 0x10;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1A70(void) {
    MATRIX matrix;
    MATRIX modelView;
    Choco0Data* effect;
    s16* angleSlot;
    s16* frameSlot;
    VECTOR* scaleVec;
    s16 nextFrame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angleSlot = &D_801DB1A2;
    *angleSlot = effect->AnimationFrame * 0x80;
    RotMatrix((SVECTOR*)((u8*)angleSlot - 2), &matrix);
    scale = ((rsin(effect->AnimationFrame * 0x40) * 0x7F) << 8) >> 12;
    scaleVec = (VECTOR*)&D_801DB1A8;
    D_801DB1B0 = scale;
    scaleVec->vx = scale;
    ScaleMatrix(&matrix, scaleVec);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &modelView);
    SetRotMatrix(&modelView);
    SetTransMatrix(&modelView);
    frameSlot = &D_801DB19A;
    *frameSlot = (u32)rsin(effect->AnimationFrame << 7) >> 5;
    D_801F338C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        func_801B118C((u16*)&effect->Pos, 0x258, -100, 1);
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1BD0(void) {
    MATRIX rotation;
    MATRIX matrix;
    Choco0Data* effect;
    s16* rotSlot;
    s16* frameSlot;
    VECTOR* scale;
    s32 scaleValue;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotSlot = &D_801DB1CA;
    *rotSlot = effect->AnimationFrame * 0x80;
    RotMatrix((SVECTOR*)((u8*)rotSlot - 2), &rotation);
    scaleValue = (rsin(effect->AnimationFrame * 0x40) * effect->unk18) >> 12;
    scale = (VECTOR*)&D_801DB1D0;
    D_801DB1D8 = scaleValue;
    scale->vx = scaleValue;
    ScaleMatrix(&rotation, scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801DB1C2;
    *frameSlot = effect->AnimationFrame * 0x100;
    D_801F338C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

extern u16 D_801DB1EA;
extern u16 D_801DB1F0;

void func_801B1D2C(void) {
    // Unused stack space keeps the output position at the target stack offset.
    s32 unused[16];
    SVECTOR position;
    Choco0Data* effect;
    Choco0Data* particle;
    u16* frameSlot;
    s32 z;
    s16 positionSide;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleGetPartPosition(D_801F3394, D_801518F6[D_801F3394].unk1F, &position);
    z = position.vz;
    positionSide = D_801518F6[D_801F3394].positionSide;
    if (positionSide == 0) {
        z += 0x1F4;
    } else {
        z -= 0x1F4;
    }
    position.vz = z;
    position.vy += 0x2BC;
    BattleSetBillboardMatrix(&position, effect->unk18, 0xC8);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801DB1EA;
    *frameSlot = D_801DB1F0;
    D_801F338C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801F338C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xA) {
            effect->unk18 += (s16)(0xA - effect->AnimationFrame) * 0x14;
        }
        if (effect->AnimationFrame < 0x1C) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0740)];
            particle->Pos.vx = position.vx;
            particle->Pos.vy = position.vy;
            particle->Pos.vz = position.vz;
            particle->Scale = rand() % 0x1000;
            particle->unk18 = (rand() % 0x1000) + 0x2000;
        }
        if (effect->AnimationFrame >= 0x20) {
            effect->unk18 += (s16)(0x28 - effect->AnimationFrame) * 0xC8;
            D_801DB1F0 += 0x200;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1FC8(void) {
    Choco0Data* effect;
    s32 angle;
    s32 clamped;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = (void*)func_800C4FC8(D_801DB1F2, D_801DB1F2, D_801DB1F2);
    if (D_80062D98 == 0) {
        angle = ((rsin(102 * effect->AnimationFrame) * 3) << 7) >> 12;
        D_801DB1F2 = angle;
        clamped = (s16)angle;
        if (clamped >= 0x100) {
            clamped = 0xFF;
        }
        D_801DB1F2 = clamped;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B20A4(void) {
    MATRIX matrix;
    SVECTOR rotation;
    SVECTOR position;
    struct {
        s32 flag;
        s32 unused[6]; // The original reserves six words after the projection flag.
    } projection;
    Choco0Data* effect;
    Choco0Data* particle;
    SVECTOR* modelPositions;
    SVECTOR* targetPosition;
    SVECTOR* casterPosition;
    SVECTOR* modelRotation;
    SVECTOR* source;
    s16* event;
    u16 eventTarget;
    u16 eventIndex;
    s16 radius;
    s16 count;
    s16 nextFrame;
    s16 randomRadius;
    s16 i;
    u16 targetZ;
    s16 target;
    s32 angleStep;
    s32 step;
    s32 direction;
    s32 product;
    s32 cosineProduct;
    s32 particleProduct;
    s32 rotationZ;
    s32 positionOffset;
    s32 entrySize;
    u16 targetDepth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 0x45) < 3) {
            g_BattleModels[D_801F3394].rootTrans.vx += (u16)effect->u.velocity.vx;
            g_BattleModels[D_801F3394].rootTrans.vz += (u16)effect->u.velocity.vz;
            func_801B118C((u16*)&BUSHIN_MODEL_POSITION(D_801F3394), 0xC8, -0x64, 2);
        }
        if (effect->AnimationFrame == 0x45) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
            g_AkaoCmd.params[1] = 0x1A;
            AkaoExec();
        }
        if (effect->AnimationFrame == 0x12 || effect->AnimationFrame == 0xB9 || effect->AnimationFrame == 0xF5) {
            D_80151200[D_801F3394].flags |= 2;
        }
        if (effect->AnimationFrame == 0x3C || effect->AnimationFrame == 0xEB || effect->AnimationFrame == 0x10E) {
            D_80151200[D_801F3394].flags &= 0xFFFC;
        }
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1818)];
            BattleGetPartPosition(D_801F3394, D_801518F6[D_801F3394].part, &particle->Pos);
            particle->Pos.vy = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
            g_AkaoCmd.params[1] = 0x28E;
            AkaoExec();
        }
        if (effect->AnimationFrame == 0x14) {
            g_BattleEffectSlots[BattleEffectRegister(func_801B0D34)].unk18 = 0x6000;
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
            g_AkaoCmd.params[1] = 0x188;
            AkaoExec();
        }
        if (effect->AnimationFrame == 0x1E) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
        }
        count = effect->AnimationFrame;
        if (count == 0xB9) {
            g_BattleEffectSlots[BattleEffectRegister(func_801B1D2C)].unk18 = 0x80;
            if (effect->AnimationFrame == count) {
                g_AkaoCmd.opcode = 0x28;
                g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
                g_AkaoCmd.params[1] = 0x241;
                AkaoExec();
            }
        }
        if (effect->AnimationFrame == 0xDB) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
            g_AkaoCmd.params[1] = 0x189;
            AkaoExec();
        }
        if (effect->AnimationFrame == 0xAB) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1A70)];
            BattleGetPartPosition(D_801F3394, D_801518F6[D_801F3394].part, &particle->Pos);
            particle->Pos.vy = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&BUSHIN_MODEL_POSITION(D_801F3394));
            g_AkaoCmd.params[1] = 0x30;
            AkaoExec();
        }
        if ((u32)((u16)effect->AnimationFrame - 0xAB) < 10) {
            BattleGetPartPosition(D_801F3394, D_801518F6[D_801F3394].handPart, &position);
            func_801B118C((u16*)&position, 0x64, 0x64, 1);
        }
        if (effect->AnimationFrame == 0xA9) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A30)];
            particle->Pos.vy = -0x3E8;
            particle->Pos.vx = 0;
            particle->Pos.vz = 0x3E80;
        }
        if (effect->AnimationFrame == 0xFA) {
            BattleEffectRegister(func_801B1FC8);
        }
        if (D_801DB34E < 15 && effect->AnimationFrame == D_801DB1F4[D_801DB34E] + 0x2A) {
            target = D_801517F0[D_801DB34E];
            modelPositions = &g_BattleModels[0].rootTrans;
            targetPosition = (SVECTOR*)((u8*)modelPositions + target * (s32)sizeof(BattleModel));
            D_801DB374.vx = targetPosition->vx;
            D_801DB374.vy = targetPosition->vy;
            targetZ = targetPosition->vz;
            D_801DB388 = target;
            D_801DB374.vz = targetZ;
            if ((s16)targetZ < effect->Pos.vz) {
                D_801DB384 = 0;
            } else {
                D_801DB384 = 0x800;
            }
            radius = D_801518F6[D_801DB388].span + 0x5DC;
            product = rsin(D_801DB384) * (s16)radius;
            source = &D_801DB37C;
            source->vy = 0;
            source->vx = (u16)D_801DB374.vx + (product >> 12);
            cosineProduct = rcos(D_801DB384) * radius;
            targetDepth = D_801DB374.vz;
            targetDepth += cosineProduct >> 12;
            D_801DB37C.vz = targetDepth;
            casterPosition = &BUSHIN_MODEL_POSITION(D_801F3394);
            casterPosition->vx = source->vx;
            casterPosition->vy = D_801DB37C.vy;
            casterPosition->vz = D_801DB37C.vz;
            modelRotation = &BUSHIN_MODEL_POSITION(D_801F3394) - 1;
            modelRotation->vx = 0;
            modelRotation->vz = 0;
            modelRotation->vy = D_801DB384;
            D_801DB350 = D_801DB214[D_801DB34E] - D_801DB1F4[D_801DB34E];
            BattleSpawnBlinkEffect(
                D_800FA6E0[D_801F3394], 0x320, 0x208020, 4, D_801DB1F4[D_801DB34E + 1] - D_801DB1F4[D_801DB34E]);
            BattleGetPartPosition(D_801F3394, D_801518F6[D_801F3394].handPart, &position);
            func_801B118C((u16*)&position, 0xC8, -0x64, 4);
        }
        if (D_801DB350 > 0) {
            D_801DB350--;
            if (D_801DB350 == 0) {
                event = BattleEventQueuePush(10);
                eventTarget = D_801DB388;
                eventIndex = D_801DB34E;
                event[0] = eventTarget;
                event[8] = eventIndex;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B139C)];
                particle->TargetIndex = D_801DB388;
                particle->unk18 = D_801DB274[D_801DB34E];
                particle->Scale = D_801DB294[D_801DB34E];
                i = 0;
                if (D_801DB34E != 14) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0144)];
                    BattleGetPartPosition(D_801DB388, D_801518F6[D_801DB388].part, &particle->Pos);
                    entrySize = sizeof(s16);
                    radius = *(u16*)((u8*)D_801DB254 + D_801DB34E * entrySize);
                    if ((s16)D_801DB254[D_801DB34E] == -1) {
                        rotation.vx = 0x400;
                        rotation.vy = 0;
                        rotation.vz = 0;
                    } else {
                        rotation.vx = 0;
                        rotation.vz = radius;
                        rotation.vy = D_801DB384;
                    }
                    particle->u.velocity.vx = rotation.vx;
                    particle->u.velocity.vy = rotation.vy;
                    particle->u.velocity.vz = rotation.vz;
                    particle->unk18 = D_801DB234[D_801DB34E];
                    particle->unk1A = 0;
                    particle->Scale = 4;
                    entrySize = sizeof(s16);
                    count = *(u16*)((u8*)D_801DB2B4 + D_801DB34E * entrySize);
                    if ((s16)D_801DB2B4[D_801DB34E] > 0) {
                        count <<= 1;
                        step = 0x1000 / (s16)count;
                        i = 0;
                        // Label loop: structured loops hoist the signed count conversion.
                        if (i < (s16)count) {
                            angleStep = step;
                        spawnParticle:
                            randomRadius = rand() % 200 + 200;
                            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0494)];
                            BattleGetPartPosition(D_801DB388, D_801518F6[D_801DB388].part, &particle->Pos);
                            direction = i * angleStep;
                            particleProduct = rsin(direction) * randomRadius;
                            position.vy = 0;
                            position.vx = particleProduct >> 12;
                            position.vz = (rcos(direction) * randomRadius) >> 12;
                            RotMatrix(&rotation, &matrix);
                            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                            SetRotMatrix(&matrix);
                            SetTransMatrix(&matrix);
                            RotTransSV(&position, &particle->u.velocity, &projection.flag);
                            particle->unk18 = rand() % 0x6000 + 0x2000;
                            i++;
                            if (i < (s16)count) {
                                goto spawnParticle;
                            }
                        }
                    }
                    entrySize = sizeof(s16);
                    radius = *(u16*)((u8*)D_801DB2D4 + D_801DB34E * entrySize);
                    if ((s16)D_801DB2D4[D_801DB34E] > 0) {
                        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1BD0)];
                        BattleGetPartPosition(D_801DB388, D_801518F6[D_801DB388].part, &particle->Pos);
                        particle->Pos.vy = 0;
                        particle->unk18 = radius;
                    }
                    if (D_801DB34E < 14) {
                        if (D_801DB34E == 13) {
                            D_800F8380 |= 7;
                        } else {
                            D_800F5B70 = D_801DB2F4[D_801DB34E].r;
                            D_800F5B71 = D_801DB2F4[D_801DB34E].g;
                            D_800F5B72 = D_801DB2F4[D_801DB34E].b;
                        }
                    }
                    positionOffset = 0x28;
                    g_AkaoCmd.opcode = 0x28;
                    g_AkaoCmd.params[0] = BattlePositionToStereoPan(
                        (SVECTOR*)((u8*)&g_BattleModels[D_801F3394].stageMatrix + positionOffset));
                    g_AkaoCmd.params[1] = 0x13C;
                    AkaoExec();
                    g_AkaoCmd.opcode = 0x29;
                    g_AkaoCmd.params[0] = BattlePositionToStereoPan(
                        (SVECTOR*)((u8*)&g_BattleModels[D_801F3394].stageMatrix + positionOffset));
                    g_AkaoCmd.params[1] = 0x1B;
                    AkaoExec();
                } else {
                    for (; i < 4;) {
                        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B02F0)];
                        BattleGetPartPosition(D_801DB388, D_801518F6[D_801DB388].part, &particle->Pos);
                        rotationZ = (s32)(i << 16) >> 7;
                        i++;
                        particle->u.velocity.vz = rotationZ;
                        particle->u.velocity.vx = 0;
                        particle->u.velocity.vy = 0;
                        particle->unk18 = D_801DB234[14];
                        particle->unk1A = 0;
                        particle->Scale = 6;
                    }
                    for (i = 0; i < (s16)D_801DB2B4[14]; i++) {
                        particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0494)];
                        BattleGetPartPosition(D_801DB388, D_801518F6[D_801DB388].part, &particle->Pos);
                        position.vx = 0;
                        position.vy = 0;
                        position.vz = rand() % 200 + 400;
                        rotation.vx = rand() % 0x1000;
                        rotation.vy = rand() % 0x1000;
                        rotation.vz = 0;
                        RotMatrix(&rotation, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&position, &particle->u.velocity, &projection.flag);
                        particle->unk18 = rand() % 0x2000 + 0x6000;
                    }
                    positionOffset = 0x28;
                    g_AkaoCmd.opcode = 0x28;
                    g_AkaoCmd.params[0] = BattlePositionToStereoPan(
                        (SVECTOR*)((u8*)&g_BattleModels[D_801F3394].stageMatrix + positionOffset));
                    g_AkaoCmd.params[1] = 0x285;
                    AkaoExec();
                    g_AkaoCmd.opcode = 0x29;
                    g_AkaoCmd.params[0] = BattlePositionToStereoPan(
                        (SVECTOR*)((u8*)&g_BattleModels[D_801F3394].stageMatrix + positionOffset));
                    g_AkaoCmd.params[1] = 0x22A;
                    AkaoExec();
                }
                if (D_801DB34E >= 5) {
                    particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F3C)];
                    BattleGetPartPosition(D_801DB388, D_801518F6[D_801DB388].part, &particle->Pos);
                    particle->unk18 = 0x3000;
                    particle->unk1A = 0;
                }
                D_801DB34E++;
            }
        }
        if (effect->AnimationFrame == 0x109) {
            D_800F5B74 = 0;
            D_800F8380 &= 0xF8;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x118) {
            D_801DB054 = 1;
            D_800FAFDC = 0;
            effect->StartFrame = -1;
        }
    }
}

static void func_801B3388(void) {
    Choco0Data* particle;
    Choco0Data* effect;

    particle = D_801F33A0;
    D_801F4CA0 = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        if (particle->StartFrame == 1) {
            func_801B08B4();
            if (particle->StartFrame == -1) {
                particle->StartFrame = particle->AnimationFrame = 0;
            }
        }
        particle++;
        D_801F4CA0++;
    } while ((s16)D_801F4CA0 < 200);
    if (D_801DB054 == 1) {
        effect->StartFrame = -1;
    }
}

static void func_801B3464(void) {
    Choco0Data* effect;
    s16 i;

    effect = D_801F33A0;
    for (i = 0; i < 200; i++) {
        effect->AnimationFrame = 0;
        effect->StartFrame = 0;
        effect++;
    }
    BattleEffectRegister(func_801B3388);
}

static s16 func_801B34BC(void) {
    Choco0Data* effect;
    s16 i;

    effect = D_801F33A0;
    for (i = 0; i < 200; i++, effect++) {
        if (effect->StartFrame == 0) {
            effect->StartFrame = 1;
            return i;
        }
    }
    func_800BBA84(6, -1, 0x40);
}

void func_801B352C(s32 targetMask, s32 callbackArg) {
    s32 unused[2]; // The original stack frame reserves two unused words.
    Choco0Data* effect;
    BushinModelPosition* models;
    s16 distance;
    u16 sourceZ;
    s32 targetZ;

    BattleEffectRegister(func_801B0030);
    BattleSetLoadTimToVram(&D_801B378C, 0, 0, 0);
    D_801F3390 = targetMask;
    D_801F3394 = callbackArg;
    BattleEntityGetCenter(targetMask, &D_801F3398);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B20A4)];
    models = (BushinModelPosition*)&g_BattleModels[0].rootTrans;
    effect->Pos.vx = models[callbackArg].rootTrans.vx;
    effect->Pos.vy = models[callbackArg].rootTrans.vy;
    effect->Pos.vz = models[callbackArg].rootTrans.vz;
    effect->u.velocity.vx = models[D_801517F0[0]].rootTrans.vx;
    effect->u.velocity.vy = models[D_801517F0[0]].rootTrans.vy;
    sourceZ = models[D_801517F0[0]].rootTrans.vz;
    effect->u.velocity.vz = sourceZ;
    distance = D_801518F6[D_801517F0[0]].span + 0x5DC;
    if ((s16)sourceZ < effect->Pos.vz) {
        targetZ = (s16)sourceZ + distance;
    } else {
        targetZ = (s16)sourceZ - distance;
    }
    effect->u.velocity.vz = targetZ;
    effect->u.velocity.vx = (effect->u.velocity.vx - effect->Pos.vx) / 4;
    effect->u.velocity.vz = (effect->u.velocity.vz - effect->Pos.vz) / 4;
    D_800F5B71 = 0;
    D_800F5B72 = 0;
    D_800F5B70 = 0x60;
    BattleFixedPointRampUpdateInit(0x1000, 0xA);
    D_800FAFDC = 1;
    func_801B3464();
}

INCLUDE_RODATA("asm/us/magic/nonmatchings/bushin2", D_801B0000);
