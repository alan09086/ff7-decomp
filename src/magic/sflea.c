//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    CVECTOR color;
    s16 scale;
} SfleaScreenFade;

extern SfleaScreenFade D_801EBD5C;
extern s16 D_800F836C;
extern u16 D_801D3C90[];
extern u16 D_801D3CF0[];

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR unk4;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    s16 unk12;
    s16 unk14;
    u16 unk16;
    char pad18[8];
} DethfoData;

typedef struct {
    u8 bytes[8];
} SVectorBlock; // size:0x8

extern s32 D_801D39F4;
extern s32 D_801EBD58;
void func_801B0F7C(void);

extern u16 D_801D3C48[];
extern u16 D_801D3C80[2];
extern DethfoData g_BattleEffectSlots[];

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
extern char D_801D3D50[];
extern char D_801DFD50[];
extern void* D_801EBD50;
extern Lv5DeathData* D_801EBD54;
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
extern SpriteRenderDesc D_801D3C84;

void func_801B1D3C(s32 targetMask);

static void func_801B0000(void) {
    D_801EBD50 = g_dbIndex == 0 ? D_801D3D50 : D_801DFD50;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801EBD54 = -1;
    }
}

static void func_801B0054(s32 targetMask) { func_801B1D3C(targetMask); }

void func_801B0074(s32 r, s32 g, s32 b) {
    POLY_F4* quad;
    s32 count;
    s32 left;
    s32 right;
    s32 color;
    s32 rowStep;
    s32 i;

    quad = D_801EBD50;
    count = 30;
    left = 0;
    right = 319;
    rowStep = 0x60000;
    color = (r & 0xFF) | ((g & 0xFF) << 8) | ((b & 0xFF) << 16);
    for (i = 0; i < count; i++) {
        *(s32*)&quad->x2 = left;
        left += rowStep;
        *(s32*)&quad->x3 = right;
        right += rowStep;
        *(s32*)&quad->x0 = left;
        *(s32*)&quad->x1 = right;
        *(s32*)&quad->r0 = color;
        setPolyF4(quad);
        addPrim(&g_cDb->unk70[0xFFF], quad);
        quad++;
    }
    D_801EBD50 = quad;
}

extern /*?*/ s32 D_801D27D0;

void func_801B0144(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    DethfoData* effect;
    ModelRenderDesc* desc;
    s16 scaleFactor;
    s16 brightness;
    u16 frame;
    u16 speed;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vx = 0;
    rotation.vy = effect->unkE + effect->unk10;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->unk4.vx;
    matrix.t[1] = effect->unk4.vy;
    matrix.t[2] = effect->unk4.vz;
    scaleFactor = effect->unk14;
    scale.vz = scaleFactor;
    scale.vy = scaleFactor;
    scale.vx = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D27D0;
    desc->flags = 8;
    desc->uvOffset = 0;
    brightness = 0x80;
    desc->color = brightness;
    desc->tpage = 0x40;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x16) {
        desc->color = brightness - ((effect->AnimationFrame - 0x16) * 0x10);
    }
    D_801EBD50 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EBD50);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk14 = (u16)effect->unk14 + effect->unk16;
        if (effect->unk14 < 0) {
            effect->unk14 = 0x7000;
        }
        speed = effect->unkE;
        frame = (u16)effect->AnimationFrame + 1;
        effect->unkE = speed + (u16)effect->unk12;
        effect->AnimationFrame = frame;
    }
}

void func_801B0304(void) {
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
    desc->model = &D_801D39F4;
    desc->flags = 8;
    shade = 0x80;
    desc->uvOffset = 0;
    desc->color = shade;
    desc->tpage = 0x40;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x16) {
        desc->color = shade - ((effect->AnimationFrame - 0x16) * 0x10);
    }
    D_801EBD50 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EBD50);
    if (effect->AnimationFrame >= 0x1E) {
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

void func_801B04BC(void) {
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
    desc->model = &D_801D39F4;
    desc->flags = 8;
    shade = 0x80;
    desc->uvOffset = 0;
    desc->color = shade;
    desc->tpage = 0x40;
    desc->clut = 0;
    if (effect->AnimationFrame >= 0x18) {
        desc->color = shade - ((effect->AnimationFrame - 0x18) * 0x10);
    }
    D_801EBD50 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EBD50);
    if (effect->AnimationFrame >= 0x20) {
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

extern s8 D_801D3C64;
extern s8 D_801D3C65;
extern s8 D_801D3C66;
extern u16 D_801D3C68;

void func_801B0674(void) {
    s32 unused[14]; // 56 bytes of frame that the function never uses
    DethfoData* effect;
    s32 brightness;
    s8* slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->unk4, effect->unk14, -effect->unk12);
    brightness = 0x80;
    if (effect->AnimationFrame >= 0x16) {
        brightness = 0x80 - ((effect->AnimationFrame - 0x16) * 0x10);
    }
    slot = &D_801D3C64;
    D_801D3C66 = brightness;
    D_801D3C65 = brightness;
    *slot = brightness;
    D_801D3C68 = effect->unkC;
    D_801EBD50 = func_800D4D90((SpriteRenderDesc*)(slot - 4), g_cDb->unk70, 0xC, D_801EBD50);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk14 = (u16)effect->unk14 + effect->unk16;
        if (effect->unk14 < 0) {
            effect->unk14 = 0x7000;
        }
        if (effect->AnimationFrame >= 5) {
            effect->unkC += 1;
        }
        if (effect->unkC >= 0x10) {
            effect->unkC = 0xF;
        }
        effect->AnimationFrame++;
    }
}

void func_801B07C8(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR corners[4];
    POLY_FT4* quad;
    DethfoData* effect;
    s16 scaleFactor;
    s16 animationFrame;
    s32 brightness;
    s32 otz;
    s32 otIndex;
    s32 p;
    s32 flag;
    s16 newScale;

    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->unk4.vx;
    brightness = 0x80;
    matrix.t[1] = (s32)effect->unk4.vy;
    matrix.t[2] = (s32)effect->unk4.vz;
    scaleFactor = effect->unk14;
    scale.vx = scale.vy = scale.vz = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    corners[0].vx = -0x120;
    corners[0].vy = -0x120;
    corners[0].vz = 0;
    corners[1].vx = 0x120;
    corners[1].vy = -0x120;
    corners[1].vz = 0;
    corners[2].vx = -0x120;
    corners[2].vy = 0x120;
    corners[2].vz = 0;
    corners[3].vx = 0x120;
    corners[3].vy = 0x120;
    corners[3].vz = 0;
    animationFrame = effect->AnimationFrame;
    quad = D_801EBD50;
    if (animationFrame >= 0x16) {
        brightness -= (animationFrame - 0x16) * 0x10;
    }
    brightness = brightness | (brightness << 8) | (brightness << 0x10);
    otz = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&quad->x0, (long*)&quad->x1,
                      (long*)&quad->x2, (long*)&quad->x3, &p, &flag);
    setPolyFT4(quad);
    *(s32*)&quad->r0 = brightness | 0x2E000000;
    quad->tpage = 0x4F;
    quad->clut = 0x7908;
    *(u16*)&quad->u0 = 0x8000;
    *(u16*)&quad->u1 = 0x8080;
    *(u16*)&quad->u2 = 0xFF00;
    *(u16*)&quad->u3 = 0xFF80;
    otIndex = otz >> 2;
    addPrim(&g_cDb->unk70[otIndex], quad);
    quad = quad + 1;
    D_801EBD50 = quad;
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        newScale = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = newScale;
        if (newScale < 0) {
            effect->unk14 = 0x7000;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s8 D_801D3C70;
extern s8 D_801D3C71;
extern s8 D_801D3C72;
extern s16 D_801D3C74;

void func_801B0A3C(void) {
    SVECTOR rotation;
    VECTOR scale;
    MATRIX matrix;
    DethfoData* effect;
    s16 scaleFactor;
    s16 animationFrame;
    u8 brightness;
    s8* slot;
    s16 newScale;

    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = (s32)effect->unk4.vx;
    matrix.t[1] = (s32)effect->unk4.vy;
    matrix.t[2] = (s32)effect->unk4.vz;
    scaleFactor = effect->unk14;
    scale.vx = scale.vy = scale.vz = scaleFactor;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    animationFrame = effect->AnimationFrame;
    brightness = 0x80;
    if (animationFrame >= 0x16) {
        brightness -= (animationFrame - 0x16) * 0x10;
    }
    slot = &D_801D3C70;
    D_801D3C72 = brightness;
    D_801D3C71 = brightness;
    *slot = brightness;
    D_801D3C74 = 0;
    D_801EBD50 = func_800D4D90((SpriteRenderDesc*)(slot - 4), g_cDb->unk70, 0xC, D_801EBD50);
    if (effect->AnimationFrame >= 0x1E) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        newScale = (u16)effect->unk14 + effect->unk16;
        effect->unk14 = newScale;
        if (newScale < 0) {
            effect->unk14 = 0x7000;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B0BC4(void) {
    Lv5DeathData* effect;
    SpriteRenderDesc* desc;
    effect = (Lv5DeathData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1800, 0);
    D_801D3C80[0] = D_801D3C48[effect->AnimationFrame];
    desc = (SpriteRenderDesc*)((u8*)D_801D3C80 - 8);
    D_801EBD50 = func_800D4D90(desc, g_cDb->unk70, 12, D_801EBD50);
    if (effect->AnimationFrame >= 11) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B0C90(void) {
    Hari1000Data* effect;
    s32 duration;
    s16 size;
    s32 brightness;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    duration = 14;
    if (effect->unk18 != 0) {
        size = effect->DepthBias;
        D_801D3C84.frameIndex = 7 - (effect->AnimationFrame >> 1);
        brightness = 0x80;
        if (effect->AnimationFrame >= 8) {
            brightness = 0x80 - (effect->AnimationFrame - 8) * 21;
        }
        D_801D3C84.color.r = D_801D3C84.color.g = D_801D3C84.color.b = brightness;
    } else {
        duration = 7;
        size = 0x2000 - effect->AnimationFrame * 0x200;
        D_801D3C84.frameIndex = effect->AnimationFrame;
    }
    BattleSetBillboardMatrix(&effect->Pos, (s16)size, effect->Scale);
    D_801EBD50 = func_800D4D90(&D_801D3C84, (u32**)g_cDb->unk70, 12, D_801EBD50);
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

void func_801B07C8(void);

void func_801B0E10(void) {
    DethfoData* effect;
    DethfoData* first;
    DethfoData* second;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0x2C) {
            first = &g_BattleEffectSlots[BattleEffectRegister(func_801B07C8)];
            *(SVectorBlock*)&first->unk4 = *(SVectorBlock*)&effect->unk4;
            first->unk4.vy = 0;
            first->unk14 = 0;
            first->unk16 = (effect->unk14 << 0xC) / 6912;
            second = &g_BattleEffectSlots[BattleEffectRegister(func_801B0674)];
            *(SVectorBlock*)&second->unk4 = *(SVectorBlock*)&first->unk4;
            second->unk4.vy = -((s32)((u16)effect->unk14 << 0x10) >> 0x11);
            second->unkC = 0;
            second->unk12 = (s32)((u16)effect->unk14 << 0x10) >> 0x13;
            second->unk14 = 0;
            second->unk16 = (effect->unk14 << 0xC) / 9216;
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

void func_801B0F7C(void) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    DethfoData* effect;
    Hari1000Data* particle;
    DethfoData* spark;
    s32 i;
    s32 yaw;
    s32 spread;
    s16* event;
    s16 scale;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->unkC < 18) {
            particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0C90)];
            rotation.vx = D_801D3C90[effect->unkC];
            rotation.vy = D_801D3CF0[effect->unkC];
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            pos.vx = 5200;
            pos.vy = 0;
            pos.vz = 0;
            ApplyMatrixSV(&matrix, &pos, &pos);
            pos.vx += effect->unk4.vx;
            pos.vy += effect->unk4.vy;
            pos.vz += effect->unk4.vz;
            *(SVectorBlock*)&particle->Pos = *(SVectorBlock*)&pos;
            particle->Velocity.vx = (effect->unk4.vx - pos.vx) / 8;
            particle->Velocity.vy = (effect->unk4.vy - pos.vy) / 8;
            particle->Velocity.vz = (effect->unk4.vz - pos.vz) / 8;
            particle->Scale = -(effect->unk14 >> 2);
            particle->unk18 = 0;
            effect->unkC++;
        }
        if ((u32)((u16)effect->AnimationFrame - 25) < 12) {
            spread = 2600;
            yaw = 1300;
            for (i = 0; i < 2; i++) {
                spark = &g_BattleEffectSlots[BattleEffectRegister(func_801B0BC4)];
                spark->unk4.vx = effect->unk4.vx + rand() % spread - yaw;
                spark->unk4.vy = effect->unk4.vy + rand() % spread - yaw;
                spark->unk4.vz = effect->unk4.vz + rand() % spread - yaw;
            }
        }
        if (effect->unkC < 62 && effect->AnimationFrame >= 46) {
            for (i = 0; i < 4; i++) {
                yaw = effect->unkC - 18;
                particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0C90)];
                rotation.vx = D_801D3C90[yaw];
                rotation.vy = D_801D3CF0[yaw];
                rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                pos.vx = 5200;
                pos.vy = 0;
                pos.vz = 0;
                ApplyMatrixSV(&matrix, &pos, &pos);
                pos.vx += effect->unk4.vx;
                pos.vy += effect->unk4.vy;
                pos.vz += effect->unk4.vz;
                *(SVectorBlock*)&particle->Pos = *(SVectorBlock*)&effect->unk4;
                particle->Velocity.vx = (pos.vx - effect->unk4.vx) / 21;
                particle->Velocity.vy = (pos.vy - effect->unk4.vy) / 21;
                particle->Velocity.vz = (pos.vz - effect->unk4.vz) / 21;
                particle->Scale = 0;
                particle->DepthBias = rand() % 7168 + 1024;
                particle->unk18 = 1;
                effect->unkC++;
            }
            for (i = 0; i < 4; i++) {
                particle = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0C90)];
                spread = rand() % 4096;
                yaw = rand() % 4096;
                rotation.vx = spread;
                rotation.vy = yaw;
                rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                pos.vx = 5200;
                pos.vy = 0;
                pos.vz = 0;
                ApplyMatrixSV(&matrix, &pos, &pos);
                pos.vx += effect->unk4.vx;
                pos.vy += effect->unk4.vy;
                pos.vz += effect->unk4.vz;
                *(SVectorBlock*)&particle->Pos = *(SVectorBlock*)&effect->unk4;
                particle->Velocity.vx = (pos.vx - effect->unk4.vx) / 21;
                particle->Velocity.vy = (pos.vy - effect->unk4.vy) / 21;
                particle->Velocity.vz = (pos.vz - effect->unk4.vz) / 21;
                particle->Scale = 0;
                particle->DepthBias = rand() % 7168 + 1024;
                particle->unk18 = 1;
            }
        }
        if (effect->AnimationFrame == 24) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->unk4), 0x175);
        } else if (effect->AnimationFrame == 45) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&effect->unk4), 0x176);
        }
        if (effect->AnimationFrame < 10) {
            D_801EBD5C.color.r = D_801EBD5C.color.g = D_801EBD5C.color.b = 255;
            D_801EBD5C.color.cd = 1;
            scale = effect->AnimationFrame * 409;
        } else {
            scale = 4096;
            if (effect->AnimationFrame >= 71) {
                scale = 4096 - (effect->AnimationFrame - 71) * 682;
                if (scale < 0) {
                    scale = 0;
                }
            }
        }
        if (effect->AnimationFrame == 65) {
            if ((D_800F836C >> D_801EBD58) & 1) {
                event = BattleEventQueuePush(6);
            } else {
                event = BattleEventQueuePush(9);
            }
            event[0] = D_801EBD58;
        }
        if (effect->AnimationFrame >= 77) {
            D_801EBD5C.color.cd = 0;
            effect->StartFrame = -1;
        }
        D_801EBD5C.scale = scale;
        effect->AnimationFrame++;
    }
}

void func_801B17C8(void) {
    DethfoData* second;
    DethfoData* effect;
    s16 scale;
    SVECTOR* pos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0F7C)];
    pos = &effect->unk4;
    BattleGetPartPosition(D_801EBD58, g_BattleModels[D_801EBD58].boneIndices[0], pos);
    effect->unkC = 0;
    scale = (u16)g_BattleModels[D_801EBD58].collisionRadius + 0x200;
    effect->unk14 = scale;
    if (scale >= 0x76D) {
        effect->unk14 = 0x76C;
    }
    effect->unk4.vy = -(u16)effect->unk14;
    second = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E10)];
    *(SVectorBlock*)&second->unk4 = *(SVectorBlock*)&effect->unk4;
    second->unk14 = (u16)effect->unk14 * 2;
    BattleAkaoCommand(0x20, BattlePositionToStereoPan(pos), 0x174);
}

typedef struct {
    s16 blendAlpha;
    s16 unk24;
    u8 colorR;
    u8 colorG;
    u8 colorB;
    u8 pad7;
} SavedModelState;

void DpqColor(CVECTOR* color, s32 depth, CVECTOR* out);
extern u8 D_800F8380;
extern SavedModelState D_801EBD64[10];

void func_801B1938(void) {
    u8 color[3];
    DethfoData* effect;
    BattleModel* model;
    s16* blend;
    u8* modelColor;
    u8* flags;
    u8* initialFlags;
    s32 i;
    s32 fade;
    s32 frame;
    s32 modelOffset;
    s32 savedOffset;
    u8* enabled;
    s16 screenFade;
    u16* animationFrame;

    enabled = &D_801EBD5C.color.cd;
    if (*enabled != 0) {
        SetFarColor(D_801EBD5C.color.r, D_801EBD5C.color.g, D_801EBD5C.color.b);
        color[0] = color[1] = color[2] = 0;
        DpqColor((CVECTOR*)color, D_801EBD5C.scale, (CVECTOR*)color);
        *enabled = 1;
        func_801B0074(color[0], color[1], color[2]);
        D_800F8380 |= 7;
    } else {
        D_800F8380 &= 0xF8;
    }
    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            i = 0;
            model = g_BattleModels;
            modelColor = &model->colorR;
            blend = &model->blendAlpha;
            initialFlags = &model->specialFlags;
            for (; i < 10; i++) {
                D_801EBD64[i].blendAlpha = blend[i * (sizeof(BattleModel) / sizeof(*blend))];
                D_801EBD64[i].unk24 = g_BattleModels[i].unk24;
                D_801EBD64[i].colorR = *modelColor;
                D_801EBD64[i].colorG = g_BattleModels[i].colorG;
                D_801EBD64[i].colorB = g_BattleModels[i].colorB;
                initialFlags[i * sizeof(BattleModel)] |= 1;
                blend[i * (sizeof(BattleModel) / sizeof(*blend))] = 0;
                model[i].colorB = 0;
                model[i].colorG = 0;
                *modelColor = 0;
                modelColor += sizeof(BattleModel);
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 8) {
            fade = frame << 9;
            for (modelOffset = 9 * sizeof(BattleModel); modelOffset >= 0; modelOffset -= sizeof(BattleModel)) {
                ((BattleModel*)((u8*)g_BattleModels + modelOffset))->blendAlpha = fade;
            }
        } else if (frame >= 85) {
            fade = 0x1000 - ((frame - 85) << 9);
            if (fade < 0) {
                fade = 0;
            }
            for (modelOffset = 9 * sizeof(BattleModel); modelOffset >= 0; modelOffset -= sizeof(BattleModel)) {
                ((BattleModel*)((u8*)g_BattleModels + modelOffset))->blendAlpha = fade;
            }
        }
        frame = effect->AnimationFrame;
        if (frame < 8) {
            screenFade = frame << 9;
            if (screenFade > 0x1000) {
                screenFade = 0x1000;
            }
        } else {
            screenFade = 0x1000;
            if (frame >= 85) {
                screenFade = 0x1000 - ((frame - 85) << 9);
                if (screenFade < 0) {
                    screenFade = 0;
                }
            }
        }
        if (effect->AnimationFrame == 8) {
            BattleEffectRegister(func_801B17C8);
        }
        if (effect->AnimationFrame >= 93) {
            i = 0;
            savedOffset = 0;
            flags = &g_BattleModels[0].specialFlags;
            for (; i < 10; i++) {
                *flags &= 0xFE;
                g_BattleModels[i].blendAlpha = ((SavedModelState*)((u8*)D_801EBD64 + savedOffset))->blendAlpha;
                g_BattleModels[i].unk24 = ((SavedModelState*)((u8*)D_801EBD64 + savedOffset))->unk24;
                g_BattleModels[i].colorR = ((SavedModelState*)((u8*)D_801EBD64 + savedOffset))->colorR;
                g_BattleModels[i].colorG = ((SavedModelState*)((u8*)D_801EBD64 + savedOffset))->colorG;
                g_BattleModels[i].colorB = ((SavedModelState*)((u8*)D_801EBD64 + savedOffset))->colorB;
                savedOffset += sizeof(SavedModelState);
                flags += sizeof(BattleModel);
            }
            screenFade = 0;
            effect->StartFrame = -1;
        }
        D_800F5B74 = screenFade;
        animationFrame = (u16*)&effect->AnimationFrame;
        (*animationFrame)++;
    }
}

void func_801B1938(void);
extern u8 D_800F5B70;
extern u8 D_800F5B71;
extern u8 D_800F5B72;
extern u_long D_801B1E10[];

void func_801B1D3C(s32 targetMask) {
    s32 bit;
    s32 count;

    D_801EBD54 = (Lv5DeathData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B1E10, 0, 0, 0);
    bit = 0;
    count = 0;
    for (; bit < 0xA; bit++) {
        if ((targetMask >> bit) & 1) {
            count++;
            if (count == 1) {
                D_801EBD58 = bit;
            }
        }
    }
    BattleEffectRegister(func_801B1938);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    D_801EBD5C.color.cd = 0;
}
