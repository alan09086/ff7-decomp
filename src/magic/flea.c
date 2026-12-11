//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

extern s16 D_801D3518[];
extern s16 D_801D3578[];
extern CVECTOR D_800F5B70;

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
extern SpriteRenderDesc D_801D350C;
extern u16 D_801D3508[2];
extern u16 D_801D34D0[];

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
extern char D_801D35D8[];
extern char D_801DF5D8[];
extern void* D_801EB5D8;
extern Lv5DeathData* D_801EB5DC;

void func_801B15CC(s32 targetMask);
void func_801B0E34(void);
void func_801B0ACC(void);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR unk4;  // inferred
    /* 0x0C */ u16 unkC;      // inferred
    /* 0x0E */ u16 unkE;      // inferred
    /* 0x10 */ u16 unk10;     // inferred
    /* 0x12 */ s16 unk12;     // inferred
    /* 0x14 */ s16 unk14;     // inferred
    /* 0x16 */ u16 unk16;     // inferred
    /* 0x18 */ char pad18[8]; // maybe part of unk16[5]?
} DethfoData;                 // size = 0x20
extern u_long D_801B1698[];
extern s32 D_801EB5E0;
void func_801B147C(void);
extern DethfoData g_BattleEffectSlots[];

// Alignment 1 preserves the original unaligned vector copy.
typedef struct {
    u8 bytes[8];
} DethfoBlock;

static void func_801B0000(void) {
    D_801EB5D8 = g_dbIndex == 0 ? D_801D35D8 : D_801DF5D8;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801EB5DC = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B15CC(targetMask); }

extern /*?*/ s32 D_801D2058;

void func_801B0074(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    ModelRenderDesc* desc;
    u16 shade;
    s16 sum;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->unkE + effect->unk10;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy;
    matrix.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D2058;
    desc->flags = 8;
    shade = 0x80;
    desc->uvOffset = 0;
    desc->color = shade;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x10) {
        desc->color = shade - ((effect->AnimationFrame - 0x10) * 0x10);
    }
    D_801EB5D8 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EB5D8);
    if (effect->AnimationFrame >= 0x18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        sum = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = sum;
        if (sum < 0) {
            effect->unk14 = 0x7000;
        }
        effect->unkE += (u16)effect->unk12;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
    }
}

extern s32 D_801D327C;

void func_801B0234(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    ModelRenderDesc* desc;
    u16 shade;
    s16 sum;
    u16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->unkE;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy;
    matrix.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D327C;
    desc->flags = 8;
    shade = 0x80;
    desc->uvOffset = 0;
    desc->color = shade;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x10) {
        desc->color = shade - ((effect->AnimationFrame - 0x10) * 0x10);
    }
    D_801EB5D8 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EB5D8);
    if (effect->AnimationFrame >= 0x18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        sum = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = sum;
        if (sum < 0) {
            effect->unk14 = 0x7000;
        }
        effect->unkE += (u16)effect->unk12;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
    }
}

void func_801B03EC(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    ModelRenderDesc* desc;
    u16 shade;
    s16 sum;
    u16 nextFrame;

    rotation.vx = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->unkE;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy;
    matrix.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D327C;
    desc->flags = 8;
    shade = 0x80;
    desc->uvOffset = 0;
    desc->color = shade;
    desc->tpage = 0x20;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x12) {
        desc->color = shade - ((effect->AnimationFrame - 0x12) * 0x10);
    }
    D_801EB5D8 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EB5D8);
    if (effect->AnimationFrame >= 0x1A) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        sum = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = sum;
        if (sum < 0) {
            effect->unk14 = 0x7000;
        }
        effect->unkE += (u16)effect->unk12;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
    }
}

extern s8 D_801D34EC;
extern s8 D_801D34ED;
extern s8 D_801D34EE;
extern u16 D_801D34F0;

void func_801B05A4(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    DethfoData* effect;
    s8* colorR;
    s16 animFrame;
    s32 scale;
    s32 shade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->unk4, (s32)effect->unk14, (s32)-effect->unk12);
    animFrame = effect->AnimationFrame;
    shade = 0x80;
    if (animFrame >= 0x10) {
        shade = 0x80 - ((animFrame - 0x10) * 0x10);
    }
    colorR = &D_801D34EC;
    D_801D34EE = shade;
    D_801D34ED = shade;
    *colorR = shade;
    D_801D34F0 = effect->unkC;
    D_801EB5D8 = func_800D4D90((SpriteRenderDesc*)(colorR - 4), (u32**)g_cDb->unk70, 0xC, D_801EB5D8);
    if (effect->AnimationFrame >= 0x18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        scale = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = scale;
        if ((s16)scale < 0) {
            effect->unk14 = 0x7000;
        }
        if (effect->AnimationFrame >= 5) {
            effect->unkC++;
        }
        if ((s16)effect->unkC >= 0x10) {
            effect->unkC = 0xF;
        }
        effect->AnimationFrame++;
    }
}

extern s8 D_801D34F8;
extern s8 D_801D34F9;
extern s8 D_801D34FA;
extern s16 D_801D34FC;

void func_801B06F8(void) {
    SVECTOR rotation;
    VECTOR scale;
    MATRIX matrix;
    DethfoData* effect;
    s8* colorR;
    s32 shade;
    s32 scaleSum;

    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy;
    matrix.t[2] = effect->unk4.vz;
    scale.vx = scale.vy = scale.vz = effect->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    shade = 0x80;
    if (effect->AnimationFrame >= 0x10) {
        shade = 0x80 - ((effect->AnimationFrame - 0x10) * 0x10);
    }
    colorR = &D_801D34F8;
    D_801D34FA = shade;
    D_801D34F9 = shade;
    *colorR = shade;
    D_801D34FC = 0;
    D_801EB5D8 = func_800D4D90((SpriteRenderDesc*)(colorR - 4), (u32**)g_cDb->unk70, 0xC, D_801EB5D8);
    if (effect->AnimationFrame >= 0x18) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        scaleSum = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = scaleSum;
        if ((s16)scaleSum < 0) {
            effect->unk14 = 0x7000;
        }
        effect->AnimationFrame++;
    }
}

static void func_801B0880(void) {
    Lv5DeathData* effect;
    SpriteRenderDesc* desc;
    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    D_801D3508[0] = D_801D34D0[effect->AnimationFrame];
    desc = (SpriteRenderDesc*)((u8*)D_801D3508 - 8);
    D_801EB5D8 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EB5D8);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B094C(void) {
    Hari1000Data* effect;
    s32 duration;
    s16 size;
    s32 brightness;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    duration = 14;
    if (effect->unk18 != 0) {
        size = effect->DepthBias;
        D_801D350C.frameIndex = 7 - (effect->AnimationFrame >> 1);
        brightness = 0x80;
        if (effect->AnimationFrame >= 8) {
            brightness = 0x80 - (effect->AnimationFrame - 8) * 21;
        }
        D_801D350C.color.r = D_801D350C.color.g = D_801D350C.color.b = brightness;
    } else {
        duration = 7;
        size = 0x2000 - effect->AnimationFrame * 0x200;
        D_801D350C.frameIndex = effect->AnimationFrame;
    }
    BattleSetBillboardMatrix(&effect->Pos, (s16)size, effect->Scale);
    D_801EB5D8 = func_800D4D90(&D_801D350C, (u32**)g_cDb->unk70, 12, D_801EB5D8);
    if (effect->AnimationFrame >= duration) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
    }
}

void func_801B0ACC(void) {
    DethfoData* effect;
    DethfoData* base;
    DethfoData* spawn;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 44) {
            base = &g_BattleEffectSlots[BattleEffectRegister(func_801B06F8)];
            *(DethfoBlock*)&base->unk4 = *(DethfoBlock*)&effect->unk4;
            base->unk4.vy = 0;
            base->unk14 = 0;
            base->unk16 = (effect->unk14 << 12) / 6912;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0234)];
            *(DethfoBlock*)&spawn->unk4 = *(DethfoBlock*)&base->unk4;
            spawn->unkE = 0;
            spawn->unk10 = 0;
            spawn->unk12 = -128;
            spawn->unk14 = 0;
            spawn->unk16 = (effect->unk14 << 12) / 17200;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B03EC)];
            *(DethfoBlock*)&spawn->unk4 = *(DethfoBlock*)&base->unk4;
            spawn->unkE = 0;
            spawn->unk10 = 0;
            spawn->unk12 = -64;
            spawn->unk14 = 0;
            spawn->unk16 = (effect->unk14 << 12) / 23600;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            *(DethfoBlock*)&spawn->unk4 = *(DethfoBlock*)&base->unk4;
            spawn->unk4.vy = -(effect->unk14 >> 1);
            spawn->unkE = 0;
            spawn->unk10 = 0;
            spawn->unk12 = -128;
            spawn->unk14 = 0;
            spawn->unk16 = (effect->unk14 << 12) / 18000;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0074)];
            *(DethfoBlock*)&spawn->unk4 = *(DethfoBlock*)&base->unk4;
            spawn->unk4.vy = -(effect->unk14 >> 1);
            spawn->unkE = 0;
            spawn->unk10 = 512;
            spawn->unk12 = -64;
            spawn->unk14 = 0;
            spawn->unk16 = (effect->unk14 << 12) / 19200;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B05A4)];
            *(DethfoBlock*)&spawn->unk4 = *(DethfoBlock*)&base->unk4;
            spawn->unk4.vy = -(effect->unk14 >> 1);
            spawn->unkC = 0;
            spawn->unk12 = effect->unk14 >> 3;
            spawn->unk14 = 0;
            spawn->unk16 = (effect->unk14 << 12) / 9216;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0E34(void) {
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    DethfoData* effect;
    Hari1000Data* particle;
    Lv5DeathData* flash;
    s32 index;
    s32 i;
    s32 width;
    s16 brightness;
    s16 size;
    s32 velocityZ;
    s16* frame;

    if (D_80062D98 == 0) {
        effect = (DethfoData*)&g_BattleEffectSlots[g_BattleEffectCursor];
        if ((s16)effect->unkC < 18) {
            particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B094C)];
            rotation.vx = D_801D3518[(s16)effect->unkC];
            rotation.vy = D_801D3578[(s16)effect->unkC];
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            position.vx = 5200;
            position.vy = 0;
            position.vz = 0;
            ApplyMatrixSV(&matrix, &position, &position);
            position.vx += effect->unk4.vx;
            position.vy += effect->unk4.vy;
            position.vz += effect->unk4.vz;
            *(DethfoBlock*)&particle->Pos = *(DethfoBlock*)&position;
            particle->Velocity.vx = (effect->unk4.vx - position.vx) / 8;
            particle->Velocity.vy = (effect->unk4.vy - position.vy) / 8;
            particle->Velocity.vz = (effect->unk4.vz - position.vz) / 8;
            size = effect->unk14;
            particle->unk18 = 0;
            particle->Scale = -(size >> 2);
            effect->unkC++;
        }
        if ((u32)((u16)effect->AnimationFrame - 25) < 12) {
            width = 2600;
            index = 1300;
            for (i = 0; i < 2; i++) {
                flash = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0880)];
                flash->Pos.vx = effect->unk4.vx + rand() % width - index;
                flash->Pos.vy = effect->unk4.vy + rand() % width - index;
                flash->Pos.vz = effect->unk4.vz + rand() % width - index;
            }
        }
        if ((s16)effect->unkC < 62 && effect->AnimationFrame >= 46) {
            for (i = 0; i < 4; i++) {
                index = (s16)effect->unkC - 18;
                particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B094C)];
                rotation.vx = D_801D3518[index];
                rotation.vy = D_801D3578[index];
                rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                position.vx = 5200;
                position.vy = 0;
                position.vz = 0;
                ApplyMatrixSV(&matrix, &position, &position);
                position.vx += effect->unk4.vx;
                position.vy += effect->unk4.vy;
                position.vz += effect->unk4.vz;
                *(DethfoBlock*)&particle->Pos = *(DethfoBlock*)&effect->unk4;
                particle->Velocity.vx = (position.vx - effect->unk4.vx) / 21;
                particle->Velocity.vy = (position.vy - effect->unk4.vy) / 21;
                velocityZ = (position.vz - effect->unk4.vz) / 21;
                particle->Scale = 0;
                particle->Velocity.vz = velocityZ;
                particle->DepthBias = rand() % 7168 + 1024;
                particle->unk18 = 1;
                effect->unkC++;
            }
        }
        if (effect->AnimationFrame == 24) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->unk4), 0x175);
        } else if (effect->AnimationFrame == 45) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->unk4), 0x176);
        }
        if (effect->AnimationFrame < 10) {
            D_800F5B70.r = 0x20;
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            brightness = effect->AnimationFrame * 358;
        } else if (effect->AnimationFrame < 64) {
            brightness = 0xE00;
        } else {
            brightness = 0xE00 - (effect->AnimationFrame - 64) * 597;
            if (brightness < 0) {
                brightness = 0;
            }
        }
        if (effect->AnimationFrame == 58) {
            func_800D5774(D_801EB5E0);
        }
        if (effect->AnimationFrame >= 70) {
            brightness = 0;
            D_800F5B70.r = 0;
            effect->StartFrame = -1;
        }
        frame = &effect->AnimationFrame;
        D_800F5B74 = brightness;
        (*frame)++;
    }
}

void func_801B147C(void) {
    DethfoData* effect;
    DethfoData* nextEffect;
    s16 height;
    s32 index;
    DethfoData* slots;

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    index = BattleEffectRegister(func_801B0E34);
    slots = g_BattleEffectSlots;
    effect = &slots[index];
    BattleGetPartPosition(D_801EB5E0, g_BattleModels[D_801EB5E0].boneIndices[0], &effect->unk4);
    effect->unkC = 0;
    height = (u16)g_BattleModels[D_801EB5E0].collisionRadius + 0x200;
    effect->unk14 = height;
    if (height >= 0x76D) {
        effect->unk14 = 0x76C;
    }
    effect->unk4.vy = -effect->unk14;
    nextEffect = &slots[BattleEffectRegister(func_801B0ACC)];
    *(DethfoBlock*)&nextEffect->unk4 = *(DethfoBlock*)&effect->unk4;
    nextEffect->unk14 = (u16)effect->unk14 * 2;
}

void func_801B15CC(s32 targetMask) {
    s32 i;
    s32 count;

    D_801EB5DC = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1698, 0, 0, 0);
    for (i = 0, count = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                D_801EB5E0 = i;
            }
        }
    }
    BattleEffectRegister(func_801B147C);
    BattleAkaoCommand(0x20, BattleEntityGetStereoPan(targetMask), 0x174);
}
