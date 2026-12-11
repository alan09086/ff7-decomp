//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

extern SVECTOR D_801D992C;
extern s16 D_801D9926;
extern s16 D_801D9918;
void func_801B08FC(void);
extern s16 D_801D99E8;
extern CVECTOR D_800F5B70;
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);

extern SVECTOR D_801D99E0;
extern SVECTOR D_801D9964;
extern VECTOR D_801D9938;
extern s16 D_801D9934;
extern s16 D_801D9952;
extern CVECTOR D_801D995C;
extern s16 D_801D9960;
extern s32 D_801D2FB8[];
extern s32 D_801D3F5C[];
extern s32 D_801D4F00[];

extern VECTOR D_801D99D0;
extern s16 D_801D98D0;
extern s16 D_801D98DE;
extern s32 D_801D2070[];
extern s32 D_801D2814[];
extern CVECTOR D_801D98E8;
extern s16 D_801D98EC;

extern ModelRenderDesc D_801D996C;
extern s32 D_801D52A8;
extern void* D_801D997C[];
extern s16 D_801D99A4;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 Angle;
    /* 0x16 */ s16 Kind;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 Rotation;
    /* 0x1C */ s16 FrameIndex;
    /* 0x1E */ s16 unk1E;
} HadohoData;
extern SVECTOR D_801D99A8;
extern s16 D_801D99BA[3];
extern MATRIX D_801D99EC;
extern SVECTOR D_801D98B8;
extern s16 D_801D98CA[1];
extern VECTOR D_801D99C0;

extern u_long D_801B1A58[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
void func_801B18D8(s32 target, s32 callbackArg);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 Kind;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 CallbackArg;
} JinraiData;
extern u8 D_801D9A0C[2][0x8000];
extern void* D_801E9A0C;
extern JinraiData g_BattleEffectSlots[];
extern u16 D_801D98A8;
extern SpriteAnim* D_801D98AC[];

void func_801B19DC(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B19DC(targetMask, callbackArg); }

static void func_801B0020(void) {
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E9A0C = D_801D9A0C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0080(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;
    u16* frameSlot;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, effect->Kind == 0 ? 0x4000 : 0x5000, 0);
    frameSlot = &D_801D98A8;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame;
    desc->frames = D_801D98AC[effect->Kind];
    D_801E9A0C = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801E9A0C);
    if (D_80062D98 == 0) {
        if (effect->Kind == 0) {
            effect->SourcePos.vx = (u16)effect->SourcePos.vx + (u16)effect->Pos.vx;
            effect->SourcePos.vz = (u16)effect->SourcePos.vz + (u16)effect->Pos.vz;
            effect->SourcePos.vy = (u16)effect->SourcePos.vy - 0x64;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= D_801D98AC[effect->Kind]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B01C0(void) {
    MATRIX worldMatrix;
    MATRIX rotMatrix;
    JinraiData* effect;
    s16 nextFrame;
    s32 scale;
    VECTOR* scaleVector;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D98B8, &rotMatrix);
    scaleVector = &D_801D99C0;
    scale = 0x4000 - (effect->AnimationFrame * 0x320);
    D_801D99C0.vz = scale;
    D_801D99C0.vy = scale;
    scaleVector->vx = scale;
    ScaleMatrix(&rotMatrix, scaleVector);
    rotMatrix.t[0] = (s32)effect->SourcePos.vx;
    rotMatrix.t[1] = (s32)effect->SourcePos.vy;
    rotMatrix.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    frameSlot = D_801D98CA;
    *frameSlot = effect->AnimationFrame * 6;
    D_801E9A0C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801E9A0C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B030C(void) {
    MATRIX world;
    MATRIX rotation;
    SVECTOR angles;
    HadohoData* effect;
    VECTOR* scale;
    s16* fade;
    ModelRenderDesc* desc;
    CVECTOR* color;
    s16 nextFrame;
    s32 scaleValue;
    s32 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angles.vx = 0;
    angles.vy = 0;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &rotation);
    scale = &D_801D99D0;
    scaleValue = effect->unk18;
    D_801D99D0.vz = scaleValue;
    D_801D99D0.vy = scaleValue;
    scale->vx = scaleValue;
    ScaleMatrix(&rotation, scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    fade = &D_801D98DE;
    desc = (ModelRenderDesc*)((u8*)fade - 10);
    desc->model = D_801D2070;
    *fade = 0x1000 - D_801D98D0 * 0x200;
    SetFarColor(0, 0, 0);
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E9A0C);
    angles.vx = effect->AnimationFrame << 8;
    angles.vy = effect->AnimationFrame << 9;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &rotation);
    scaleValue = effect->unk18;
    D_801D99D0.vz = scaleValue;
    D_801D99D0.vy = scaleValue;
    scale->vx = scaleValue;
    ScaleMatrix(&rotation, scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    desc->model = D_801D2814;
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E9A0C);
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    color = &D_801D98E8;
    brightness = D_801D98D0 << 4;
    D_801D98E8.b = brightness;
    D_801D98E8.g = brightness;
    color->r = brightness;
    D_801D98EC = effect->AnimationFrame % 2;
    D_801E9A0C = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 0xC, D_801E9A0C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 9) {
            D_801D98D0++;
        }
        if (effect->AnimationFrame >= 0x17) {
            D_801D98D0--;
            effect->unk18 -= 0x514;
        } else {
            effect->unk18 += 0x1F4;
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s32 r, s32 g, s32 b);
extern s32 D_80163C74;
extern s32 D_801D90E0;
extern ModelRenderDesc D_801D98F0;

void func_801B0654(void) {
    JinraiData* effect;
    void* prim;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 2) {
            BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
            SetFarColor(0, 0, 0);
            D_801D98F0.model = &D_801D90E0;
            prim = func_800D29D4(&D_801D98F0, g_cDb->unk70, 0xC, D_801E9A0C);
            D_801E9A0C = prim;
            D_801D98F0.model = &D_801D90E0;
            D_801E9A0C = func_800D29D4(&D_801D98F0, g_cDb->unk70, 0xC, prim);
        }
        if (effect->AnimationFrame == 3) {
            D_80163C74 = func_800C4FC8(0x80, 0x80, 0x80);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
extern SVECTOR D_801D9900;
extern s16 D_801D9912;

void func_801B0778(void) {
    MATRIX rotMatrix;
    MATRIX combined;
    VECTOR scale;
    JinraiData* effect;
    s16* frameSlot;
    s32 scaleValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 2) {
        RotMatrixYXZ(&D_801D9900, &rotMatrix);
        MulMatrix0(&D_801D99EC, &rotMatrix, &rotMatrix);
        scaleValue = 0x2000 - (effect->AnimationFrame * 0x320);
        scale.vx = scale.vy = scale.vz = scaleValue;
        ScaleMatrix(&rotMatrix, &scale);
        rotMatrix.t[0] = effect->SourcePos.vx;
        rotMatrix.t[1] = effect->SourcePos.vy;
        rotMatrix.t[2] = effect->SourcePos.vz;
        CompMatrix(&g_BattleWorldView.m, &rotMatrix, &combined);
        SetRotMatrix(&combined);
        SetTransMatrix(&combined);
        SetFarColor(0, 0, 0);
        frameSlot = &D_801D9912;
        *frameSlot = effect->AnimationFrame * 0x190;
        D_801E9A0C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), g_cDb->unk70, 0xC, D_801E9A0C);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B08FC(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    s32 frame;
    s32 fade;
    JinraiData* effect;
    ModelRenderDesc* desc;
    s16* frameSlot;
    s16 nextFrame;
    s32 scaleXZ;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 7) {
        frame = 6;
    }
    RotMatrixYXZ(&D_801D992C, &matrix);
    MulMatrix0(&D_801D99EC, &matrix, &matrix);
    scaleXZ = 0x4000 - ((s16)frame << 10);
    scale.vz = scaleXZ;
    scale.vx = scaleXZ;
    scale.vy = (effect->unk18 * (s16)frame) / 6;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801D9926;
    desc = (ModelRenderDesc*)((u8*)frameSlot - 0xA);
    fade = D_801D9918;
    *frameSlot = 0x1000 - (fade << 7);
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E9A0C);
    RotMatrixYXZ(&D_801D992C, &matrix);
    MulMatrix0(&D_801D99EC, &matrix, &matrix);
    scaleXZ = 0x2000 - ((s16)frame << 9);
    scale.vz = scaleXZ;
    scale.vx = scaleXZ;
    scale.vy = (effect->unk18 * (s16)frame) / 6;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->SourcePos.vx;
    matrix.t[1] = effect->SourcePos.vy;
    matrix.t[2] = effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E9A0C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 7) {
            D_801D9918 = (u16)D_801D9918 - 2;
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0BC4(void) {
    MATRIX rotation;
    MATRIX world;
    long flag;
    JinraiData* effect;
    JinraiData* particle;
    s32 frame;
    MATRIX* matrix;
    SVECTOR* pos;
    s16* fade;
    ModelRenderDesc* desc;
    CVECTOR* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame > 6) {
        frame = 6;
    }
    pos = &D_801D99E0;
    pos->vx = 0;
    D_801D99E0.vy = 0;
    D_801D99E0.vz = (effect->unk18 * frame) / 6;
    D_801D99EC.t[0] = effect->SourcePos.vx;
    D_801D99EC.t[1] = effect->SourcePos.vy;
    D_801D99EC.t[2] = effect->SourcePos.vz;
    matrix = &D_801D99EC;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    RotTransSV(pos, pos, &flag);
    RotMatrixYXZ(&D_801D9964, &rotation);
    MulMatrix0(matrix, &rotation, &rotation);
    ScaleMatrix(&rotation, &D_801D9938);
    rotation.t[0] = pos->vx;
    rotation.t[1] = D_801D99E0.vy;
    rotation.t[2] = D_801D99E0.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    fade = &D_801D9952;
    *fade = 0x1000 - D_801D9934 * 0x200;
    SetFarColor(0, 0, 0);
    desc = (ModelRenderDesc*)((u8*)fade - 10);
    desc->model = D_801D2FB8;
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 12, D_801E9A0C);
    desc->model = D_801D3F5C;
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 12, D_801E9A0C);
    desc->model = D_801D4F00;
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 12, D_801E9A0C);
    BattleSetBillboardMatrix(pos, 0x3000, 0);
    color = &D_801D995C;
    color->r = D_801D995C.g = D_801D995C.b = D_801D9934 * 20;
    D_801D9960 = effect->AnimationFrame % 2;
    D_801E9A0C = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801E9A0C);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 5) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0778)];
            particle->SourcePos.vx = pos->vx;
            particle->SourcePos.vy = D_801D99E0.vy;
            particle->SourcePos.vz = D_801D99E0.vz;
        }
        if (effect->AnimationFrame >= 7) {
            D_801D9934 -= 2;
        }
        if (++effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0F50(void) {
    MATRIX rotation;
    MATRIX world;
    SVECTOR angles;
    VECTOR scale;
    JinraiData* effect;
    s16* frameSlot;
    s16 nextFrame;
    s32 sinScale;
    void* prim;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angles.vz = 0;
    angles.vy = 0;
    angles.vx = 0;
    RotMatrixYXZ(&angles, &rotation);
    sinScale = (s32)(rsin(effect->AnimationFrame * 0x33) * 0x3000) >> 0xC;
    scale.vz = sinScale;
    scale.vy = sinScale;
    scale.vx = sinScale;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = (s32)effect->SourcePos.vx;
    rotation.t[1] = (s32)effect->SourcePos.vy;
    rotation.t[2] = (s32)effect->SourcePos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    SetFarColor(0, 0, 0);
    D_801D996C.model = &D_801D52A8;
    prim = func_800D29D4(&D_801D996C, (u32**)g_cDb->unk70, 0xC, D_801E9A0C);
    D_801E9A0C = prim;
    D_801D996C.model = D_801D997C[(s16)(effect->AnimationFrame % 8)];
    D_801E9A0C = func_800D29D4(&D_801D996C, (u32**)g_cDb->unk70, 0xC, prim);
    BattleSetBillboardMatrix(&effect->SourcePos, 0x3000, 0);
    frameSlot = &D_801D99A4;
    *frameSlot = effect->AnimationFrame % 2;
    D_801E9A0C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801E9A0C);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B116C(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    HadohoData* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801D99A8, &matrix);
    MulMatrix0(&D_801D99EC, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = effect->AnimationFrame * 1500;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    fade = effect->AnimationFrame << 8;
    D_801D99BA[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801D99BA - 10);
    D_801E9A0C = func_800D29D4(desc, g_cDb->unk70, 12, D_801E9A0C);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B12C8(void) {
    SVECTOR direction;
    SVECTOR offset;
    char pad[8]; // Original stack reservation.
    s16 i;
    s16 distance;
    JinraiData* particle;
    JinraiData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((u16)effect->AnimationFrame < 11 && !(effect->AnimationFrame & 3)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B01C0)];
            particle->SourcePos.vx = effect->SourcePos.vx;
            particle->SourcePos.vy = effect->SourcePos.vy;
            particle->SourcePos.vz = effect->SourcePos.vz;
        }
        if (effect->AnimationFrame == 0) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B030C)];
            particle->SourcePos.vx = effect->SourcePos.vx;
            particle->SourcePos.vy = effect->SourcePos.vy;
            particle->SourcePos.vz = effect->SourcePos.vz;
            particle->unk18 = 0;
        }
        if (effect->AnimationFrame == 30) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B08FC)];
            particle->SourcePos.vx = effect->SourcePos.vx;
            particle->SourcePos.vy = effect->SourcePos.vy;
            particle->SourcePos.vz = effect->SourcePos.vz;
            direction.vx = effect->Pos.vx - particle->SourcePos.vx;
            direction.vy = effect->Pos.vy - particle->SourcePos.vy;
            direction.vz = effect->Pos.vz - particle->SourcePos.vz;
            distance =
                SquareRoot0(direction.vx * direction.vx + direction.vy * direction.vy + direction.vz * direction.vz);
            particle->unk18 = distance * 0x1200 / 3000;
            particle->unk1A = 0;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BC4)];
            particle->SourcePos.vx = effect->SourcePos.vx;
            particle->SourcePos.vy = effect->SourcePos.vy;
            particle->SourcePos.vz = effect->SourcePos.vz;
            particle->unk18 = distance;
            particle->unk1A = 0;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B116C)];
            particle->SourcePos.vx = effect->SourcePos.vx;
            particle->SourcePos.vy = effect->SourcePos.vy;
            particle->SourcePos.vz = effect->SourcePos.vz;
            D_80163C74 = func_800C4FC8(0x80, 0x80, 0x80);
        }
        if (effect->AnimationFrame == 36) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F50)];
            particle->SourcePos.vx = effect->Pos.vx;
            particle->SourcePos.vy = effect->Pos.vy;
            particle->SourcePos.vz = effect->Pos.vz;
            D_800F5B70.g = 0;
            D_800F5B70.b = 0;
            D_800F5B70.r = 0x20;
            BattleFixedPointRampUpdateInit(0x1000, 10);
        }
        if ((u16)effect->AnimationFrame - 51U < 15) {
            for (i = 0; i < 2; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0080)];
                D_801D99E8 = effect->AnimationFrame << 9;
                offset.vx = (u32)(rsin(D_801D99E8) * 25) >> 7;
                offset.vz = (u32)(rcos(D_801D99E8) * 25) >> 7;
                particle->SourcePos.vx = effect->Pos.vx + offset.vx;
                particle->SourcePos.vy = effect->Pos.vy + rand() % 800;
                particle->SourcePos.vz = effect->Pos.vz + offset.vz;
                particle->Pos.vx = offset.vx >> 2;
                particle->Pos.vz = offset.vz >> 2;
                particle->Kind = 0;
            }
        }
        if (effect->AnimationFrame == 67) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0654)];
            particle->SourcePos.vx = effect->Pos.vx;
            particle->SourcePos.vy = effect->Pos.vy;
            particle->SourcePos.vz = effect->Pos.vz;
        }
        if (effect->AnimationFrame == 72) {
            func_800D5774(effect->TargetIndex);
            for (i = 0; i < 4; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0080)];
                particle->SourcePos.vx = effect->Pos.vx;
                particle->SourcePos.vy = effect->Pos.vy;
                particle->SourcePos.vz = effect->Pos.vz;
                particle->SourcePos.vx += rand() % 1200 - 600;
                particle->SourcePos.vy += rand() % 1200 - 600;
                particle->SourcePos.vz += rand() % 1200 - 600;
                particle->Kind = 1;
            }
            func_800BBA84(250, effect->TargetIndex, 0x40);
        }
        if (++effect->AnimationFrame == 80) {
            BattleFixedPointRampUpdateInit(0, 10);
            effect->StartFrame = -1;
        }
    }
}

void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);
void func_801B12C8(void);

void func_801B18D8(s32 target, s32 callbackArg) {
    SVECTOR direction;
    JinraiData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B12C8)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    direction.vx = effect->Pos.vx - effect->SourcePos.vx;
    direction.vy = effect->Pos.vy - effect->SourcePos.vy;
    direction.vz = effect->Pos.vz - effect->SourcePos.vz;
    BattleMatrixFromDirection(&direction, &D_801D99EC);
    effect->TargetIndex = target;
}

void func_801B19DC(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B1A58, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B18D8);
    func_800BBA84(0x78, callbackArg, 0x40);
}
