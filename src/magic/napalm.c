//! PSYQ=3.3 CC1=2.6.3

// Volatile pause flag.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
extern SVECTOR g_BattleCameraTarget;
extern SVECTOR D_801D2118[];
extern SVECTOR D_801D3EBC[];
extern s16 D_801D5C5C;
extern s16 D_801D7A00;
extern s16 D_801D7B44;
extern s16 D_801D8878;
extern s32 D_801D8880;
extern u_long D_801B18F0[];
extern VECTOR D_801D8814;
extern ModelRenderDesc D_801D8824;
extern SVECTOR D_801D8834;
extern s16 D_801D8844[];
extern s16 D_801D8850;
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
extern u8 D_801D888C[2][0xC000];
extern void* D_801F088C;
extern Hari1000Data g_BattleEffectSlots[];
extern SVECTOR D_801D8860;
extern s16 D_801D8872;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Center;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 Rotation;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 FrameIndex;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 CallbackArg;
} ScopeData; // size:0x20
extern void* D_80163C74;
extern CVECTOR D_801D8858;
extern u16 D_801D885C;
typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR SourcePos;
    /* 0x0C */ SVECTOR Pos;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 TargetIndex;
    /* 0x1E */ s16 unk1E;
} Hari1000TargetData;
extern s32 D_801D85E4;
extern u8 D_801D880C;
extern u8 D_801D880D;
extern u8 D_801D880E;
extern u16 D_801D8810[];
extern s16 g_BattleDetachedCursor;
extern Hari1000TargetData g_BattleDetachedSlots[];
extern s16 D_801D8804[];
extern u16 D_801D87F8;
extern SpriteAnim* D_801D87FC[];
void func_801B17AC(s32 targetMask, s32 callbackArg);
static void func_801B045C(void);
void func_801B12D8(void);
void func_801B07D4(void);
void func_801B0E74(void);
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);
s32 BattleDetachedRegister(void (*callback)(void));

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1884(targetMask, callbackArg); }

static void func_801B0020(s16 targetMask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 i;
    s16 count;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < 10; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, g_BattleModels[i].boneIndices[0], &pos);
            count++;
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

static void func_801B01CC(s32 base, s16 range, SVECTOR* out) {
    SVECTOR offset;
    SVECTOR rot;
    MATRIX matrix;

    offset.vx = offset.vz = 0;
    offset.vy = base + ((rand() % range) * 2 - range);
    rot.vy = 0;
    rot.vx = rand() % 800 - 400;
    rot.vz = rand() % 800 - 400;
    RotMatrix(&rot, &matrix);
    ApplyMatrixSV(&matrix, &offset, out);
}

static void func_801B02FC(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
    MATRIX matrix;
    MATRIX rotation;
    VECTOR normal;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)matrix.t, &flag);
    if (depthBias != 0) {
        VectorNormal((VECTOR*)matrix.t, &normal);
        matrix.t[0] = ((depthBias * normal.vx) >> 12) + matrix.t[0];
        matrix.t[1] = ((depthBias * normal.vy) >> 12) + matrix.t[1];
        matrix.t[2] = ((depthBias * normal.vz) >> 12) + matrix.t[2];
    }
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = scale;
    RotMatrixYXZ(rot, &rotation);
    MulMatrix(&matrix, &rotation);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

static void func_801B045C(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801F088C = D_801D888C[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B04C8(void) {
    Hari1000Data* effect;
    u16* frameSlot;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, D_801D8804[effect->Rotation], 0);
    frameSlot = &D_801D87F8;
    desc = (SpriteRenderDesc*)((u8*)frameSlot - 8);
    desc->frameIndex = effect->AnimationFrame;
    desc->frames = D_801D87FC[effect->Rotation];
    D_801F088C = func_800D4D90(desc, g_cDb->unk70, 0xC, D_801F088C);
    if (D_80062D98 == 0) {
        if (effect->Rotation == 0) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D87FC[effect->Rotation]->frameCount) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B060C(void) {
    Hari1000TargetData* effect;
    SpriteRenderDesc* desc;
    s32 value;

    effect = (Hari1000TargetData*)&g_BattleDetachedSlots[g_BattleDetachedCursor];
    BattleSetBillboardMatrix(&effect->SourcePos, 0x1800, 0);
    D_801D8810[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D8810 - 8);
    value = 0x40 - (effect->AnimationFrame << 2);
    D_801D880E = value;
    D_801D880D = value;
    D_801D880C = value;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D85E4) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B06F0(void) {
    Hari1000Data* effect;
    Hari1000Data* spawned;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        effect->Velocity.vy += 10;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        spawned->Pos.vz = effect->Pos.vz;
        spawned->Rotation = 1;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B07D4(void) {
    MATRIX rotationMatrix;
    MATRIX worldMatrix;
    SVECTOR trailPosition;
    SVECTOR trailStep;
    Hari1000Data* effect;
    s16 nextAnimationFrame;
    s16 i;
    s16* frameSlot;
    void* primitiveList;

    D_801D8834.vx = -0x400;
    D_801D8834.vy = -0x400;
    D_801D8834.vz = 0;
    effect = (Hari1000Data*)&g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D8834, &rotationMatrix);
    RotMatrixY((s32)effect->Scale, &rotationMatrix);
    ScaleMatrix(&rotationMatrix, &D_801D8814);
    rotationMatrix.t[0] = effect->Pos.vx;
    rotationMatrix.t[1] = effect->Pos.vy;
    rotationMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotationMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    SetFarColor(0, 0, 0);
    D_801F088C = func_800D29D4(&D_801D8824, (u32**)g_cDb->unk70, 0xC, D_801F088C);
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    D_801D8844[0] = effect->AnimationFrame % 3;
    primitiveList = func_800D4D90((SpriteRenderDesc*)((u8*)D_801D8844 - 8), g_cDb->unk70, 0xC, D_801F088C);
    trailPosition.vx = (u16)effect->Pos.vx;
    trailPosition.vy = (u16)effect->Pos.vy;
    trailPosition.vz = (u16)effect->Pos.vz;
    D_801F088C = primitiveList;
    i = 0;
    trailStep.vx = (-rsin(effect->Scale) * ((s16)(effect->AnimationFrame % 2) * 80 + 80)) >> 12;
    trailStep.vz = (-rcos(effect->Scale) * ((s16)(effect->AnimationFrame % 2) * 80 + 80)) >> 12;
    frameSlot = &D_801D8850;
    do {
        BattleSetBillboardMatrix(&trailPosition, 0x2000, 0);
        *frameSlot = i >> 1;
        D_801F088C = func_800D4D90((SpriteRenderDesc*)((u8*)frameSlot - 8), g_cDb->unk70, 0xC, D_801F088C);
        i++;
        trailPosition.vx += trailStep.vx;
        trailPosition.vz += trailStep.vz;
    } while (i < 0xC);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Velocity.vx;
        effect->Pos.vy += effect->Velocity.vy;
        effect->Pos.vz += effect->Velocity.vz;
        nextAnimationFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextAnimationFrame;
        if (nextAnimationFrame == 0xA) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B10(void) {
    MATRIX rotationMatrix;
    MATRIX matrix;
    SVECTOR rotation;
    s32 flag;
    ScopeData* effect;
    s16 brightness;
    s16 i;
    CVECTOR* color;

    effect = (ScopeData*)&g_BattleEffectSlots[g_BattleEffectCursor];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    if (effect->AnimationFrame >= 22) {
        brightness = 30 - effect->AnimationFrame;
    } else {
        brightness = 8;
    }
    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->Rotation;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->Pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x2000;
    RotMatrixYXZ(&rotation, &rotationMatrix);
    MulMatrix(&matrix, &rotationMatrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801D885C = effect->FrameIndex;
    if (brightness == 8) {
        D_801D8858.cd = 0x2C;
    } else {
        D_801D8858.cd = 0x2E;
    }
    color = &D_801D8858;
    color->r = color->g = color->b = brightness << 4;
    D_80163C74 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Center.vx;
        effect->Pos.vy += effect->Center.vy;
        effect->Pos.vz += effect->Center.vz;
        if (effect->Pos.vy > 0) {
            effect->Pos.vy = 0;
            effect->Center.vy = effect->Center.vy * -1;
        }
        effect->Center.vy += 20;
        effect->Rotation += 0x200;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 30) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D2C(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    Hari1000Data* effect;
    s16* frameSlot;
    s32 frameFixed;
    s32 scaleValue;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D8860, &rotation);
    scaleValue = effect->AnimationFrame * 0x5DC;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotation, &scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frameFixed = effect->AnimationFrame << 8;
    frameSlot = &D_801D8872;
    *frameSlot = frameFixed;
    D_801F088C = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801F088C);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0E74(void) {
    MATRIX rotationMatrix;
    MATRIX worldMatrix;
    SVECTOR rotation;
    char unused[24]; // The reference reserves 24 bytes of unused locals.
    VECTOR scale;
    Hari1000Data* effect;
    Hari1000TargetData* particle;
    ModelRenderDesc* desc;
    s32* descFlags;
    SVECTOR* path;
    s16* pointCount;
    SVECTOR* start;
    SVECTOR* end;
    SVECTOR* startPoint;
    SVECTOR* endPoint;
    SVECTOR* outputPoint;
    s16 i;
    s16 angle;
    s16 frame;
    s32 scaleValue;
    s16 particleRadius;
    s16 pointLimit;
    s16* phase;
    u16 phaseHeight;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vy = effect->AnimationFrame * 32;
    rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &rotationMatrix);
    scaleValue = effect->AnimationFrame * 0x190 + 0x1000;
    scale.vx = scale.vy = scale.vz = scaleValue;
    ScaleMatrix(&rotationMatrix, &scale);
    rotationMatrix.t[0] = effect->Pos.vx;
    rotationMatrix.t[1] = effect->Pos.vy;
    rotationMatrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotationMatrix, &worldMatrix);
    SetRotMatrix(&worldMatrix);
    SetTransMatrix(&worldMatrix);
    SetFarColor(0, 0, 0);
    descFlags = &D_801D8880;
    desc = (ModelRenderDesc*)((u8*)descFlags - 4);
    desc->flags = 0x28;
    pointCount = &D_801D5C5C;
    desc->model = (s32*)pointCount;
    desc->color = (u16)D_801D8878 << 4;
    D_801F088C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801F088C);
    desc->flags = 0x28;
    desc->model = (s32*)&D_801D7A00;
    D_801F088C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801F088C);
    fade = 0x1000 - D_801D8878 * 512;
    desc->flags = 0xA8;
    desc->model = (s32*)&D_801D7B44;
    desc->color = fade;
    D_801F088C = func_800D29D4(desc, (u32**)g_cDb->unk70, 0xC, D_801F088C);
    if (D_80062D98 == 0) {
        start = D_801D2118;
        end = D_801D3EBC;
        path = (SVECTOR*)((u8*)pointCount + 4);
        pointLimit = *pointCount / 8;
        for (i = 0; i < pointLimit; i++) {
            startPoint = start + i;
            endPoint = end + i;
            outputPoint = path + i;
            outputPoint->vx = startPoint->vx + ((endPoint->vx - startPoint->vx) * effect->AnimationFrame) / 30;
            outputPoint->vy = startPoint->vy + ((endPoint->vy - startPoint->vy) * effect->AnimationFrame) / 30;
            outputPoint->vz = startPoint->vz + ((endPoint->vz - startPoint->vz) * effect->AnimationFrame) / 30;
        }
        if (effect->AnimationFrame < 0x16) {
            i = 0;
            particleRadius = effect->AnimationFrame * 0x50;
            do {
                angle = rand() % 0x1000;
                particle = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B060C)];
                particle->SourcePos.vx = effect->Pos.vx + ((rcos(angle) * particleRadius) >> 12);
                particle->SourcePos.vz = effect->Pos.vz + ((rsin(angle) * particleRadius) >> 12);
                particle->SourcePos.vy = -0x96;
                particle->unk1A = 2;
                i++;
            } while (i < 4);
        }
        phase = &g_BattleCameraTarget.vy;
        phaseHeight = *phase - 8;
        *phase = phaseHeight + ((s16)(effect->AnimationFrame % 2) * 16);
        if (effect->AnimationFrame >= 0x17) {
            D_801D8878--;
        }
        frame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B12D8(void) {
    Hari1000Data* spawnedEffect;
    Hari1000Data* effect;
    s16 nextIndex;
    s16 randomAngle;
    s32 baseAngle;
    s16 nextFrame;
    s16 loopIndex;
    s32 heightOffset;
    s32 randomValue;
    s32 negativeRandom;
    s32 adjustedRandom;
    // The reference reserves this space in its 96-byte stack frame.
    char stackPadding[56];

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0xA) {
            loopIndex = 0;
            do {
                spawnedEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
                spawnedEffect->Pos.vx = (s16)(u16)effect->Pos.vx;
                spawnedEffect->Pos.vy = (s16)(u16)effect->Pos.vy;
                spawnedEffect->Pos.vz = (s16)(u16)effect->Pos.vz;
                randomValue = rand();
                adjustedRandom = randomValue;
                if (randomValue < 0) {
                    adjustedRandom = randomValue + 0xFFF;
                }
                randomAngle = randomValue - ((adjustedRandom >> 0xC) << 0xC);
                spawnedEffect->Velocity.vx = (s16)((u32)(rcos((s32)randomAngle) * 5) >> 8);
                spawnedEffect->Velocity.vz = (s16)((u32)(rsin((s32)randomAngle) * 5) >> 8);
                negativeRandom = -rand();
                nextIndex = loopIndex + 1;
                loopIndex = nextIndex;
                spawnedEffect->Rotation = 0;
                spawnedEffect->Velocity.vy = negativeRandom % 0x50;
            } while (nextIndex < 4);
        }
        if (effect->AnimationFrame == 5) {
            loopIndex = 0;
            baseAngle = (s16)ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
            do {
                spawnedEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B06F0)];
                spawnedEffect->Pos.vx = (s16)(u16)effect->Pos.vx;
                spawnedEffect->Pos.vy = (s16)(u16)effect->Pos.vy;
                heightOffset = loopIndex * 0x258 - 0x12C;
                spawnedEffect->Pos.vz = (s16)(u16)effect->Pos.vz;
                spawnedEffect->Velocity.vx = (s16)((u32)(rsin(baseAngle + heightOffset) * 0x4B) >> 0xB);
                spawnedEffect->Velocity.vz = (s16)((u32)(rcos(baseAngle + heightOffset) * 0x4B) >> 0xB);
                nextIndex = loopIndex + 1;
                loopIndex = nextIndex;
                spawnedEffect->Velocity.vy = (-rand() % 50) - 0x32;
            } while (nextIndex < 2);
        }
        if (effect->AnimationFrame == 0xA) {
            spawnedEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B07D4)];
            spawnedEffect->Pos.vx = (s16)(u16)effect->Pos.vx;
            spawnedEffect->Pos.vy = (s16)(u16)effect->Pos.vy;
            spawnedEffect->Pos.vz = (s16)(u16)effect->Pos.vz;
            spawnedEffect->Velocity.vx = (effect->Velocity.vx - effect->Pos.vx) / 10;
            spawnedEffect->Velocity.vy = (effect->Velocity.vy - effect->Pos.vy) / 10;
            spawnedEffect->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 10;
            spawnedEffect->Scale = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
        }
        if (effect->AnimationFrame == 0x28) {
            func_800D5774((u32)effect->FrameIndex);
        }
        if (effect->AnimationFrame == 0x14) {
            loopIndex = 0;
            spawnedEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0E74)];
            spawnedEffect->Pos.vx = (s16)(u16)effect->Velocity.vx;
            spawnedEffect->Pos.vy = 0;
            spawnedEffect->Pos.vz = (s16)(u16)effect->Velocity.vz;
            spawnedEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D2C)];
            spawnedEffect->Pos.vx = (s16)(u16)effect->Velocity.vx;
            spawnedEffect->Pos.vy = -0x12C;
            spawnedEffect->Pos.vz = (s16)(u16)effect->Velocity.vz;
            do {
                spawnedEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B10)];
                spawnedEffect->Pos.vx = (s16)(u16)effect->Velocity.vx;
                spawnedEffect->Pos.vz = (s16)(u16)effect->Velocity.vz;
                spawnedEffect->Pos.vy = 0;
                func_801B01CC(-0xFA, 0x64, &spawnedEffect->Velocity);
                nextIndex = loopIndex + 1;
                loopIndex = nextIndex;
                spawnedEffect->Rotation = rand() % 7;
            } while (nextIndex < 0x14);
            func_800BBA84(0x176, effect->FrameIndex, 0x40);
        }
        nextFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 0x37) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B17AC(s32 targetMask, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B12D8)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(targetMask, g_BattleModels[targetMask].boneIndices[0], &effect->Pos);
    effect->TargetIndex = targetMask;
    func_800BBA84(0x82, callbackArg, 0x40);
}

void func_801B1884(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B18F0, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B17AC);
}
