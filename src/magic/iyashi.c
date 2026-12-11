//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 nextIndex;
    /* 0x04 */ s16 angle;
    /* 0x06 */ s16 angleStep;
    /* 0x08 */ s16 age;
    /* 0x0A */ s16 pad0A;
    /* 0x0C */ SVECTOR velocity;
    /* 0x14 */ char pad14[8];
    /* 0x1C */ SVECTOR points[8];
} IyashiEntry; // size:0x5C

extern IyashiEntry D_801B8388[];
extern s32 D_801B8378;
extern SVECTOR D_801B8334;
extern ModelRenderDesc D_801B833C;
void BattleComputeRelativeMatrix(BattleWorldView* view, BattleModelSub* bone, MATRIX* out);
extern u16 D_801B8372;
extern SVECTOR* D_801B8380;

void func_801B0624(IyashiEntry* entry);
extern EffectModel D_801B0E3C;

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ char pad6[2];
    /* 0x08 */ SVECTOR unk8; // inferred
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ SpriteAnim* frames;
    /* 0x18 */ s16 scale;
    /* 0x1A */ char pad1A[6];
} IyashiData; // size = 0x20

typedef struct {
    /* 0x00 */ u8 bytes[8];
} Block;

extern s8 D_801B8364;
extern u8* D_801DA778;
extern IyashiData g_BattleEffectSlots[];

extern SpriteRenderDesc D_801B834C;

void func_801B0D64(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0D64(targetMask, callbackArg);
    return &D_801B0E3C;
}

void func_801B0028(void) {
    MATRIX matrix;
    VECTOR leftPos;
    VECTOR rightPos;
    s32 depth;
    IyashiData* effect;
    s32 frame;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleComputeRelativeMatrix(&g_BattleWorldView, &g_BattleModels[D_801B8378].boneTransforms[12], &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&D_801B8334, &leftPos, &depth);
    BattleComputeRelativeMatrix(&g_BattleWorldView, &g_BattleModels[D_801B8378].boneTransforms[17], &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&D_801B8334, &rightPos, &depth);
    effect->unk8.vx = (s16)((leftPos.vx + rightPos.vx) / 2);
    effect->unk8.vy = (s16)((leftPos.vy + rightPos.vy) / 2);
    frame = effect->AnimationFrame;
    effect->unk8.vz = (s16)((leftPos.vz + rightPos.vz) / 2);
    if (frame < 10) {
        scale = (frame << 11) / 10;
    } else {
        frame -= 10;
        if (frame < 30) {
            scale = 0x800;
        } else {
            frame -= 30;
            if (frame < 10) {
                scale = (-(frame << 11) / 10) + 0x800;
            } else {
                effect->StartFrame = -1;
                return;
            }
        }
    }
    BattleSetBillboardMatrix(&effect->unk8, scale, 0);
    D_801DA778 = func_800D29D4(&D_801B833C, (u_long**)g_cDb->unk70, 0xC, D_801DA778);
    if (D_80062D98 == 0) {
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B028C(void) {
    IyashiData* effect;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801B834C.frames = effect->frames;
    D_801B834C.frameIndex = effect->AnimationFrame;
    BattleSetBillboardMatrix(&effect->unk8, effect->scale, 0);
    D_801DA778 = func_800D4D90(&D_801B834C, (u_long**)g_cDb->unk70, 0xC, D_801DA778);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= effect->frames->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

// g_BattleModels[i].rootTrans x, y, z. Each is read as a u16 at a 0xB9C stride.
extern u16 D_80151A4C;
extern u16 D_80151A4E;
extern u16 D_80151A50;
extern SpriteAnim D_801B81A8;
extern SpriteAnim D_801B8258;
extern u16 D_801B835A;

void func_801B035C(void) {
    MATRIX matrix;
    SVECTOR pos;
    IyashiData* effect;
    IyashiData* spawn;
    s16 animFrame;
    u16* rotation;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        rotation = &D_801B835A;
        *rotation = effect->unk10;
        RotMatrixYXZ((SVECTOR*)((u8*)rotation - 2), &matrix);
        ApplyMatrixSV(&matrix, &effect->unk8, &pos);
        pos.vx = (u16)pos.vx + *(u16*)((u8*)&D_80151A4C + effect->unk4 * 0xB9C);
        pos.vy = (u16)pos.vy + *(u16*)((u8*)&D_80151A4E + effect->unk4 * 0xB9C);
        pos.vz = (u16)pos.vz + *(u16*)((u8*)&D_80151A50 + effect->unk4 * 0xB9C);
        spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B028C)];
        *(Block*)&spawn->unk8 = *(Block*)&pos;
        if ((u16)effect->AnimationFrame & 1) {
            spawn->frames = &D_801B81A8;
        } else {
            spawn->frames = &D_801B8258;
        }
        spawn->scale = 0x1000;
        effect->unk10 = (effect->unk10 + effect->unk12) & 0xFFF;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->unk8.vy = (u16)effect->unk8.vy + 0x21;
        effect->AnimationFrame = animFrame;
        if (animFrame >= 0x1E) {
            func_800D5774((u32)effect->unk4);
            effect->StartFrame = -1;
        }
    }
}

void func_801B055C(void) {
    IyashiData* effect;
    s8* frameSlot;
    s32 animFrame;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801B8364;
    animFrame = effect->AnimationFrame;
    *frameSlot = (animFrame << 5) - 0x80;
    BattleSetBillboardMatrix(&effect->unk8, 0x1000, -0x80);
    D_801DA778 = BattleEffectSpriteAdd((BattleSpriteDesc*)(frameSlot - 4), (u_long**)g_cDb->unk70, 0xC, D_801DA778);
    if (D_80062D98 == 0) {
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame >= 4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0624(IyashiEntry* entry) {
    SVECTOR corners[4];
    long p;
    long flag;
    s16 phase;
    s32 count;
    s32 step;
    s32 spread;
    s32 index;
    s32 color;
    s32 otz;
    POLY_G4* prim;

    phase = entry->age;
    color = 0x3A000000;
    if (phase < 9) {
        count = phase;
    } else if (phase < 0xD) {
        count = 8;
    } else if (phase < 0x15) {
        count = 0x14 - phase;
    } else {
        return;
    }
    if (count >= 2) {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        spread = count * 20;
        step = 1;
        index = (entry->nextIndex - count) & 7;
        while (step < count) {
            corners[0].vx = corners[1].vx = entry->points[index].vx;
            corners[0].vy = entry->points[index].vy - spread;
            corners[1].vy = entry->points[index].vy + spread;
            corners[0].vz = corners[1].vz = entry->points[index].vz;
            index = (index + 1) & 7;
            spread -= 0x14;
            corners[2].vx = corners[3].vx = entry->points[index].vx;
            corners[2].vy = entry->points[index].vy - spread;
            corners[3].vy = entry->points[index].vy + spread;
            corners[2].vz = corners[3].vz = entry->points[index].vz;
            prim = (POLY_G4*)D_801DA778;
            otz = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (long*)&prim->x0, (long*)&prim->x1,
                              (long*)&prim->x2, (long*)&prim->x3, &p, &flag);
            if (otz > 0) {
                *(u32*)&prim->r1 = color;
                *(u32*)&prim->r0 = color;
                color += 0x101010;
                prim->tag = 0x08000000;
                PSYZ_TAG_WORD(prim, 0x08000000);
                *(u32*)&prim->r3 = color;
                *(u32*)&prim->r2 = color;
                AddPrim(&g_cDb->unk70[otz >> 2], prim);
                D_801DA778 = (u8*)(prim + 1);
            }
            step += 1;
        }
    }
}

void func_801B082C(IyashiEntry* entry) {
    MATRIX matrix;
    s32 unused[2]; // 8 bytes of frame that the function never uses
    u16* rotation;

    if (D_80062D98 == 0) {
        rotation = &D_801B8372;
        *rotation = entry->angle;
        RotMatrixYXZ((SVECTOR*)((u8*)rotation - 2), &matrix);
        ApplyMatrixSV(&matrix, &entry->velocity, &entry->points[entry->nextIndex]);
        entry->points[entry->nextIndex].vx = (u16)entry->points[entry->nextIndex].vx + (u16)D_801B8380->vx;
        entry->points[entry->nextIndex].vy = (u16)entry->points[entry->nextIndex].vy + (u16)D_801B8380->vy;
        entry->points[entry->nextIndex].vz = (u16)entry->points[entry->nextIndex].vz + (u16)D_801B8380->vz;
        entry->nextIndex = ((u16)entry->nextIndex + 1) & 7;
        entry->angle = (entry->angle + entry->angleStep) & 0xFFF;
        entry->velocity.vx = (u16)entry->velocity.vx - (entry->velocity.vx >> 2);
        entry->velocity.vy = (u16)entry->velocity.vy - (entry->velocity.vy >> 3);
        entry->age++;
        if (entry->age >= 20) {
            entry->active = 0;
            return;
        }
    }
    func_801B0624(entry);
}

void func_801B0978(void) {
    s32 i;
    IyashiEntry* entry;
    s32 activeCount;
    IyashiData* effect;

    activeCount = 0;
    i = 0;
    entry = D_801B8388;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    for (; i < 100; i++) {
        if (D_801B8388[i].active != 0) {
            func_801B082C(entry);
            activeCount++;
        }
        entry++;
    }
    if (activeCount == 0) {
        effect->StartFrame = -1;
    }
}

IyashiEntry* func_801B0A28(void) {
    s32 i;
    s16 active;

    i = 0;
    active = 1;
    for (; i < 0x64; i++) {
        if (D_801B8388[i].active == 0) {
            D_801B8388[i].active = active;
            return &D_801B8388[i];
        }
    }
    return NULL;
}

void func_801B0028();
s32 rand();
extern u8 D_801518F6;
extern s32 D_801B8384;

void func_801B0A74(void) {
    s32 unused[16]; // 64 bytes of frame that the function never uses
    IyashiData* effect;
    IyashiData* slot;
    IyashiEntry* entry;
    s32 frame;
    s32 i;
    s32 offset;
    s32 vxRange;
    s32 vyRange;
    s32 vyJitter;
    u16 tableVx;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame;
        if (frame == 0) {
            BattleAkaoCommand(0x20, BattlePositionToStereoPan((SVECTOR*)((u8*)&D_80151A4C + D_801B8378 * 0xB9C)), 0x22);
        }
        if (frame == 0xB) {
            BattleEffectRegister(func_801B0028);
            BattleEffectRegister(func_801B0978);
        }
        if (frame == 0x34) {
            i = 0;
            offset = 0;
            do {
                if (((s32)D_801B8384 >> i) & 1) {
                    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B035C)];
                    slot->unk4 = i;
                    tableVx = *(u16*)(&D_801518F6 + offset);
                    slot->unk8.vy = -0x3E8;
                    slot->unk8.vz = 0;
                    slot->unk8.vx = tableVx;
                    slot->unk10 = rand() & 0xFFF;
                    slot->unk12 = 0x200;
                }
                i++;
                offset += 0xB9C;
            } while (i < 0xA);
        }
        if (frame >= 0xB) {
            frame -= 0xB;
            if (frame < 0x50 && !(frame & 3)) {
                entry = func_801B0A28();
                if (entry != NULL) {
                    vxRange = (frame * 0x19) + 0x3E8;
                    vyRange = (frame * 6) + 0x1F4;
                    entry->velocity.vx = (rand() % vxRange) + vxRange;
                    vyJitter = rand() % vyRange;
                    entry->velocity.vz = 0;
                    entry->velocity.vy = -vyJitter - vyRange;
                    entry->angle = rand() & 0xFFF;
                    entry->angleStep = (rand() & 0x3F) + 0x80;
                    entry->nextIndex = 0;
                    entry->age = 0;
                }
            }
        }
        if (effect->AnimationFrame == 0x5B) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

extern u8 D_801BA778[2][0x10000];

void func_801B0D04(void) {
    IyashiData* effect = &g_BattleEffectSlots[g_BattleEffectCursor];

    D_801DA778 = D_801BA778[effect->AnimationFrame];
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
    effect->AnimationFrame ^= 1;
}

extern u_long D_801B1D1C[];
extern BattleModel* D_801B837C;

void func_801B0D64(s32 targetMask, s32 callbackArg) {
    s32 offset;

    BattleSetLoadTimToVram(D_801B1D1C, 0, 0, 0);
    BattleEffectRegister(func_801B0D04);
    BattleEffectRegister(func_801B0A74);
    D_801B8384 = targetMask;
    D_801B8378 = callbackArg;
    D_801B837C = &g_BattleModels[callbackArg];
    // The original adds one SVECTOR to rootRot (its neighbour rootTrans).
    D_801B8380 = &g_BattleModels[callbackArg].rootRot + 1;
    for (offset = 99 * sizeof(IyashiEntry); offset >= 0; offset -= sizeof(IyashiEntry)) {
        ((IyashiEntry*)((u8*)D_801B8388 + offset))->active = 0;
    }
}
