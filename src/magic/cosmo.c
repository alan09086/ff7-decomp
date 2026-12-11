//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
extern u16 D_801031EA;
extern s32 D_801DB868;
extern ModelRenderDesc D_801DC948;
extern SVECTOR D_801DC958;
extern s32* D_801DC960[];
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
extern u8 D_801DCA44[2][0xC000];
extern void* D_801F4A44;
extern Hari1000Data g_BattleEffectSlots[];
extern EffectModel D_801DBBBC;
void func_801B1B54(s32 targetMask, s32 callbackArg);
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ char pad0C[0x14];
} JinraiData; // size:0x20
extern s16 g_BattleDetachedCursor;
extern JinraiData g_BattleDetachedSlots[];
extern void* D_80163C74;
extern s32 D_801DBAF8;
extern s16 D_801DC89C;
extern s16 D_801DC89E;
extern s16 D_801DC8A0;
extern u16 D_801DC8AC[2];
extern SpriteRenderDesc D_801DC8B0;
extern SVECTOR D_801DC8DC;
extern s16 D_801DC8EE[3];
extern MATRIX D_801DCA18;
extern SVECTOR D_801DC8F4;
extern s16 D_801DC906;
extern SVECTOR D_801DC920;
extern s16 D_801DC91A[];
extern s16 D_801DC90C;
extern s32 D_801D49A8[];
extern s32 D_801DC928[];
extern s16 D_801DCA38;
extern SVECTOR D_801DCA3C;
extern u8 D_800FAFDC;
MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
#ifndef PLATFORM_PSYZ // PSY-Z declares it in libgte.h
s32 RotTransSV(SVECTOR* source, SVECTOR* dest, s32* flag);
#endif
s32 BattlePositionToStereoPan(SVECTOR* sv);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B1B54(targetMask, callbackArg);
    return &D_801DBBBC;
}

static void func_801B0028(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F4A44 = D_801DCA44[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B0094(void) {
    Hari1000Data* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_80163C74 = func_800C4FC8(D_801DC89C, D_801DC89E, D_801DC8A0);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x18) {
            u32 nearValue = (u16)D_801DC89E;
            u32 farValue = (u16)D_801DC8A0;

            nearValue -= 0xA;
            farValue -= 0xA;
            D_801DC89E = nearValue;
            D_801DC8A0 = farValue;
        }
        D_801DC89C = (u16)D_801DC89C - 0x4;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0174(void) {
    JinraiData* effect;
    SpriteRenderDesc* desc;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x4000, 0);
    D_801DC8AC[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801DC8AC - 8);
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801DBAF8) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0230(void) {
    JinraiData* effect;
    s32 shade;
    s16 frame;

    effect = (JinraiData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x2000, 0);
    D_801DC8B0.frameIndex = effect->AnimationFrame != 0;
    shade = -0x80 - (effect->AnimationFrame * 0x10);
    D_801DC8B0.color.b = shade;
    D_801DC8B0.color.g = shade;
    D_801DC8B0.color.r = shade;
    D_80163C74 = func_800D4D90(&D_801DC8B0, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        frame = ++effect->AnimationFrame;
        if (frame == 8) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801DC8BC;
extern s32* D_801DC8CC[];

static void func_801B0310(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR rot;
    Hari1000Data* effect;
    s32 flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->DepthBias < 2) {
        flag = 0x800;
    } else {
        flag = 0x2000;
    }
    scale.vx = scale.vy = scale.vz = flag;
    rot.vx = rot.vy = 0;
    rot.vz = effect->Scale;
    RotMatrix(&rot, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    D_801DC8BC.model = D_801DC8CC[effect->DepthBias];
    D_801F4A44 = func_800D29D4(&D_801DC8BC, g_cDb->unk70, 12, D_801F4A44);
    if (D_80062D98 == 0) {
        effect->Pos.vy -= 400;
        effect->Scale += 0x100;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0470(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801DC8DC, &matrix);
    MulMatrix0(&D_801DCA18, &matrix, &matrix);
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
    D_801DC8EE[0] = fade;
    desc = (ModelRenderDesc*)((u8*)D_801DC8EE - 10);
    D_801F4A44 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F4A44);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B05CC(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    Hari1000Data* effect;
    s16* frameSlot;
    s32 frame;
    s32 scaleValue;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801DC8F4, &rotation);
    scaleValue = effect->AnimationFrame * 2000;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801DC906;
    frame = effect->AnimationFrame;
    *frameSlot = frame << 8;
    D_801F4A44 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), &g_cDb->unk70, 0xC, D_801F4A44);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B070C(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    Hari1000Data* effect;
    ModelRenderDesc* desc;
    s32 fade;
    s32 frame;
    s16* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801DC920, &matrix);
    MulMatrix0(&D_801DCA18, &matrix, &matrix);
    frame = effect->AnimationFrame;
    scale.vy = 0x4000;
    scale.vx = scale.vz = 0x5000 - frame * 600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    color = D_801DC91A;
    desc = (ModelRenderDesc*)((u8*)color - 10);
    desc->model = D_801D49A8;
    fade = 0x1000 - (D_801DC90C << 8);
    color[0] = fade;
    D_801F4A44 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F4A44);
    desc->model = D_801DC928[effect->AnimationFrame % 8];
    D_801F4A44 = func_800D29D4(desc, g_cDb->unk70, 12, D_801F4A44);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 22) {
            D_801DC90C--;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0918(void) {
    MATRIX rotation;
    MATRIX view;
    VECTOR scale;
    Hari1000Data* particle;
    ModelRenderDesc* desc;
    s16* color;
    s16 radius;
    s16 angle;
    s16 frame;
    s16 index;
    u16* anglePtr;
    s32 baseAngle;
    s32 scaleFrame;
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrixYXZ(&D_801DC958, &rotation);
    scaleFrame = effect->AnimationFrame;
    scale.vy = 0x7F00;
    scale.vx = scale.vz = (scaleFrame * 0x190) + 0x1000;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    color = &D_801DC948.color;
    desc = (ModelRenderDesc*)((u8*)color - 0xA);
    *color = effect->AnimationFrame * 0x44;
    desc->model = D_801DC960[effect->AnimationFrame % 8];
    D_801F4A44 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801F4A44);
    desc->model = &D_801DB868;
    D_801F4A44 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801F4A44);
    if (D_80062D98 == 0) {
        radius = (effect->AnimationFrame * 0x46) + 0x190;
        if (effect->AnimationFrame < 0x32) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0310)];
            angle = rand() % 0x1000;
            particle->Pos.vx = (u16)effect->Pos.vx + ((s32)(rsin(angle) * radius) >> 0xC);
            particle->Pos.vz = (u16)effect->Pos.vz + ((s32)(rcos(angle) * radius) >> 0xC);
            particle->Pos.vy = 0;
            particle->DepthBias = rand() % 4;
            particle->Scale = rand() % 0x1000;
        }
        for (index = 0; index < 4; index++) {
            particle = (Hari1000Data*)&g_BattleDetachedSlots[BattleDetachedRegister(func_801B0174)];
            angle = rand() % 0x1000;
            particle->Pos.vx = (u16)effect->Pos.vx + ((s32)(rsin(angle) * radius) >> 0xC);
            particle->Pos.vz = (u16)effect->Pos.vz + ((s32)(rcos(angle) * radius) >> 0xC);
            particle->Pos.vy = 0;
        }
        anglePtr = &D_801031EA;
        baseAngle = *anglePtr + 0x40;
        *anglePtr = baseAngle - (effect->AnimationFrame % 2) * 0x80;
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801DC980;
extern VECTOR D_801DC990;
extern SVECTOR D_801DC9A0;
s32 BattleDetachedRegister(void (*callback)(void));
void BattleMatrixFromDirection(SVECTOR* dir, MATRIX* m);

void func_801B0CDC(void) {
    MATRIX matrix;
    MATRIX direction;
    MATRIX view;
    Hari1000Data* effect;
    JinraiData* copy;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrixYXZ(&D_801DC9A0, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801DC990);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801F4A44 = func_800D29D4(&D_801DC980, g_cDb->unk70, 12, D_801F4A44);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 9) {
            copy = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B0230)];
            copy->SourcePos.vx = effect->Pos.vx;
            copy->SourcePos.vy = effect->Pos.vy;
            copy->SourcePos.vz = effect->Pos.vz;
            effect->StartFrame = -1;
        }
    }
}

s32 rand(); // extern
extern s32 D_801D239C;
extern s32 D_801D3440;
extern ModelRenderDesc D_801DC9A8;
extern s16 D_801DC9C0;
extern SVECTOR D_801DC9C4;
extern s16 D_801DC9CC;

void func_801B0E80(void) {
    MATRIX rotation;
    MATRIX view;
    VECTOR scale;
    SVECTOR offset;
    SVECTOR angle;
    s32 flag;
    Hari1000Data* effect;
    Hari1000Data* spawn;
    s16* color;
    s32 randomValue;
    s32 quotient;
    s16 frame;
    u16 parityFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale.vx = scale.vy = scale.vz = D_801DC9CC;
    RotMatrixYXZ(&D_801DC9C4, &rotation);
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801DC9A8.model = &D_801D239C;
    D_801F4A44 = func_800D29D4(&D_801DC9A8, g_cDb->unk70, 0xC, D_801F4A44);
    D_801DC9A8.model = &D_801D3440;
    D_801F4A44 = func_800D29D4(&D_801DC9A8, g_cDb->unk70, 0xC, D_801F4A44);
    BattleSetBillboardMatrix(&effect->Pos, D_801DC9CC, 0);
    color = &D_801DC9C0;
    parityFrame = (u16)effect->AnimationFrame;
    *color = (s16)parityFrame % 2;
    D_801F4A44 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 8), g_cDb->unk70, 0xC, D_801F4A44);
    if (D_80062D98 == 0) {
        if ((u32)((u16)effect->AnimationFrame - 0x14) < 0x5A) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0CDC)];
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 0xFA0;
            randomValue = rand();
            angle.vx = randomValue % 0x1000;
            randomValue = rand();
            quotient = randomValue;
            if (quotient < 0) {
                quotient += 0xFFF;
            }
            angle.vy = randomValue - ((quotient >> 0xC) << 0xC);
            angle.vz = 0;
            RotMatrixYXZ(&angle, &rotation);
            rotation.t[2] = 0;
            rotation.t[1] = 0;
            rotation.t[0] = 0;
            SetRotMatrix(&rotation);
            SetTransMatrix(&rotation);
            RotTransSV(&offset, &offset, &flag);
            spawn->Pos.vx = (u16)effect->Pos.vx + (u16)offset.vx;
            spawn->Pos.vy = (u16)effect->Pos.vy + (u16)offset.vy;
            spawn->Pos.vz = (u16)effect->Pos.vz + (u16)offset.vz;
            spawn->Velocity.vx = -(s16)offset.vx / 10;
            spawn->Velocity.vy = -(s16)offset.vy / 10;
            spawn->Velocity.vz = -(s16)offset.vz / 10;
        }
        if (effect->AnimationFrame < 0x78) {
            D_801DC9CC = (u16)D_801DC9CC + 0x40;
        } else {
            D_801DC9CC = (u16)D_801DC9CC - 0x100;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x96) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801DC9D0;
extern s16 D_801DC9DC;

void func_801B11F4(void) {
    MATRIX matrix;
    s32 unused[8];
    VECTOR scale;
    SVECTOR pos;
    SVECTOR rot;
    s32 flag;
    Hari1000Data* effect;
    s32 angle;
    s16 base;
    s16 i;
    s16 j;
    s32 frame;
    s32 startFrame;

    scale.vx = scale.vy = scale.vz = D_801DC9DC;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    startFrame = effect->AnimationFrame;
    base = (s16)(startFrame << 7);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 16; j++) {
            angle = ((s32)(j << 16) >> 8) + base;
            pos.vx = ((u32)(rcos(angle) * 0x4B)) >> 9;
            pos.vy = ((u32)(rsin(angle) * 0x4B)) >> 9;
            pos.vz = 0;
            frame = effect->AnimationFrame;
            rot.vy = i * 0x555;
            rot.vz = 0;
            rot.vx = frame << 6;
            RotMatrix(&rot, &matrix);
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = effect->Pos.vx;
            matrix.t[1] = effect->Pos.vy;
            matrix.t[2] = effect->Pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, &flag);
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            D_801F4A44 = func_800D4D90(&D_801DC9D0, g_cDb->unk70, 12, D_801F4A44);
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x28) {
            D_801DC9DC = (u16)D_801DC9DC + 0x80;
        } else {
            D_801DC9DC = (u16)D_801DC9DC - 0x48;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        if (effect->AnimationFrame == 0x78) {
            effect->StartFrame = -1;
        }
    }
}

extern ModelRenderDesc D_801DC9E0;
extern s16 D_801DC9FE;
extern VECTOR D_801DCA04;
extern s16 D_801DCA14;

void func_801B1440(void) {
    MATRIX initialRotation;
    MATRIX rotation;
    MATRIX worldRotation;
    VECTOR scale;
    SVECTOR position;
    SVECTOR unused;
    SVECTOR rotationAngle;
    s32 flag;
    Hari1000Data* effect;
    s16* rotationData;
    s16 index;
    s16 nextIndex;
    s32 scaleValue;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetFarColor(0, 0, 0);
    index = 0;
    fade = D_801DCA14;
    D_801DC9E0.color = 0x1000 - (fade << 8);
    do {
        scaleValue = 0x1000 - (effect->AnimationFrame * 0x28);
        position.vx = 0;
        position.vy = 0;
        position.vz = (index - 1) * 0x320;
        rotationAngle.vz = 0;
        scale.vx = scale.vy = scale.vz = scaleValue;
        rotationAngle.vy = (effect->AnimationFrame * 0x10) + 0x400;
        rotationAngle.vx = effect->AnimationFrame * 0x10;
        RotMatrixYXZ(&rotationAngle, &rotation);
        ScaleMatrix(&rotation, &scale);
        rotation.t[0] = effect->Pos.vx;
        rotation.t[1] = effect->Pos.vy;
        rotation.t[2] = effect->Pos.vz;
        SetRotMatrix(&rotation);
        SetTransMatrix(&rotation);
        RotTransSV(&position, &position, &flag);
        rotationData = &D_801DC9FE;
        *rotationData = effect->AnimationFrame * ((index * 0x10) + 0x30);
        RotMatrix((SVECTOR*)(rotationData - 1), &initialRotation);
        rotationAngle.vz = 0;
        rotationAngle.vy = (effect->AnimationFrame * 0x10) + 0x400;
        rotationAngle.vx = effect->AnimationFrame * 0x10;
        RotMatrixYXZ(&rotationAngle, &rotation);
        MulMatrix0(&rotation, &initialRotation, &rotation);
        scaleValue = 0x7F00 - (effect->AnimationFrame * 0x10E);
        scale.vx = scale.vy = scale.vz = scaleValue;
        ScaleMatrix(&rotation, &scale);
        if (index != 1) {
            ScaleMatrix(&rotation, &D_801DCA04);
        }
        rotation.t[0] = position.vx;
        rotation.t[1] = position.vy;
        rotation.t[2] = position.vz;
        CompMatrix(&g_BattleWorldView.m, &rotation, &worldRotation);
        SetRotMatrix(&worldRotation);
        SetTransMatrix(&worldRotation);
        D_801F4A44 = func_800D29D4(&D_801DC9E0, g_cDb->unk70, 0xC, D_801F4A44);
        nextIndex = index + 1;
        index = nextIndex;
    } while (nextIndex < 3);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            D_801DCA14 = (u16)D_801DCA14 + 1;
        }
        nextIndex = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextIndex;
        if (nextIndex == 0x78) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0918(void);

void func_801B174C(void) {
    s32 unused[12];
    Hari1000Data* effect;
    Hari1000Data* spawn;
    SVECTOR* position;
    s16 frame;
    s16 nextFrame;
    s16 targetIndex;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 0x14) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1440)];
            spawn->Pos.vx = (s16)(u16)effect->Pos.vx;
            spawn->Pos.vy = (s16)(u16)effect->Pos.vy;
            spawn->Pos.vz = (s16)(u16)effect->Pos.vz;
            if (effect->AnimationFrame == frame) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E80)];
                spawn->Pos.vx = (s16)(u16)effect->Pos.vx;
                spawn->Pos.vy = (s16)(u16)effect->Pos.vy;
                spawn->Pos.vz = (s16)(u16)effect->Pos.vz;
            }
        }
        if (effect->AnimationFrame == 0x32) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B11F4)];
            spawn->Pos.vx = (s16)(u16)effect->Pos.vx;
            spawn->Pos.vy = (s16)(u16)effect->Pos.vy;
            spawn->Pos.vz = (s16)(u16)effect->Pos.vz;
        }
        if (effect->AnimationFrame == 0x87) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0470)];
            spawn->Pos.vx = (s16)(u16)effect->Pos.vx;
            spawn->Pos.vy = (s16)(u16)effect->Pos.vy;
            spawn->Pos.vz = (s16)(u16)effect->Pos.vz;
        }
        frame = effect->AnimationFrame;
        if (((u32)((u16)frame - 0xAA) < 0x1EU) && (((frame % 5) << 0x10) == 0)) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B05CC)];
            spawn->Pos.vx = (s16)(u16)D_801DCA3C.vx;
            spawn->Pos.vy = D_801DCA3C.vy;
            spawn->Pos.vz = D_801DCA3C.vz;
        }
        if (effect->AnimationFrame == 0x8C) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B070C)];
            spawn->Pos.vx = (s16)(u16)effect->Pos.vx;
            spawn->Pos.vy = (s16)(u16)effect->Pos.vy;
            spawn->Pos.vz = (s16)(u16)effect->Pos.vz;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = BattlePositionToStereoPan(&spawn->Pos);
            g_AkaoCmd.params[1] = 0x182;
            AkaoExec();
        }
        nextFrame = effect->AnimationFrame;
        if (nextFrame == 0xAA) {
            BattleEffectRegister(func_801B0094);
            if (effect->AnimationFrame == nextFrame) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0918)];
                position = &spawn->Pos;
                spawn->Pos.vx = (s16)(u16)D_801DCA3C.vx;
                spawn->Pos.vy = D_801DCA3C.vy;
                spawn->Pos.vz = D_801DCA3C.vz;
                g_AkaoCmd.opcode = 0x28;
                g_AkaoCmd.params[0] = BattlePositionToStereoPan(position);
                g_AkaoCmd.params[1] = 0x20D;
                AkaoExec();
                g_AkaoCmd.opcode = 0x29;
                g_AkaoCmd.params[0] = BattlePositionToStereoPan(position);
                g_AkaoCmd.params[1] = 0x25A;
                AkaoExec();
            }
        }
        if (effect->AnimationFrame == 0xE6) {
            targetIndex = 0;
            do {
                if (((s16)D_801DCA38 >> targetIndex) & 1) {
                    func_800D5774((u32)targetIndex);
                }
            } while (++targetIndex < 0xA);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0xFA) {
            BattleFixedPointRampUpdateInit(0, 0xC);
            D_800FAFDC = 0;
            effect->StartFrame = -1;
        }
    }
}

extern u_long D_801B1D08;
extern u8 D_80151919[];
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
void func_801B174C(void);

void func_801B1B54(s32 targetMask, s32 callbackArg) {
    SVECTOR dir;
    Hari1000Data* effect;
    s32 slot;

    BattleEffectRegister(func_801B0028);
    D_801DCA38 = targetMask;
    BattleEntityGetCenter(targetMask, &D_801DCA3C);
    slot = BattleEffectRegister(func_801B174C);
    effect = &g_BattleEffectSlots[slot];
    BattleGetPartPosition(callbackArg, D_80151919[2972 * callbackArg], &effect->Pos);
    effect->Pos.vy -= 1000;
    dir.vx = D_801DCA3C.vx - effect->Pos.vx;
    dir.vy = 0;
    dir.vz = D_801DCA3C.vz - effect->Pos.vz;
    BattleMatrixFromDirection(&dir, &D_801DCA18);
    effect->unk1E = callbackArg;
    BattleSetLoadTimToVram(&D_801B1D08, 0, 0, 0);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x10);
    g_AkaoCmd.opcode = 0x28;
    g_AkaoCmd.params[0] = BattlePositionToStereoPan(&effect->Pos);
    g_AkaoCmd.params[1] = 0x128;
    AkaoExec();
    g_AkaoCmd.opcode = 0x29;
    g_AkaoCmd.params[0] = BattlePositionToStereoPan(&effect->Pos);
    g_AkaoCmd.params[1] = 0x1AA;
    AkaoExec();
    D_800FAFDC = 1;
}
