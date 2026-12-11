//! PSYQ=3.3 CC1=2.7.2

#include "common.h"
#include "../battle/battle.h"

extern VECTOR D_801D3670;
extern s32 D_801D2FFC[];
extern SVECTOR D_801EB6C8;
extern SpriteRenderDesc D_801D3698;
s32 func_801B0074(VECTOR* first, VECTOR* second, VECTOR* axis);
void func_801B0150(s32 angle, MATRIX* matrix, VECTOR* axis);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Lv5DeathData; // size:0x20
extern char D_801D36B0[];
extern char D_801DF6B0[];
extern void* D_801EB6B0;
extern Lv5DeathData* D_801EB6B4;
extern u_long D_801B22F8[];
extern Lv5DeathData g_BattleEffectSlots[];
extern s32 D_801EB6B8;
extern s32 D_801EB6BC;
extern u16 D_801D3688;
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
extern CVECTOR D_801D36A8;

void func_801B21F8(void);
void func_801B226C();

static void func_801B0000(void) {
    D_801EB6B0 = g_dbIndex == 0 ? D_801D36B0 : D_801DF6B0;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801EB6B4 = -1;
    }
}

static void func_801B0054(s32 targetMask, s32 callbackArg) { func_801B226C(targetMask, callbackArg); }

s32 func_801B0074(VECTOR* first, VECTOR* second, VECTOR* axis) {
    char pad[0x10]; // The original stack frame reserves an unused vector.
    s32 dot;
    s32 angle;

    dot = (first->vx * second->vx + first->vy * second->vy + first->vz * second->vz) >> 12;
    OuterProduct12(first, second, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), dot);
    VectorNormal(axis, axis);
    return angle;
}

void func_801B0150(s32 angle, MATRIX* matrix, VECTOR* axis) {
    s32 sin;
    s32 cos;
    s32 x;
    s32 y;
    s32 z;
    s32 xx;
    s32 yy;
    s32 zz;
    s32 versine;

    sin = rsin(angle);
    cos = rcos(angle);
    versine = 0x1000 - cos;
    x = axis->vx;
    y = axis->vy;
    z = axis->vz;
    xx = (x * x) >> 12;
    yy = (y * y) >> 12;
    zz = (z * z) >> 12;
    matrix->m[0][0] = xx + (((0x1000 - xx) * cos) >> 12);
    matrix->m[0][1] = ((((x * y) >> 12) * versine) >> 12) - ((z * sin) >> 12);
    matrix->m[0][2] = ((((x * z) >> 12) * versine) >> 12) + ((y * sin) >> 12);
    matrix->m[1][0] = ((((x * y) >> 12) * versine) >> 12) + ((z * sin) >> 12);
    matrix->m[1][1] = yy + (((0x1000 - yy) * cos) >> 12);
    matrix->m[1][2] = ((((y * z) >> 12) * versine) >> 12) - ((x * sin) >> 12);
    matrix->m[2][0] = ((((x * z) >> 12) * versine) >> 12) - ((y * sin) >> 12);
    matrix->m[2][1] = ((((y * z) >> 12) * versine) >> 12) + ((x * sin) >> 12);
    matrix->m[2][2] = zz + (((0x1000 - zz) * cos) >> 12);
}

void func_801B02CC(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR delta;
    s32 projection;

    delta.vx = point->vx - origin->vx;
    delta.vy = point->vy - origin->vy;
    delta.vz = point->vz - origin->vz;
    projection = (normal->vx * delta.vx + normal->vy * delta.vy + normal->vz * delta.vz) >> 12;
    point->vx -= (projection * normal->vx) >> 12;
    point->vy -= (projection * normal->vy) >> 12;
    point->vz -= (projection * normal->vz) >> 12;
}

s16 func_801B03A8(SVECTOR* point, SVECTOR* origin, VECTOR* normal) {
    VECTOR down;
    s32 pointDot;
    s32 originDot;
    s32 downDot;

    down.vx = 0;
    down.vy = -0x1000;
    down.vz = 0;
    pointDot = point->vx * normal->vx + point->vy * normal->vy + point->vz * normal->vz;
    originDot = origin->vx * normal->vx + origin->vy * normal->vy + origin->vz * normal->vz;
    downDot = (normal->vx * down.vx + normal->vy * down.vy + normal->vz * down.vz) >> 12;
    return (originDot - pointDot) / downDot;
}

typedef struct {
    /* 0x00 */ s32 WriteIndex;
    /* 0x04 */ s32 ReadIndex;
    /* 0x08 */ s32 Count;
    /* 0x0C */ s32 Capacity;
    /* 0x10 */ s32 PreviousWriteIndex;
    /* 0x14 */ s32 PreviousPreviousWriteIndex;
    /* 0x18 */ SVECTOR* Positions[10];
} BillboardSeq; // size:0x40

void func_801B048C(BillboardSeq* queue, SVECTOR* pos) {
    s32 writeIndex;
    s32 readIndex;
    s32 count;
    s32 capacity;

    readIndex = queue->ReadIndex;
    count = queue->Count;
    capacity = queue->Capacity;
    queue->PreviousPreviousWriteIndex = queue->PreviousWriteIndex;
    writeIndex = queue->PreviousWriteIndex = queue->WriteIndex;
    queue->Positions[writeIndex++] = pos;
    count++;
    if (writeIndex >= capacity) {
        writeIndex = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (writeIndex == readIndex) {
        readIndex++;
        count--;
        if (readIndex >= capacity) {
            readIndex = 0;
        }
    }
    queue->WriteIndex = writeIndex;
    queue->ReadIndex = readIndex;
    queue->Count = count;
    queue->Capacity = capacity;
}

// Near match: 108 instructions; SetFarColor setup occupies the branch delay slot.
// Candidate saved in .broker/near/wep3-func_801B0510.c.

extern s32 D_801D266C;

void func_801B0510(void) {
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 unused[18]; // 72 bytes of frame that the function never uses

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->unk14, -((s16)effect->unk14 >> 4));
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801D266C;
    desc->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->AnimationFrame > 0) {
        desc->color = (effect->AnimationFrame - 1) * 0x333;
    }
    SetFarColor(0, 0, 0);
    D_801EB6B0 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801EB6B0);
    if (effect->AnimationFrame >= 6) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk14 += effect->unk16;
        if ((s16)effect->unk14 >= 0x7001) {
            effect->unk14 = 0x7000;
        }
        effect->unk16 += (s16)effect->unk16 >> 3;
        effect->AnimationFrame++;
    }
}

void func_801B067C(void) {
    Lv5DeathData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    u16* frameSlot;

    if (effect->unk1C > 0) {
        if (D_80062D98 == 0) {
            effect->unk1C--;
        }
        return;
    }

    frameSlot = &D_801D3688;
    *frameSlot = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->Pos, (s16)effect->unk14, -((s16)effect->unk14 >> 3));
    D_801EB6B0 = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), (u32**)g_cDb->unk70, 0xC, D_801EB6B0);
    if (effect->AnimationFrame >= 0xF) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

extern BillboardSeq D_801EB6E8[];
extern SVECTOR D_801EB8E8[][10];
extern SpriteRenderDesc D_801D368C;

void func_801B0774(void) {
    s32 unused[4]; // 16 bytes of frame that the function never uses
    Lv5DeathData* effect;
    BillboardSeq* seq;
    SVECTOR* points;
    s32 index;
    s32 scale;
    s32 i;

    scale = 0xC80;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    seq = &D_801EB6E8[effect->unk18];
    index = seq->ReadIndex;
    points = D_801EB8E8[effect->unk18];
    for (i = 0; i < seq->Count; i++) {
        if (index >= seq->Capacity) {
            index = 0;
        }
        BattleSetBillboardMatrix(seq->Positions[index], (s16)scale, -(scale >> 4));
        index++;
        D_801EB6B0 = func_800D4D90(&D_801D368C, (u32**)g_cDb->unk70, 0xC, D_801EB6B0);
        scale += scale / 3;
    }
    if (effect->AnimationFrame >= 0xB) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        points[seq->WriteIndex] = effect->Pos;
        func_801B048C(seq, &points[seq->WriteIndex]);
        if (effect->AnimationFrame < 8) {
            effect->Pos.vx = (u16)effect->Pos.vx + effect->Scale;
            effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->u.TargetIndex;
            effect->Pos.vz = (u16)effect->Pos.vz + effect->unk10;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern VECTOR D_801D3660;
extern VECTOR D_801EB6D8;
extern s32 D_801D2C28[];
void func_801B096C(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses
    MATRIX matrix;
    VECTOR scale;
    VECTOR axis;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B0150(func_801B0074(&D_801D3660, &D_801EB6D8, &axis), &matrix, &axis);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk14;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = D_801D2C28;
    desc->flags = MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 4) {
        desc->color = (frame - 4) * 0x2AA;
    }
    SetFarColor(0, 0, 0);
    D_801EB6B0 = func_800D29D4(desc, (u_long**)g_cDb->unk70, 0xC, D_801EB6B0);
    if (effect->AnimationFrame >= 10) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk14 += effect->unk16;
        effect->unk16 += effect->unk16 >> 4;
        effect->AnimationFrame++;
    }
}

void func_801B0B4C(void) {
    MATRIX matrix;
    VECTOR scaleVector;
    VECTOR velocity;
    VECTOR axis;
    Lv5DeathData* effect;
    s16 scale;
    u16 unk16Old;
    u16 unk1AOld;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    velocity = *(VECTOR*)&effect->Pos;
    func_801B0150(func_801B0074(&D_801D3670, &velocity, &axis), &matrix, &axis);
    matrix.t[0] = (s32)D_801EB6C8.vx;
    matrix.t[1] = (s32)D_801EB6C8.vy;
    matrix.t[2] = (s32)D_801EB6C8.vz;
    scale = (s16)effect->unk14;
    scaleVector.vz = (s32)scale;
    scaleVector.vx = (s32)scale;
    scaleVector.vy = (s32)effect->unk18;
    ScaleMatrix(&matrix, &scaleVector);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801EB6B0 = func_800D4D90(&D_801D3698, (u32**)g_cDb->unk70, 0xC, D_801EB6B0);
    if (effect->AnimationFrame >= 0xA) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 5) {
            effect->unk14 += effect->unk16;
        } else {
            effect->unk14 -= effect->unk16;
            unk16Old = effect->unk16;
            effect->unk16 = unk16Old + ((s32)(unk16Old << 0x10) >> 0x15);
            if ((s16)effect->unk14 < 0) {
                effect->unk14 = 0;
            }
        }
        effect->unk18 = (u16)effect->unk18 + effect->unk1A;
        unk1AOld = effect->unk1A;
        effect->unk1A = unk1AOld + ((s32)(unk1AOld << 0x10) >> 0x15);
        if (effect->unk18 >= 0x7001) {
            effect->unk18 = 0x7000;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0D34(void) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->unk1C > 0) {
        if (D_80062D98 == 0) {
            effect->unk1C--;
        }
    } else {
        rot.vx = effect->Scale;
        rot.vy = 0;
        rot.vz = effect->unk10;
        RotMatrix(&rot, &matrix);
        matrix.t[0] = effect->Pos.vx;
        matrix.t[1] = effect->Pos.vy;
        matrix.t[2] = effect->Pos.vz;
        scale.vx = scale.vy = scale.vz = (s16)effect->unk14;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        desc = (ModelRenderDesc*)0x1F800000;
        desc->model = D_801D2FFC;
        desc->flags = MODEL_SEMI_TRANS;
        desc->color = 0x80;
        desc->uvOffset = 0;
        desc->tpage = 0x20;
        desc->clut = 0;
        if (effect->AnimationFrame >= 0x24) {
            desc->color = 0x80 - ((effect->AnimationFrame - 0x24) * 0x10);
        }
        D_801EB6B0 = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801EB6B0);
        if (effect->AnimationFrame >= 0x2C) {
            effect->StartFrame = -1;
        }
        if (D_80062D98 == 0) {
            s32 rotationStepX;
            s32 rotationStepZ;

            effect->Scale += (u16)effect->u.TargetIndex;
            effect->unk10 += effect->unk12;
            rotationStepX = (s32)(u16)effect->u.TargetIndex - 1;
            effect->u.TargetIndex = rotationStepX;
            if ((s16)rotationStepX <= 0) {
                effect->u.TargetIndex = 1;
            }
            rotationStepZ = effect->unk12 - 1;
            effect->unk12 = rotationStepZ;
            if ((s16)rotationStepZ <= 0) {
                effect->unk12 = 1;
            }
            if (effect->AnimationFrame < effect->unk1E) {
                effect->unk14 += effect->unk16;
            }
            effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
        }
    }
}

void func_801B0F78(void) {
    Hari1000Data* effect;
    s32 brightness;
    CVECTOR* color;

    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    brightness = effect->AnimationFrame < 10 ? 0x80 : -0x80 - (effect->AnimationFrame - 10) * 21;
    color = &D_801D36A8;
    color->r = color->g = color->b = brightness;
    BattleSetBillboardMatrix(&effect->Pos, effect->Scale, -(effect->Scale >> 3));
    D_801EB6B0 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), (u_long**)g_cDb->unk70, 12, D_801EB6B0);
    if (effect->AnimationFrame >= 16) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->AnimationFrame++;
        effect->Velocity.vx -= effect->Velocity.vx >> 3;
        effect->Velocity.vy += effect->Velocity.vy >> 3;
        effect->Velocity.vz -= effect->Velocity.vz >> 3;
    }
}

s32 rand(void);

void func_801B10EC(void) {
    Lv5DeathData* effect;
    Hari1000Data* child;
    Hari1000Data* trail;
    s32 scale;
    s32 i;

    if (!D_80062D98) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 0) {
            if (!(effect->unk1C & 1)) {
                child = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B096C)];
                child->Pos = D_801EB6C8;
                child->Scale = child->DepthBias = 0x61D;
            }
            trail = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0774)];
            trail->Pos = D_801EB6C8;
            trail->Velocity.vx = (effect->Pos.vx - trail->Pos.vx) / 8;
            trail->Velocity.vy = (effect->Pos.vy - trail->Pos.vy) / 8;
            trail->Velocity.vz = (effect->Pos.vz - trail->Pos.vz) / 8;
            trail->Scale = 0xC80;
            trail->unk18 = effect->unk1C;
            D_801EB6E8[trail->unk18].WriteIndex = D_801EB6E8[trail->unk18].ReadIndex = D_801EB6E8[trail->unk18].Count =
                0;
            D_801EB6E8[trail->unk18].Capacity = 6;
            D_801EB6E8[trail->unk18].PreviousWriteIndex = -1;
            D_801EB8E8[trail->unk18][0] = trail->Pos;
            func_801B048C(&D_801EB6E8[trail->unk18], &D_801EB8E8[trail->unk18][0]);
        }
        if (effect->AnimationFrame == 11) {
            scale = 0x30C0;
            for (i = 0; i < 3; i++) {
                child = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B067C)];
                child->Pos = effect->Pos;
                child->Pos.vx -= rand() % 1200 - 600;
                child->Pos.vy -= rand() % 1200 - 600;
                child->Pos.vz -= rand() % 1200 - 600;
                child->Scale = (scale * (rand() % 0xA00 + 0xC00)) >> 12;
                child->FrameIndex = rand() % 6;
            }
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame >= 30) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

typedef struct {
    s16 StartFrame;
    s16 AnimationFrame;
    VECTOR Pos;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s32 pad1C;
} Wep3Particle;

void func_801B0B4C(void);

void func_801B1514(void) {
    Wep3Particle* spawn;
    Lv5DeathData* effect;
    u16 frame;
    s32 speed;
    s32 count;
    s32 factor;
    s32 i;
    s32 size;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        frame = effect->AnimationFrame;
        count = ((s16)frame < 13 ? (s16)frame >> 2 : (26 - (s16)frame) >> 2) + 1;
        if (count != 0) {
            for (i = 0; i < count; i++) {
                spawn = (Wep3Particle*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0B4C)];
                spawn->Pos.vx = rand() % 4096 - 0x800;
                spawn->Pos.vy = rand() % 4096 - 0x800;
                spawn->Pos.vz = rand() % 2048;
                VectorNormal(&spawn->Pos, &spawn->Pos);
                size = rand() % 2560 + 0xA00;
                factor = 0x17C0;
                size *= factor;
                factor = size >> 12;
                spawn->unk18 = 0;
                spawn->unk14 = 0;
                speed = factor / 5;
                spawn->unk16 = speed;
                spawn->unk1A = speed;
            }
        }
        if (effect->AnimationFrame >= 26) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame++;
    }
}

extern SVECTOR D_801EB6C0;
extern SVECTOR D_801EB6D0;
extern CVECTOR D_800F5B70;
// D_800F5B70 is the far colour followed by its depth (D_800F5B74 in battle.h). The depth
// store goes through the struct so that it orders like a field store.
typedef struct {
    CVECTOR color;
    s16 depth;
} Wep3FarColor;

void func_801B16EC(void) {
    s32 unused[2]; // The original reserves eight unused bytes in its frame.
    s32 product;
    Lv5DeathData* effect;
    Lv5DeathData* particle;
    Hari1000Data* spark;
    s16* origin;
    SVECTOR* blastOrigin;
    s32 count;
    s32 i;
    s32 angle;
    s32 radius;
    s32 multiplier;
    s32 size;
    s32 fade;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame < 64) {
            BattleGetPartPosition(D_801EB6BC, g_BattleModels[D_801EB6BC].boneIndices[9], &D_801EB6C8);
            size = (u16)g_BattleModels[D_801EB6BC].collisionRadius + 0x100;
            D_801EB6D8.vx = D_801EB6C0.vx - D_801EB6C8.vx;
            D_801EB6C8.pad = size;
            D_801EB6D8.vy = D_801EB6C0.vy - D_801EB6C8.vy;
            D_801EB6D8.vz = D_801EB6C0.vz - D_801EB6C8.vz;
            VectorNormal(&D_801EB6D8, &D_801EB6D8);
        }
        if ((u16)(effect->AnimationFrame - 6) < 35U) {
            if (effect->AnimationFrame < 20) {
                count = 3;
            } else {
                count = 1;
                if (effect->AnimationFrame < 30) {
                    count = 2;
                }
            }
            multiplier = 0x4CC;
            i = 0;
            if (count) {
                origin = &D_801EB6C8.pad;
                do {
                    s32 sparkProduct;
                    spark = (Hari1000Data*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0F78)];
                    angle = rand() % 4096;
                    radius = (s16)(*origin / 3) * 2 + rand() % 100;
                    sparkProduct = rcos(angle) * radius;
                    spark->Pos.vx = origin[-3] + (sparkProduct >> 12);
                    spark->Pos.vy = (u16)origin[-2] + 200 - rand() % 400;
                    sparkProduct = rsin(angle) * radius;
                    spark->Pos.vz = origin[-1] + (sparkProduct >> 12);
                    radius = rand() % 90 + 90;
                    sparkProduct = rcos(angle) * radius;
                    spark->Velocity.vx = sparkProduct >> 12;
                    spark->Velocity.vy = -(rand() % 20 + 26);
                    sparkProduct = rsin(angle) * radius;
                    spark->Velocity.vz = sparkProduct >> 12;
                    angle = rand() % 1536 + 0xD00;
                    sparkProduct = multiplier * angle;
                    spark->Scale = sparkProduct >> 12;
                } while (++i < count);
            }
        }
        if (effect->AnimationFrame == 14) {
            multiplier = 0x14CC;
            i = 0;
            D_801EB6D0.vx = D_801EB6C8.vx + ((D_801EB6D8.vx * 240) >> 12);
            D_801EB6D0.vy = D_801EB6C8.vy + ((D_801EB6D8.vy * 240) >> 12);
            D_801EB6D0.vz = D_801EB6C8.vz + ((D_801EB6D8.vz * 240) >> 12);
            blastOrigin = &D_801EB6D0;
            for (; i < 3; i++) {
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D34)];
                angle = (rand() % 1024 + 512) * i;
                radius = 280 - rand() % 560;
                radius += i * 70;
                product = rcos(angle) * radius;
                particle->Pos.vx = blastOrigin->vx + (product >> 12);
                particle->Pos.vy = (u16)blastOrigin->vy - (rand() % 160 + 80);
                product = rsin(angle) * radius;
                particle->Pos.vz = blastOrigin->vz + (product >> 12);
                angle = rand() % 2304 + 0xB00;
                particle->Scale = rand() % 4096;
                particle->u.TargetIndex = rand() % 128 + 64;
                particle->unk10 = (s16)particle->Scale >> 1;
                particle->unk12 = rand() % 96 + 32;
                particle->unk14 = 0;
                particle->unk16 = (multiplier * angle) >> 12;
                particle->unk1C = rand() % 6;
                particle->unk1E = rand() % 14 + 28;
                particle->unk16 = particle->unk16 / particle->unk1E;
            }
        }
        if (effect->AnimationFrame == 20) {
            g_BattleEffectSlots[BattleEffectRegister(func_801B1514)].unk1C = 0;
        }
        if ((u16)(effect->AnimationFrame - 64) < 31U && !(effect->AnimationFrame & 1)) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B10EC)];
            particle->Pos = D_801EB6C0;
            particle->Pos.vx = (u16)particle->Pos.vx + 2200 - rand() % 4400;
            particle->Pos.vy = -(rand() % 700 + 150);
            particle->Pos.vz = (u16)particle->Pos.vz + 1100 - rand() % 2200;
            particle->unk1C = effect->unk1C;
            effect->unk1C++;
            if (effect->unk1C >= 8) {
                effect->unk1C = 0;
            }
        }
        if (effect->AnimationFrame == 60) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0510)];
            particle->Pos = D_801EB6C8;
            particle->unk14 = particle->unk16 = 0xAAA;
        }
        if ((u16)(effect->AnimationFrame - 66) < 45U) {
            g_BattleWorldView.u.sub.trans.vy = (effect->AnimationFrame & 1) * 80;
        }
        if (effect->AnimationFrame == 6) {
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&D_801EB6C8), 0x1CF);
        }
        if (effect->AnimationFrame == 44) {
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&D_801EB6C8), 0x78);
        }
        if (effect->AnimationFrame == 20) {
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&D_801EB6C8), 0x217);
        }
        if (effect->AnimationFrame < 20) {
            D_800F5B70.b = 0;
            D_800F5B70.g = 0;
            D_800F5B70.r = 0;
            fade = 0;
        } else if ((u16)(effect->AnimationFrame - 20) < 40U) {
            fade = (effect->AnimationFrame - 20) * 51;
        } else if (effect->AnimationFrame < 122) {
            fade = 0x800;
        } else {
            fade = 0x800 - ((effect->AnimationFrame - 122) << 8);
        }
        if (effect->AnimationFrame == 120) {
            for (i = 0; i < 10; i++) {
                if (D_801EB6B8 & (u32)(1 << i)) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame >= 130) {
            fade = 0;
            g_BattleWorldView.u.sub.trans.vy = 0;
            effect->StartFrame = -1;
        }
        ((Wep3FarColor*)&D_800F5B70)->depth = fade;
        effect->AnimationFrame++;
    }
}

void func_801B21F8(void) {
    s32 unused[2]; // 8 bytes of frame that the function never uses

    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    g_BattleEffectSlots[BattleEffectRegister(func_801B16EC)].unk1C = 0;
    BattleEntityGetCenter(D_801EB6B8, &D_801EB6C0);
}

void func_801B226C(s32 targetMask, s32 callbackArg) {
    D_801EB6B4 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B22F8, 0, 0, 0);
    BattleEffectRegister(func_801B21F8);
    D_801EB6B8 = targetMask;
    D_801EB6BC = callbackArg;
}
