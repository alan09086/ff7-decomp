//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    SVECTOR Pos;
    char pad0C[8];
    s16 Angle;
    s16 AngleStep;
    s16 Radius;
    char pad1A[6];
} LaserOrbitData;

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
} Hari1000Data; // size:0x20

typedef struct {
    s16 InUse;
    s16 unk02;
    SVECTOR unk4;
    SVECTOR unkC;
} ItoSlot; // size:0x14

extern u8 D_800FA6D4;

extern u8 D_801B5578[2][0xC000];
extern ItoSlot D_801CD57C[200];
extern void* D_801CD578;
extern Hari1000Data g_BattleEffectSlots[];
extern u16 D_801B5568[2];
extern SpriteAnim* D_801B556C[];

void func_801B0D98(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B0D98(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801CD578 = D_801B5578[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

extern s32 D_801B551C;
extern s16 D_801B555C;
extern s16 D_801B5550;
void func_801B0440(void);
void func_801B076C(void);

void func_801B008C(void) {
    Hari1000Data* effect;
    s16* frameSlot;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x3000, 0);
    frameSlot = &D_801B555C;
    *frameSlot = effect->AnimationFrame % D_801B551C;
    D_801CD578 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801CD578);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0178(void) {
    Hari1000Data* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801B5568[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B5568 - 8);
    desc->frames = D_801B556C[effect->DepthBias];
    D_801CD578 = func_800D4D90(desc, g_cDb->unk70, 12, D_801CD578);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801B556C[effect->DepthBias]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

ItoSlot* func_801B0268(void) {
    s16 i;

    for (i = 0; i < 200; i++) {
        if (D_801CD57C[i].InUse == 0) {
            D_801CD57C[i].InUse = 1;
            D_801CD57C[i].unk02 = 0;
            return &D_801CD57C[i];
        }
    }
    return NULL;
}

void func_801B02F4(u32 arg0) {
    LINE_F2* line;
    long p;
    long flag;
    s32 otz;
    s16 i;
    u8 lineColor;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    i = 0;
    do {
        if (D_801CD57C[i].InUse != 0) {
            line = D_801CD578;
            SetLineF2(line);
            line->code = 0x42;
            RotTransPers(&D_801CD57C[i].unk4, (long*)&line->x0, &p, &flag);
            otz = RotTransPers(&D_801CD57C[i].unkC, (long*)&line->x1, &p, &flag);
            if (otz > 0) {
                lineColor = arg0 >> 1;
                line->b0 = lineColor;
                line->g0 = lineColor;
                line->r0 = lineColor;
                AddPrim(&g_cDb->unk70[otz >> 2], line);
                D_801CD578 = line + 1;
            }
        }
        i++;
    } while (i < 200);
}

void func_801B0440(void) {
    Hari1000Data* effect;
    s16 i;
    s16 brightness;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame >= 0x20) {
        brightness = (0x28 - effect->AnimationFrame) << 4;
    } else {
        brightness = 0x80;
    }
    func_801B02F4(brightness);
    if (D_80062D98 == 0) {
        for (i = 0; i < 200; i++) {
            if (D_801CD57C[i].InUse != 0) {
                if (++D_801CD57C[i].unk02 == 10) {
                    D_801CD57C[i].InUse = 0;
                }
            }
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

static void func_801B0574(LaserOrbitData* effect, SVECTOR* pos) {
    pos->vx = effect->Pos.vx + ((rcos(effect->Angle) * effect->Radius) >> 12);
    pos->vy = effect->Pos.vy;
    pos->vz = effect->Pos.vz + ((rsin(effect->Angle) * effect->Radius) >> 12);
}

void func_801B0604(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    Hari1000Data* effect;
    ItoSlot* slot;
    s16 animFrame;
    s16 rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        slot = func_801B0268();
        if (slot != NULL) {
            func_801B0574((LaserOrbitData*)effect, &slot->unk4);
        }
        if (effect->AnimationFrame < 0xA) {
            effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
            effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
            effect->unk18 = (s32)(rsin(effect->AnimationFrame * 0xC8) * effect->Rotation) >> 0xC;
        } else {
            effect->Scale = (u16)effect->Scale + (u16)effect->DepthBias;
            effect->Pos.vy = (u16)effect->Pos.vy - 5;
        }
        if (effect->AnimationFrame >= 0x15) {
            rotation = effect->unk18;
            effect->unk18 = rotation + rotation / 64;
        }
        if (slot != NULL) {
            func_801B0574((LaserOrbitData*)effect, &slot->unkC);
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x28) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B076C(void) {
    s32 unused[2]; // The original frame reserves eight unused bytes.
    SVECTOR offset;
    SVECTOR targetPos;
    MATRIX matrix;
    Hari1000Data* effect;
    Hari1000Data* slot;
    s16 i;
    s16 height;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B008C)];
            slot->Velocity.vx = slot->Velocity.vy = 0;
            slot->Velocity.vy = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            offset.vx = offset.vy = 0;
            offset.vz = 400;
            RotMatrixYXZ(&slot->Velocity, &matrix);
            ApplyMatrixSV(&matrix, &offset, &offset);
            slot->Pos.vx = effect->Pos.vx += offset.vx;
            slot->Pos.vy = effect->Pos.vy += offset.vy;
            slot->Pos.vz = effect->Pos.vz += offset.vz;
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[D_800FA6D4].boneIndices[10], &targetPos);
            height = targetPos.vy - 200;
            for (i = 0; i < 20; i++) {
                slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0604)];
                slot->Pos.vx = effect->Pos.vx;
                slot->Pos.vy = effect->Pos.vy;
                slot->Pos.vz = effect->Pos.vz;
                slot->Velocity.vx = (effect->Velocity.vx - slot->Pos.vx) / 10;
                slot->Velocity.vy = ((s16)(height / 20) * i - slot->Pos.vy) / 10;
                slot->Velocity.vz = (effect->Velocity.vz - slot->Pos.vz) / 10;
                if (!(i & 1)) {
                    slot->Scale = rand() % 512 - 256;
                    slot->DepthBias = D_801B5550 * 384;
                } else {
                    slot->Scale = rand() % 512 + 1792;
                    slot->DepthBias = D_801B5550 * -384;
                }
                slot->unk18 = 0;
                slot->Rotation = ((rsin(i * 102) * 600) >> 12) + (s16)(600 + ((rsin(i * 800) * 200) >> 12));
            }
        }
        if (effect->AnimationFrame == 36) {
            BattleSpawnFloatingIcon(effect->FrameIndex, 0x33);
            func_800D5774(effect->FrameIndex);
        }
        if ((u32)((u16)effect->AnimationFrame - 17) < 14) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0178)];
            BattleGetPartPosition(effect->FrameIndex, g_BattleModels[D_800FA6D4].boneIndices[0], &slot->Pos);
            slot->Pos.vx += rand() % 1000 - 500;
            slot->Pos.vy += rand() % 1000 - 500;
            slot->Pos.vz += rand() % 1000 - 500;
            slot->DepthBias = rand() % 2;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 50) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0CA8(s32 arg0, s32 arg1) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B076C)];
    BattleGetPartPosition(arg1, g_BattleModels[arg1].boneIndices[8], &effect->Pos);
    BattleGetPartPosition(arg0, g_BattleModels[arg0].boneIndices[0], &effect->Velocity);
    effect->FrameIndex = arg0;
    if (effect->Pos.vz > effect->Velocity.vz) {
        D_801B5550 = -1;
    }
    BattleEffectRegister(func_801B0440);
}

void func_800BBA84(u16 effectId, s32 callbackArg, s32 flags);
void func_801B0CA8(s32 arg0, s32 arg1);
extern u_long D_801B0E70[];
extern u_long D_801B50D8[];

void func_801B0D98(s32 targetMask, s32 callbackArg) {
    s16 i;

    BattleEffectRegister(func_801B0020);
    BattleSetLoadTimToVram(D_801B50D8, 0, 0, 0);
    BattleSetLoadTimToVram(D_801B0E70, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B0CA8);
    func_800BBA84(0x6A, callbackArg, 0x40);
    for (i = 0; i < 200; i++) {
        D_801CD57C[i].InUse = 0;
    }
}
