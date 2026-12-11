//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern CVECTOR D_800F5B70;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
void func_801B0904(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData; // size:0x20
void func_801B0CB4(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern s32 D_801C9704;
extern u16 D_801C9830[2];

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
extern u8 D_801C9EA8[2][0xC000];

void func_801B1128(s32 targetMask, s32 callbackArg);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Rot;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 Height;
    /* 0x1A */ s16 Width;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ char pad1E[2];
} AwaData; // size:0x20

void func_801B05E0(AwaData* effect);

extern AwaData g_BattleEffectSlots[];
extern u16 D_801C9844;
// The vy and vz of a scale vector. Its vx is the 4 bytes before, at the end of D_801C9844.
extern s32 D_801C984C[1];
extern s32 D_801C9850;
// The colour, tpage and clut of a model descriptor. Its first 10 bytes end D_801C9850.
extern s16 D_801C9862[3];
extern void* D_801E1EA8;
extern u_long D_801B1620[];
typedef struct {
    s16 Active;
    s16 Radius;
    s16 Angle;
    s16 Age;
} AwaParticle;
extern AwaParticle D_801C9868[];

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1128(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E1EA8 = D_801C9EA8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static void func_801B008C(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1000, 0);
    D_801C9830[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801C9830 - 8);
    D_801E1EA8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801E1EA8);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801C9704) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0148(s16 amplitude, s16 rotation, s16 step, s16 shade) {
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
    tpage = GetTPage(0, 1, 0x340, 0);
    clut = GetClut(0x80, 0x1E4);
    primitive = D_801E1EA8;
    for (i = 0; i < 32; i++) {
        startX = (rsin(rotation + i * step) * amplitude) >> 12;
        endX = (rsin(rotation + (i + 1) * step) * amplitude) >> 12;
        corners[0].vx = startX - 120;
        corners[1].vx = startX + 120;
        corners[2].vx = endX - 120;
        corners[3].vx = endX + 120;
        startV = (i * 15) << 4;
        corners[0].vy = corners[1].vy = startV / 32 - 120;
        endV = ((i + 1) * 15) << 4;
        corners[2].vy = corners[3].vy = endV / 32 - 120;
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
            primitive->u0 = primitive->u2 = 0;
            primitive->u1 = primitive->u3 = 0xF0;
            primitive->v0 = primitive->v1 = startV / 32;
            primitive->v2 = primitive->v3 = endV / 32;
            primitive->tpage = tpage;
            primitive->clut = clut;
            addPrim(&g_cDb->unk70[depth >> 2], primitive);
            primitive++;
        }
    }
    D_801E1EA8 = primitive;
}

void func_801B0148(s16 amplitude, s16 rotation, s16 step, s16 shade);
extern s16 D_801C9834;
extern s16 D_801C9836;

void func_801B0458(void) {
    AwaData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, D_801C9836, -0x3E8);
    func_801B0148(8, effect->unk16, 0x100, D_801C9834);
    effect->unk16 += 0x100;
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xF) {
            D_801C9834 += 0x10;
        }
        if (effect->AnimationFrame >= 0x21) {
            D_801C9836 -= 0x12C;
            D_801C9834 -= 0x1E;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

static AwaParticle* func_801B0560(void) {
    s16 i;

    for (i = 0; i < 200; i++) {
        if (D_801C9868[i].Active == 0) {
            D_801C9868[i].Active = 1;
            D_801C9868[i].Age = 0;
            return &D_801C9868[i];
        }
    }
    return NULL;
}

extern CVECTOR D_801C983C;

void func_801B05E0(AwaData* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag[2]; // The stack reserves unused bytes after the GTE flag.
    s16 i;
    s16 brightness;
    s16 scale;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->unk14;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    i = 0;
    do {
        if (D_801C9868[i].Active) {
            pos.vx = (((rcos(D_801C9868[i].Angle) * D_801C9868[i].Radius * D_801C9868[i].Age) / 20) *
                      (effect->Width + 256)) >>
                     20;
            pos.vy = (((rsin(D_801C9868[i].Angle) * D_801C9868[i].Radius * D_801C9868[i].Age) / 20) *
                      (effect->Width + 256)) >>
                     20;
            pos.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, flag);
            pos.vx += (u16)effect->Pos.vx + (u16)effect->Rot.vx * (u16)D_801C9868[i].Age;
            pos.vy += (u16)effect->Pos.vy + (u16)effect->Rot.vy * (u16)D_801C9868[i].Age;
            pos.vz += (u16)effect->Pos.vz + (u16)effect->Rot.vz * (u16)D_801C9868[i].Age;
            brightness = D_801C9868[i].Age < 17 ? 8 : 25 - D_801C9868[i].Age;
            scale = D_801C9868[i].Age * 64 + 0x800;
            BattleSetBillboardMatrix(&pos, scale, 0);
            D_801C983C.r = D_801C983C.g = D_801C983C.b = brightness << 4;
            D_801E1EA8 = func_800D4D90((SpriteRenderDesc*)((u8*)&D_801C983C - 4), g_cDb->unk70, 12, D_801E1EA8);
        }
    } while (++i < 200);
}

void func_801B0904(void) {
    AwaData* effect;
    AwaParticle* particle;
    s16 i;
    s16 activeCount;
    s16 age;
    s32 radius;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B05E0(effect);
    if (D_80062D98 == 0) {
        effect->Width += 8;
        if (effect->AnimationFrame > 0 && effect->AnimationFrame < 25) {
            for (i = 0; i < 4; i++) {
                particle = func_801B0560();
                if (particle) {
                    radius = rand();
                    particle->Radius = radius % 800;
                    angle = rand();
                    particle->Angle = angle % 4096;
                }
            }
        }
        i = 0;
        activeCount = 0;
        for (; i < 200; i++) {
            if (D_801C9868[i].Active != 0) {
                D_801C9868[i].Angle -= 0x80;
                activeCount++;
                age = ++D_801C9868[i].Age;
                if (age == 0x19) {
                    D_801C9868[i].Active = 0;
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= 0x1A && activeCount == 0) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0B04(void) {
    MATRIX matrix;
    MATRIX view;
    AwaData* effect;
    VECTOR* scale;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->Rot.vx = -effect->AnimationFrame << 7;
    RotMatrixYXZ(&effect->Rot, &matrix);
    D_801C984C[0] = effect->Height;
    scale = (VECTOR*)((u8*)D_801C984C - 4);
    scale->vx = D_801C9850 = (effect->Width + 0x100) * 26;
    ScaleMatrix(&matrix, scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801C9862[0] = D_801C9844 << 4;
    desc = (ModelRenderDesc*)((u8*)D_801C9862 - 10);
    D_801E1EA8 = func_800D29D4(desc, g_cDb->unk70, 12, D_801E1EA8);
    if (D_80062D98 == 0) {
        effect->Width += 8;
        if (effect->AnimationFrame < 8) {
            D_801C9844++;
        }
        if (effect->AnimationFrame >= 38) {
            D_801C9844--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 45) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CB4(void) {
    AwaData* effect;
    AwaData* child;
    SVECTOR delta;
    s16 angle;
    s16 distance;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            angle = ratan2(effect->Rot.vx - effect->Pos.vx, effect->Rot.vz - effect->Pos.vz);
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0904)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Rot.vx = (effect->Rot.vx - effect->Pos.vx) / 20;
            child->Rot.vy = 0;
            child->Rot.vz = (effect->Rot.vz - effect->Pos.vz) / 20;
            child->Width = 0;
            child->unk14 = angle;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B04)];
            child->Pos.vx = effect->Pos.vx;
            child->Pos.vy = effect->Pos.vy;
            child->Pos.vz = effect->Pos.vz;
            child->Rot.vz = 0x400;
            child->Rot.vy = angle - 0x400;
            delta.vx = effect->Rot.vx - effect->Pos.vx;
            delta.vz = effect->Rot.vz - effect->Pos.vz;
            distance = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            child->Height = (distance * 0x1500) / 2800;
            child->Width = 0;
        }
        if (effect->AnimationFrame == 60) {
            func_800D5774(effect->TargetIndex);
        }
        if (effect->AnimationFrame == 30) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0458)];
            child->Pos.vx = effect->Rot.vx;
            child->Pos.vy = effect->Rot.vy;
            child->Pos.vz = effect->Rot.vz;
            child->Height = 0;
            child->unk16 = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            D_800F5B70.b = 0x20;
            BattleFixedPointRampUpdateInit(0x1000, 10);
        }
        if ((u32)((u16)effect->AnimationFrame - 21) < 19) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            child->Pos.vx = effect->Rot.vx + rand() % 1400 - 700;
            child->Pos.vy = effect->Rot.vy + rand() % 1400 - 700;
            child->Pos.vz = effect->Rot.vz + rand() % 1400 - 700;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 70) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void func_801B1068(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0CB4)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[8], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B1128(s32 targetMask, s32 callbackArg) {
    s16 i;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1620, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B1068);
    func_800BBA84(0x11F, callbackArg, 0x40);
    for (i = 0; i < 200; i++) {
        D_801C9868[i].Active = 0;
    }
}
