//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR unk0C;
    /* 0x14 */ s16 TargetIndex;
    /* 0x16 */ s16 Scale;     // 0x1000 == 1.0
    /* 0x18 */ s16 ScaleStep; // seeded 0x200
    /* 0x1A */ u16 Flags;
    /* 0x1C */ s16 DepthBias;
    /* 0x1E */ char pad1E[2];
} ThunderData; // size:0x20

typedef struct {
    u8 bytes[8];
} Block;

extern ThunderData g_BattleEffectSlots[];
extern SVECTOR D_801C5560;
extern SVECTOR D_801C5630;
extern void* D_801E5640;
extern u8 D_801C5640[2][MAGIC_PAGE_SIZE];
extern EffectModel D_801C3740;
extern s32 D_801C5638;
extern s32 D_801E5644;
extern MATRIX D_801C55C0;
extern s16 D_801C55BA[1];
extern s16 D_801C55F6;
extern MATRIX D_801C55FC;
extern MATRIX* D_801C561C;
extern MATRIX D_801C5540;
extern SpriteRenderDesc D_801C5534;
extern ModelRenderDesc D_801C5504;
extern MATRIX D_801C5514;

void func_801B2220(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B2220(targetMask, callbackArg);
    return &D_801C3740;
}

void func_801B0028(void) {
    s32* p = (s32*)0x1F800008;
    s32* flag = (s32*)0x1F80000C;
    DVECTOR* screen = (DVECTOR*)0x1F800010;
    SVECTOR* position = (SVECTOR*)0x1F800000;
    ThunderData* effect;
    LINE_F2* line;
    s32 frame;
    s32 weight;
    s32 inverseWeight;
    s32 halfSize;
    s32 coordinate;
    s32 lower;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        weight = (frame << 12) / 5;
        inverseWeight = 0x1000 - weight;
        effect->Pos.vx = position->vx = (effect->unk0C.vx * weight + effect->Pos.vx * inverseWeight) >> 12;
        effect->Pos.vy = position->vy = (effect->unk0C.vy * weight + effect->Pos.vy * inverseWeight) >> 12;
        effect->Pos.vz = position->vz = (effect->unk0C.vz * weight + effect->Pos.vz * inverseWeight) >> 12;
        halfSize = 320;
    } else if (frame - 5 < 5) {
        position->vx = effect->unk0C.vx;
        position->vy = effect->unk0C.vy;
        position->vz = effect->unk0C.vz;
        halfSize = 320 + ((frame - 5) * -304) / 5;
    } else if (effect->StartFrame + frame < 65) {
        halfSize = 16;
        position->vx = effect->unk0C.vx;
        position->vy = effect->unk0C.vy;
        position->vz = effect->unk0C.vz;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(position, (s32*)screen, p, flag);
    if (!(*flag & 0x60000)) {
        line = D_801E5640;
        *(u32*)line = 0x03000000;
        PSYZ_TAG_WORD(line, 0x03000000);
        *(u32*)&line->r0 = 0x40FFFFFF;
        line->x0 = line->x1 = screen->vx;
        lower = screen->vy - halfSize;
        if (lower < 0) {
            lower = 0;
        }
        line->y0 = lower;
        coordinate = screen->vy + halfSize;
        if (coordinate > 166) {
            coordinate = 166;
        }
        line->y1 = coordinate;
        AddPrim(&g_cDb->unk4080[1], line++);
        *(u32*)line = 0x03000000;
        PSYZ_TAG_WORD(line, 0x03000000);
        *(u32*)&line->r0 = 0x40FFFFFF;
        line->y0 = line->y1 = screen->vy;
        lower = screen->vx - halfSize;
        if (lower < 0) {
            lower = 0;
        }
        line->x0 = lower;
        coordinate = screen->vx + halfSize;
        if (coordinate > 320) {
            coordinate = 320;
        }
        line->x1 = coordinate;
        AddPrim(&g_cDb->unk4080[1], line);
        D_801E5640 = line + 1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

void func_801B03A0(void) {
    s32* p = (s32*)0x1F800000;
    s32* flag = (s32*)0x1F800004;
    DVECTOR* screen = (DVECTOR*)0x1F800008;
    s32* offsetX = (s32*)0x1F80000C;
    s32* offsetY = (s32*)0x1F800010;
    ThunderData* effect;
    s32 frame;
    s32 phaseFrame;
    s32 x;
    s32 y;
    s32* translation;
    s32* flags;
    MATRIX* matrix;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        x = -(frame * 80) / 5 + 80;
        y = -(frame * 60) / 5 + 60;
    } else if ((phaseFrame = frame - 5) < 2) {
        x = 0;
        y = 0;
    } else if ((phaseFrame = frame - 7) < 6) {
        x = 0;
        y = 0;
        if (phaseFrame & 1) {
            if (D_80062D98 == 0) {
                effect->AnimationFrame++;
            }
            return;
        }
    } else if (effect->StartFrame + frame < 65) {
        x = 0;
        y = 0;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&effect->Pos, (s32*)screen, p, flag);
    if (!(*flag & 0x60000)) {
        ReadGeomOffset(offsetX, offsetY);
        translation = D_801C5514.t;
        screen->vx -= *offsetX;
        screen->vy -= *offsetY;
        translation[0] = (screen->vx + x) << 3;
        translation[1] = (screen->vy - y) << 3;
        D_801C5514.t[2] = ReadGeomScreen() << 3;
        matrix = &D_801C5514;
        flags = &D_801C5504.flags;
        *flags = 0xA0;
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        desc = &D_801C5504;
        D_801E5640 = func_800D29D4(desc, &g_cDb->unk4080[1], 0, D_801E5640);
        translation[0] = (screen->vx - x) << 3;
        *flags |= MODEL_MIRROR_X;
        SetTransMatrix(matrix);
        D_801E5640 = func_800D29D4(desc, &g_cDb->unk4080[1], 0, D_801E5640);
        translation[1] = (screen->vy + y) << 3;
        *flags |= MODEL_MIRROR_Y;
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        D_801E5640 = func_800D29D4(desc, &g_cDb->unk4080[1], 0, D_801E5640);
        translation[0] = (screen->vx + x) << 3;
        *flags &= ~MODEL_MIRROR_X;
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        D_801E5640 = func_800D29D4(desc, &g_cDb->unk4080[1], 0, D_801E5640);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B072C(void) {
    s32* p = (s32*)0x1F800004;
    s32* flag = (s32*)0x1F800008;
    s32* offsetX = (s32*)0x1F80000C;
    s32* offsetY = (s32*)0x1F800010;
    DVECTOR* screen = (DVECTOR*)0x1F800000;
    ThunderData* effect;
    MATRIX* matrix;
    s32 frame;
    s32 x;
    s32 y;
    s32 scale;
    s32* translation;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame < 5) {
        x = effect->unk0C.vx + -effect->unk0C.vx * frame / 5;
        y = effect->unk0C.vy + -effect->unk0C.vy * frame / 5;
        x -= (rsin((frame << 11) / 5) * 50) >> 12;
        scale = (-(frame << 11) / 5) + 0x1000;
        D_801C5540.m[0][0] = D_801C5540.m[1][1] = D_801C5540.m[2][2] = scale;
    } else if (effect->StartFrame + frame < 0x41) {
        x = 0;
        y = 0;
        D_801C5540.m[0][0] = D_801C5540.m[1][1] = D_801C5540.m[2][2] = 0x800;
    } else {
        effect->StartFrame = -1;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&effect->Pos, (s32*)screen, p, flag);
    if (!(*flag & 0x60000)) {
        ReadGeomOffset(offsetX, offsetY);
        translation = D_801C5540.t;
        screen->vx = (u16)screen->vx - (u16)*offsetX;
        screen->vy = (u16)screen->vy - (u16)*offsetY;
        translation[0] = (screen->vx + x) << 3;
        translation[1] = (screen->vy + y) << 3;
        matrix = (MATRIX*)((u8*)translation - 0x14);
        D_801C5540.t[2] = ReadGeomScreen() << 3;
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        frameSlot = &D_801C5534.frameIndex;
        desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
        *frameSlot = 0;
        D_801E5640 = func_800D4D90(desc, &g_cDb->unk4080[1], 0, D_801E5640);
        translation[0] = (screen->vx - x) << 3;
        translation[1] = (screen->vy - y) << 3;
        SetTransMatrix(matrix);
        *frameSlot = 1;
        D_801E5640 = func_800D4D90(desc, &g_cDb->unk4080[1], 0, D_801E5640);
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0028(void);
void func_801B03A0(void);
void func_801B072C(void);

void func_801B0A5C(void) {
    ThunderData* effect;
    ThunderData* spawned;
    s16 frame;
    s32 random;
    s16* spadPos;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        spadPos = (s16*)0x1F800020;
        if (effect->AnimationFrame == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            spawned->StartFrame = (u16)effect->StartFrame + (u16)effect->AnimationFrame;
            TransposeMatrix(&g_BattleWorldView.m, (MATRIX*)0x1F800000);
            *spadPos = D_801C5560.vx - (u16)g_BattleWorldView.m.t[0];
            *(s16*)0x1F800022 = D_801C5560.vy - (u16)g_BattleWorldView.m.t[1];
            *(s16*)0x1F800024 = D_801C5560.vz - (u16)g_BattleWorldView.m.t[2];
            ApplyMatrixSV((MATRIX*)0x1F800000, (SVECTOR*)0x1F800020, &spawned->Pos);
            *(Block*)&spawned->unk0C = *(Block*)&effect->Pos;
        }
        frame = effect->AnimationFrame;
        if (frame == 5) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B03A0)];
            spawned->StartFrame = (u16)effect->StartFrame + (u16)effect->AnimationFrame;
            *(Block*)&spawned->Pos = *(Block*)&effect->Pos;
            if (effect->AnimationFrame == frame) {
                spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B072C)];
                spawned->StartFrame = (u16)effect->StartFrame + (u16)effect->AnimationFrame;
                *(Block*)&spawned->Pos = *(Block*)&effect->Pos;
                random = rand();
                spawned->unk0C.vx = (random % 40) + 0x50;
                spawned->unk0C.vy = (rand() % 30) + 0x3C;
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void BattleAddDrawModePrim(u_long* ot, u16 tpage);
void func_801B0A5C(void);
extern s32 D_801C5568;

void func_801B0CC8(void) {
    ThunderData* effect;
    ThunderData* spawned;
    s16 nextFrame;
    s16 frame;
    s32 beamMask;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleAddDrawModePrim(&g_cDb->unk4080[2], 0x20);
    // a 16-byte primitive per buffer in PS1 layout in the file's bytes (PS1_PRIM: a PSY-Z copy natively)
    AddPrim(&g_cDb->unk4080[2], PS1_PRIM((u8*)&D_801C5568 + g_dbIndex * 0x10));
    BattleAddDrawModePrim(&g_cDb->unk4080[2], 0x40);
    if (D_80062D98 == 0) {
        frame = effect->StartFrame;
        beamMask = D_801C5638;
        if (beamMask >= (1 << frame) && ((((s16)(u16)effect->AnimationFrame) % 5) << 0x10) == 0) {
            if (!((beamMask >> frame) & 1)) {
                do {
                    nextFrame = frame + 1;
                    effect->StartFrame = nextFrame;
                    frame = nextFrame;
                } while (!((beamMask >> frame) & 1));
            }
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A5C)];
            spawned->StartFrame = (u16)effect->AnimationFrame;
            frame = effect->StartFrame;
            BattleGetPartPosition(frame, g_BattleModels[frame].boneIndices[0], &spawned->Pos);
            effect->StartFrame = (u16)effect->StartFrame + 1;
        }
        if ((s16)effect->AnimationFrame >= 0x41) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void BattleMatrixOrthonormalize(MATRIX* matrix);
extern ModelRenderDesc D_801C5588;

void func_801B0E84(void) {
    ThunderData* effect;
    MATRIX* matrix;
    VECTOR* scale;
    s32 frame;
    s32 taper;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    scale = (VECTOR*)0x1F800020;
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        scale->vz = 0x800;
        scale->vx = 0x800;
        scale->vy = 0x800;
    } else if (frame - 0xA < 5) {
        frame -= 0xA;
        scale->vy = 0x800;
        taper = (-(frame << 0xB) / 5) + 0x800;
        scale->vz = taper;
        scale->vx = taper;
    } else {
        effect->StartFrame = -1;
        return;
    }

    RotMatrixYXZ(&effect->unk0C, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    BattleMatrixOrthonormalize(matrix);
    ScaleMatrix(matrix, scale);
    VectorNormal((VECTOR*)matrix->t, scale);
    matrix->t[0] -= ((s16)effect->ScaleStep * scale->vx) >> 0xC;
    matrix->t[1] -= ((s16)effect->ScaleStep * scale->vy) >> 0xC;
    matrix->t[2] -= ((s16)effect->ScaleStep * scale->vz) >> 0xC;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801E5640 = func_800D29D4(&D_801C5588, g_cDb->unk70, 0xC, D_801E5640);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern s32 D_801C284C;
extern s32 D_801C2F1C;
extern s32 D_801C3288;
extern ModelRenderDesc D_801C5598;
extern SVECTOR D_801C55A8;

void func_801B1084(void) {
    ThunderData* effect;
    MATRIX* matrix;
    MATRIX* transform;
    VECTOR* scale;
    s16 frame;
    void* result;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    scale = (VECTOR*)0x1F800020;
    transform = (MATRIX*)0x1F800030;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        D_801C5598.color = 0;
    } else if (frame - 5 < 0xF) {
        D_801C5598.color = ((frame - 5) << 0xC) / 15;
    } else {
        effect->StartFrame = -1;
        return;
    }

    scale->vx = scale->vy = scale->vz = (effect->AnimationFrame << 0xC) / 20;
    RotMatrixYXZ(&effect->unk0C, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&g_BattleWorldView.m, matrix, transform);
    SetRotMatrix(transform);
    SetTransMatrix(transform);
    SetFarColor(0, 0, 0);

    D_801C5598.model = &D_801C3288;
    result = func_800D29D4(&D_801C5598, (u32**)g_cDb->unk70, 0xC, D_801E5640);
    D_801E5640 = result;
    D_801C5598.model = &D_801C2F1C;
    D_801E5640 = func_800D29D4(&D_801C5598, (u32**)g_cDb->unk70, 0xC, result);

    RotMatrixYXZ(&D_801C55A8, matrix);
    scale->vx = scale->vy = scale->vz = scale->vx * 2;
    ScaleMatrix(matrix, scale);
    CompMatrix(&g_BattleWorldView.m, matrix, transform);
    SetRotMatrix(transform);

    D_801C5598.model = &D_801C284C;
    D_801E5640 = func_800D29D4(&D_801C5598, (u32**)g_cDb->unk70, 0xC, D_801E5640);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B1304(void) {
    ThunderData* effect;
    MATRIX* matrix;
    s16 nextFrame;
    u16 scale;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = D_801C55BA;
    *frameSlot = (effect->AnimationFrame << 0xC) / 3;
    scale = (u16)effect->Scale;
    matrix = &D_801C55C0;
    D_801C55C0.m[2][2] = scale;
    D_801C55C0.m[1][1] = scale;
    matrix->m[0][0] = (s16)scale;
    D_801C55C0.t[0] = (s32)effect->Pos.vx;
    D_801C55C0.t[1] = (s32)effect->Pos.vy;
    D_801C55C0.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, (MATRIX*)0x1F800000);
    SetRotMatrix((MATRIX*)0x1F800000);
    SetTransMatrix((MATRIX*)0x1F800000);
    SetFarColor(0, 0, 0);
    D_801E5640 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801E5640);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 3) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1304(void);

void func_801B144C(void) {
    ThunderData* effect;
    ThunderData* spawned;
    s16 frame;
    s16 nextFrame;
    u16 height;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1304)];
        *(Block*)&spawned->Pos = *(Block*)&effect->Pos;
        spawned->Scale = ((effect->AnimationFrame * 0xC00) / 13) + 0x400;
        frame = effect->AnimationFrame;
        if (frame >= 0xB) {
            spawned->AnimationFrame = frame - 0xA;
        }
        height = (u16)effect->Pos.vy - 0x64;
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        effect->Pos.vy = height;
        if (nextFrame >= 0xD) {
            effect->StartFrame = -1;
        }
    }
}

extern SpriteRenderDesc D_801C55E0;

void func_801B1550(void) {
    ThunderData* effect;
    MATRIX* matrix;
    SVECTOR* rotation;
    s16 frame;
    s32 phaseFrame;
    s8 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    rotation = (SVECTOR*)0x1F800020;
    frame = effect->AnimationFrame;
    if (frame < 0xA) {
        *(s32*)&D_801C55E0.color = 0x2C808080;
    } else {
        phaseFrame = frame - 0xA;
        if (phaseFrame < 5) {
            fade = (-(phaseFrame << 7) / 5) - 0x80;
            D_801C55E0.color.cd = 0x2E;
            D_801C55E0.color.r = D_801C55E0.color.g = D_801C55E0.color.b = fade;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    rotation->vx = (s16)((u16)effect->AnimationFrame * (u16)effect->Scale);
    rotation->vy = (s16)((u16)effect->AnimationFrame * (u16)effect->ScaleStep);
    rotation->vz = 0;
    RotMatrixYXZ(rotation, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801E5640 = func_800D4D90(&D_801C55E0, g_cDb->unk70, 0xC, D_801E5640);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->unk0C.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->unk0C.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->unk0C.vz;
        effect->unk0C.vx = (s16)((s32)(effect->unk0C.vx * 0xF) >> 4);
        effect->unk0C.vy = ((s32)(effect->unk0C.vy * 0xF) >> 4) + 0x3C;
        effect->unk0C.vz = (s16)((s32)(effect->unk0C.vz * 0xF) >> 4);
    }
}

void func_801B1760(void) {
    ThunderData* effect;
    s16* color;
    s32 progress;
    u32 scale;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    progress = ((s32)effect->AnimationFrame << 0xC) / 10;
    color = &D_801C55F6;
    *color = ((-(progress << 7)) >> 0xC) + 0x80;
    progress = ((progress * 0xE00) >> 0xC) + 0x200;
    scale = (u32)(effect->Scale * progress) >> 0xC;
    D_801C55FC.m[0][0] = D_801C55FC.m[1][1] = D_801C55FC.m[2][2] = scale;
    D_801C55FC.t[0] = effect->Pos.vx;
    D_801C55FC.t[1] = 0;
    D_801C55FC.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &D_801C55FC, D_801C561C);
    SetRotMatrix(D_801C561C);
    SetTransMatrix(D_801C561C);
    D_801E5640 = func_800D29D4((ModelRenderDesc*)(color - 5), &g_cDb->unk70[0xFFF], 0, D_801E5640);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 0xA) {
            effect->StartFrame = -1;
        }
    }
}

s32 rand();

void func_801B18D8(void) {
    ThunderData* effect;
    ThunderData* spawn;
    s16* scratch;
    MATRIX* matrix;
    s16 targetIndex;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        scratch = (s16*)0x1F800000;
        matrix = (MATRIX*)0x1F800008;
        if (effect->AnimationFrame == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E84)];
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->Pos.vy = 0;
            spawn->unk0C.vy = 0;
            spawn->unk0C.vz = 0;
            spawn->ScaleStep = -0x3E8;
            spawn->unk0C.vx = (s16)D_801E5644;
        }
        if (effect->AnimationFrame == 1) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1084)];
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->unk0C.vx = 0;
            spawn->unk0C.vy = 0;
            spawn->unk0C.vz = 0;
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B144C)];
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            for (i = 0; i < 0xF; i++) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1550)];
                *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
                scratch[0] = 0;
                scratch[1] = rand() & 0xFFF;
                scratch[2] = -((rand() & 0x1FF) + 0x200);
                RotMatrixYXZ((SVECTOR*)scratch, matrix);
                scratch[0] = (rand() % 0x12C) + 0x1F4;
                scratch[1] = 0;
                scratch[2] = 0;
                ApplyMatrixSV(matrix, (SVECTOR*)scratch, &spawn->unk0C);
                spawn->Scale = rand() & 0x3F;
                spawn->ScaleStep = rand() & 0x3F;
            }
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B1760)];
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->Scale = 0x2000;
            targetIndex = effect->TargetIndex;
            if (targetIndex != -1) {
                func_800D5774((u32)targetIndex);
            }
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern ModelRenderDesc D_801C5620;

void func_801B1BA4(void) {
    ThunderData* effect;
    MATRIX* matrix;
    VECTOR* scaleVec;
    s16 frame;
    s32 phaseFrame;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = (MATRIX*)0x1F800000;
    scaleVec = (VECTOR*)0x1F800020;
    frame = effect->AnimationFrame;
    if (frame < 5) {
        *(s32*)0x1F800028 = 0x200;
        scaleVec->vx = 0x200;
        *(s32*)0x1F800024 = 0x800;
    } else {
        phaseFrame = frame - 5;
        if (phaseFrame < 5) {
            *(s32*)0x1F800024 = 0x800;
            scale = (-(phaseFrame << 9) / 5) + 0x200;
            *(s32*)0x1F800028 = scale;
            scaleVec->vx = scale;
        } else {
            effect->StartFrame = -1;
            return;
        }
    }
    RotMatrixYXZ(&effect->unk0C, matrix);
    matrix->t[0] = effect->Pos.vx;
    matrix->t[1] = effect->Pos.vy;
    matrix->t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    BattleMatrixOrthonormalize(matrix);
    ScaleMatrix(matrix, scaleVec);
    VectorNormal((VECTOR*)matrix->t, scaleVec);
    matrix->t[0] -= ((s16)effect->ScaleStep * scaleVec->vx) >> 0xC;
    matrix->t[1] -= ((s16)effect->ScaleStep * scaleVec->vy) >> 0xC;
    matrix->t[2] -= ((s16)effect->ScaleStep * scaleVec->vz) >> 0xC;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    D_801E5640 = func_800D29D4(&D_801C5620, (u_long**)&g_cDb->unk70, 0xC, D_801E5640);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = effect->AnimationFrame + 1;
    }
}

void func_801B1DA8(void) {
    ThunderData* effect;
    ThunderData* spawned;
    ThunderData* second;
    s32 randX;
    s32 posX;
    s32 randZ;
    s32 posZ;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if ((((s16)(u16)effect->AnimationFrame % 3) << 0x10) == 0) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B1BA4)];
            randX = rand();
            posX = (u16)D_801C5630.vx - 0xBB8;
            spawned->Pos.vy = 0;
            posX += randX % 6000;
            spawned->Pos.vx = posX;
            randZ = rand();
            posZ = (u16)D_801C5630.vz - 0xBB8;
            spawned->Pos.vz = posZ + randZ % 6000;
            spawned->unk0C.vx = (u16)D_801E5644;
            spawned->unk0C.vy = 0;
            spawned->unk0C.vz = 0;
            spawned->ScaleStep = -0x12C;
            second = &g_BattleEffectSlots[BattleEffectRegister(func_801B1760)];
            *(Block*)&second->Pos = *(Block*)&spawned->Pos;
            second->Scale = 0x800;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame >= 0x21) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B18D8(void);

void func_801B1F78(s32 targetMask, s32 callbackArg) {
    ThunderData* effect;
    u16 scaleStep;
    s32 offsetZ;
    s32 offsetX;
    s32 baseX;
    s32 baseZ;

    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B18D8)];
    if ((D_801C5638 >> targetMask) & 1) {
        BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
        effect->Pos.vy = 0;
        scaleStep = g_BattleModels[targetMask].collisionRadius;
        effect->TargetIndex = (s16)targetMask;
        effect->ScaleStep = scaleStep;
        return;
    }
    offsetX = rand();
    baseX = (u16)D_801C5630.vx - 0xBB8;
    effect->Pos.vy = 0;
    effect->Pos.vx = baseX + (offsetX - (offsetX / 0x1770) * 0x1770);
    offsetZ = rand();
    baseZ = (u16)D_801C5630.vz - 0xBB8;
    effect->ScaleStep = 0x3E8;
    effect->TargetIndex = -1;
    effect->Pos.vz = baseZ + (offsetZ - (offsetZ / 0x1770) * 0x1770);
}

void func_801B0CC8(void);
void func_801B1DA8(void);
void func_801B1F78(s32 targetMask, s32 callbackArg);

void func_801B20EC(void) {
    ThunderData* slots;
    ThunderData* effect;

    slots = g_BattleEffectSlots;
    effect = &slots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0x12) {
            slots[BattleEffectRegister(func_801B0CC8)].StartFrame = 0;
            BattleAkaoCommand(0x20, 0x40, 0x246);
        }
        if (effect->AnimationFrame == 0x5A) {
            MagicAnimationRegister(0x3F0, 0, 5, func_801B1F78);
            BattleEffectRegister(func_801B1DA8);
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

static void func_801B21C0(void) {
    ThunderData* data;

    data = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E5640 = D_801C5640[data->AnimationFrame];
    data->AnimationFrame = data->AnimationFrame ^ 1;
    if (g_BattleEffectCount < 2) {
        data->StartFrame = -1;
    }
}

s32 BattleCountSetBits(s32 targetMask);
extern u_long D_801B2308[];
extern s32 D_801C5638;
extern s32 D_801C563C;

void func_801B2220(s32 targetMask, s32 callbackArg) {
    s32 step;

    D_801C5638 = targetMask;
    D_801C563C = ((BattleCountSetBits(targetMask) - 1) * 5) + 0x17;
    BattleEntityGetCenter(targetMask, &D_801C5630);
    BattleSetLoadTimToVram(D_801B2308, 0, 0, 0);
    BattleEffectRegister(func_801B21C0);
    BattleEffectRegister(func_801B20EC);
    step = 0x100;
    if ((g_BattleModels[callbackArg].rootRot.vy + 0x400) < 0x800) {
        step = -0x100;
    }
    D_801E5644 = step;
}
