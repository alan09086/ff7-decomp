//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "../battle/battle.h"

typedef struct {
    u8 flags;
    u8 pad01[0x13];
} LGirlSpriteFlag;

typedef struct {
    u8 count;
    u8 pad01[2];
    LGirlSpriteFlag entries[1];
} LGirlSpriteFlags;

extern LGirlSpriteFlags D_801D0D72;
extern SpriteRenderDesc D_801D0E98;

void func_801B0C9C(s32 targetMask, s32 callbackArg);
void func_801B0BFC(void);

typedef struct {
    s32 WriteIndex;
    s32 ReadIndex;
    s32 Count;
    s32 Capacity;
    s32 PreviousWriteIndex;
    s32 PreviousPreviousWriteIndex;
    s32 Values[1];
} NightQueue;

extern s32 D_801E8ED4;
extern SVECTOR D_801E8F44[][8];
extern SVECTOR D_801E8ECC;
extern SpriteRenderDesc D_801D0EA4;
void func_801B0078(NightQueue* queue, s32 value);

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ u16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
} Lv5DeathData; // size:0x20
extern char D_801D0EBC[];
extern char D_801DCEBC[];
extern void* D_801E8EBC;
extern Lv5DeathData* D_801E8EC0;
extern u_long D_801B0D28[];
extern s32 D_801E8EC4;
extern s32 D_801E8EC8;
extern Lv5DeathData g_BattleEffectSlots[];
extern u8 D_801D0EB4[];
extern u8 D_801D0EB5[];
extern u8 D_801D0EB6[];

static void func_801B0000(void) {
    D_801E8EBC = g_dbIndex == 0 ? D_801D0EBC : D_801DCEBC;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E8EC0 = -1;
    }
}

static s32 func_801B0054(s32 targetMask, s32 callbackArg) {
    func_801B0C9C(targetMask, callbackArg);
    return 0;
}

void func_801B0078(NightQueue* queue, s32 value) {
    s32 writeIndex;
    s32 readIndex;
    s32 count;
    s32 capacity;

    readIndex = queue->ReadIndex;
    count = queue->Count;
    capacity = queue->Capacity;
    queue->PreviousPreviousWriteIndex = queue->PreviousWriteIndex;
    writeIndex = queue->PreviousWriteIndex = queue->WriteIndex;
    queue->Values[writeIndex++] = value;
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

void func_801B00F8(void) {
    Lv5DeathData* slot;
    s32 edge;
    s32 level;
    s32 angle;
    s32 unused[2]; // The original frame reserves eight unused bytes.
    LGirlSpriteFlag* flag;
    s32 count;
    s32 i;

    slot = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (slot->AnimationFrame < 8) {
        D_801D0E98.color.cd = 0x2E;
        edge = 1;
        level = slot->AnimationFrame * 0x10;
    } else {
        edge = 0;
        if (slot->AnimationFrame >= 0x2A) {
            edge = 1;
            D_801D0E98.color.cd = 0x2E;
            level = -0x80 - ((slot->AnimationFrame - 0x2A) * 0x10);
        } else {
            D_801D0E98.color.cd = 0x2C;
            level = 0x80;
        }
    }
    D_801D0E98.color.b = level;
    D_801D0E98.color.g = level;
    D_801D0E98.color.r = level;
    count = D_801D0D72.count;
    i = 0;
    if (count != 0) {
        flag = D_801D0D72.entries;
        do {
            i += 1;
            flag->flags = (flag->flags & 0xFE) | edge;
            flag++;
        } while (i < count);
    }
    angle = slot->unk14 << 16;
    BattleSetBillboardMatrix(&slot->Pos, angle >> 16, -(angle >> 19));
    D_801E8EBC = func_800D4D90(&D_801D0E98, (u32**)g_cDb->unk70, 0xC, D_801E8EBC);
    if (slot->AnimationFrame >= 0x32) {
        slot->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        slot->AnimationFrame = (u16)slot->AnimationFrame + 1;
    }
}

void func_801B0270(void) {
    SVECTOR rotation;
    MATRIX baseMatrix;
    MATRIX matrix;
    VECTOR scale;
    NightQueue* queue;
    Lv5DeathData* effect;
    SVECTOR* positions;
    SVECTOR* position;
    LGirlSpriteFlag* flag;
    s32 edge;
    u8 color;
    s32 i;
    s32 count;
    s32 trailScale;
    s32 j;
    CVECTOR* trailColor;
    s32 sway;
    s32 sine;
    s32 amplitude;
    s32 damped;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    // NightQueue has a variable-length Values array; each allocated queue is 0x38 bytes.
    queue = (NightQueue*)((u8*)&D_801E8ED4 + effect->unk1C * 0x38);
    positions = D_801E8F44[effect->unk1C];
    if (D_80062D98 == 0) {
        positions[queue->WriteIndex] = effect->Pos;
        func_801B0078(queue, (s32)&positions[queue->WriteIndex]);
    }
    if (effect->AnimationFrame < 6) {
        D_801D0EA4.color.cd = 0x2E;
        edge = 1;
        color = effect->AnimationFrame * 0x15;
    } else if (effect->AnimationFrame >= 0xE) {
        D_801D0EA4.color.cd = 0x2E;
        edge = 1;
        color = -0x80 - ((effect->AnimationFrame - 0xE) * 0x15);
    } else {
        D_801D0EA4.color.cd = 0x2C;
        edge = 0;
        color = 0x80;
    }
    D_801D0EA4.color.b = color;
    D_801D0EA4.color.g = color;
    D_801D0EA4.color.r = color;
    count = D_801D0D72.count;
    i = 0;
    if (count != 0) {
        flag = D_801D0D72.entries;
        do {
            i++;
            flag->flags = (flag->flags & 0xFE) | edge;
            flag++;
        } while (i < count);
    }
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &baseMatrix);
    BattleSetMatrixPosition(&D_801E8ECC, 0, &baseMatrix);
    matrix = baseMatrix;
    scale.vx = scale.vy = scale.vz = (s16)effect->unk14;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz - ((s16)effect->unk14 >> 3);
    CompMatrix(&baseMatrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801E8EBC = func_800D4D90(&D_801D0EA4, g_cDb->unk70, 0xC, D_801E8EBC);
    if (queue->Count >= 2) {
        edge = queue->Count - 1;
        i = queue->PreviousPreviousWriteIndex;
        trailScale = (s16)effect->unk14;
        for (j = 1; j <= edge; j++) {
            if (i < 0) {
                i = queue->Capacity - 1;
            }
            position = (SVECTOR*)queue->Values[i];
            matrix = baseMatrix;
            trailScale = (trailScale / 3) * 2;
            scale.vx = scale.vy = scale.vz = trailScale;
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = position->vx;
            matrix.t[1] = position->vy;
            matrix.t[2] = position->vz;
            CompMatrix(&baseMatrix, &matrix, &matrix);
            SetRotMatrix(&matrix);
            // A do { } while (0) wrapper around the pointer set.
            do {
                trailColor = &D_801D0EA4.color;
            } while (0);
            SetTransMatrix(&matrix);
            i--;
            color = (color / 3) * 2;
            trailColor->b = color;
            trailColor->g = color;
            trailColor->r = color;
            D_801E8EBC = func_800D4D90((SpriteRenderDesc*)((u8*)trailColor - 4), g_cDb->unk70, 0xC, D_801E8EBC);
        }
    }
    if (effect->AnimationFrame >= 0x14) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Scale -= (effect->unk12 * rsin(0x514)) >> 12;
        effect->u.TargetIndex += (effect->unk12 * rcos(0x514)) >> 12;
        effect->unk12 += effect->unk12 >> 4;
        effect->Pos.vx = effect->Scale;
        sine = rsin(effect->unk18);
        // The amplitude is read once as an unsigned halfword; the damping
        // sign-extends it with shifts (the target loads it with lh and lhu).
        amplitude = (u16)effect->Pos.pad;
        sway = (s16)amplitude * sine;
        damped = (u16)amplitude + (((u16)amplitude << 16) >> 20);
        effect->Pos.pad = damped;
        effect->unk14 += effect->unk16;
        effect->AnimationFrame++;
        effect->unk18 += effect->unk1A;
        effect->unk1A -= effect->unk1A >> 4;
        effect->Pos.vy = effect->u.TargetIndex + (sway >> 12);
    }
}

void func_801B07D4(void) {
    Lv5DeathData* effect;
    u8* colorPtr;
    s32 frame;
    s32 color;
    s32 height;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->AnimationFrame;
    if (frame >= 6) {
        color = -0x80 - ((frame - 6) * 0x15);
    } else {
        color = 0x80;
    }
    colorPtr = D_801D0EB4;
    D_801D0EB6[0] = color;
    D_801D0EB5[0] = color;
    *colorPtr = color;
    height = effect->unk14 << 16;
    BattleSetBillboardMatrix(&effect->Pos, height >> 16, -(height >> 19));
    D_801E8EBC = func_800D4D90((SpriteRenderDesc*)(colorPtr - 4), (u32**)g_cDb->unk70, 0xC, D_801E8EBC);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->unk14 = (u16)((s32)(effect->unk16 * rsin((s32)effect->unk18)) >> 0xC);
        effect->unk18 = (u16)effect->unk18 + effect->unk1A;
        effect->AnimationFrame++;
        effect->unk1A -= effect->unk1A / 6;
    }
}

void func_801B0270();
extern /*?*/ s32 D_8015190F;
extern s32 D_801E8ED4;
extern s32 D_801E8ED8;
extern s32 D_801E8EDC;
extern s32 D_801E8EE0;
extern s32 D_801E8EE4;
extern SVECTOR D_801E8ECC;

typedef struct {
    u8 bytes[8];
} Block;

void func_801B093C(void) {
    Lv5DeathData* effect;
    Lv5DeathData* slot;
    s32 i;

    if (D_80062D98 == 0) {
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        if (effect->AnimationFrame == 6) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B00F8)];
            *(Block*)&slot->Pos = *(Block*)&D_801E8ECC;
            slot->unk14 = 0xC00;
        }
        if (effect->AnimationFrame == 0xE) {
            slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B0270)];
            slot->Pos.vx = 0xE6;
            slot->Pos.vy = -0x10E;
            slot->Pos.vz = -0x258;
            slot->Pos.pad = 0xC8;
            *(Block*)&slot->Scale = *(Block*)&slot->Pos;
            slot->unk12 = 0x3C;
            slot->unk16 = 0x199;
            slot->unk14 = 0x199;
            slot->unk18 = 0x800;
            slot->unk1A = 0x1F4;
            slot->unk1C = 0;
            D_801E8EDC = 0;
            D_801E8ED8 = 0;
            D_801E8ED4 = 0;
            D_801E8EE4 = -1;
            D_801E8EE0 = 6;
            BattleAkaoCommand(0x20, BattlePositionToStereoPan(&D_801E8ECC), 0x10D);
        }
        if (effect->AnimationFrame == 0x1E) {
            i = 0;
            do {
                if ((1 << i) & D_801E8EC4) {
                    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B07D4)];
                    BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &slot->Pos);
                    slot->unk14 = 0;
                    slot->unk16 = 0x4B00;
                    slot->unk1A = 0x15E;
                    slot->unk18 = 0x15E;
                }
                i += 1;
            } while (i < 0xA);
            BattleAkaoCommand(0x20, BattleEntityGetStereoPan(D_801E8EC4), 0x11C);
        }
        if (effect->AnimationFrame == 0x37) {
            i = 0;
            do {
                if ((1 << i) & D_801E8EC4) {
                    func_800D5774(i);
                }
                i += 1;
            } while (i < 0xA);
        }
        if (effect->AnimationFrame >= 0x3C) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B093C(void);

void func_801B0BFC(void) {
    g_BattleEffectSlots[g_BattleEffectCursor].StartFrame = -1;
    BattleGetPartPosition(D_801E8EC8, g_BattleModels[D_801E8EC8].boneIndices[0], &D_801E8ECC);
    D_801E8ECC.vy = (u16)D_801E8ECC.vy - 0x320;
    BattleEffectRegister(func_801B093C);
}

void func_801B0C9C(s32 targetMask, s32 callbackArg) {
    D_801E8EC0 = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B0D28, 0, 0, 0);
    BattleEffectRegister(func_801B0BFC);
    D_801E8EC4 = targetMask;
    D_801E8EC8 = callbackArg;
}
