//! PSYQ=3.3 CC1=2.6.3

// Preserve the volatile pause read used by the model update.
#define FF7_PAUSE_FLAG_VOLATILE
#include "common.h"

#include "magic.h"
#include "../battle/battle.h"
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
extern s16 D_801D859C;
extern s32 D_801D85A4;
extern s16 D_801D85AA;
extern s16 D_801D5B6C;
extern s16 D_801D7910;
extern s16 D_801D7A54;
extern SVECTOR D_801D2028[];
extern SVECTOR D_801D3DCC[];
extern u16 D_801031EA;
void func_801B0D98(void);
void BattleFixedPointRampUpdateInit(s32 value, s32 frames);
extern CVECTOR D_800F5B70;
extern u8 D_801D85B4[2][0xC000];
extern void* D_801F05B4;
extern Hari1000Data g_BattleEffectSlots[];
extern SVECTOR D_801D8584;
extern SpriteRenderDesc D_801D8514;
extern SpriteAnim* D_801D8520[];
extern s16 D_801D8530[];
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
extern CVECTOR D_801D857C;
extern u16 D_801D8580;
extern s16 D_801D8596;
extern s16 g_BattleDetachedCursor;
extern s32 D_801D8180;
extern u16 D_801D8540[];
extern u8 D_801D853C;
extern u8 D_801D853D;
extern u8 D_801D853E;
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
extern Hari1000TargetData g_BattleDetachedSlots[];
void func_801B11FC(void);
void func_801B1784(s32 targetMask, s32 callbackArg);
extern u_long D_801B1800[];
void func_800BBA84(u16 arg0, s32 arg1, s32 arg2);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1784(targetMask, callbackArg); }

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
    D_801F05B4 = D_801D85B4[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B04C8(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, D_801D8530[effect->Rotation], 0);
    D_801D8514.frameIndex = effect->AnimationFrame;
    D_801D8514.frames = D_801D8520[effect->Rotation];
    D_801F05B4 = func_800D4D90(&D_801D8514, g_cDb->unk70, 0xC, D_801F05B4);
    if (D_80062D98 == 0) {
        if (effect->Rotation <= 0) {
            effect->Pos.vx += effect->Velocity.vx;
            effect->Pos.vy += effect->Velocity.vy;
            effect->Pos.vz += effect->Velocity.vz;
        }
        effect->AnimationFrame++;
        if (effect->AnimationFrame == D_801D8520[effect->Rotation]->frameCount) {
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
    D_801D8540[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801D8540 - 8);
    value = 0x40 - (effect->AnimationFrame << 2);
    D_801D853E = value;
    D_801D853D = value;
    D_801D853C = value;
    D_80163C74 = func_800D4D90(desc, g_cDb->unk70, 12, D_80163C74);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame >= D_801D8180) {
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
        effect->Velocity.vy += 40;
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        spawned->Pos.vz = effect->Pos.vz;
        spawned->Velocity.vx = effect->Velocity.vx >> 1;
        spawned->Velocity.vy = effect->Velocity.vy >> 1;
        spawned->Velocity.vz = effect->Velocity.vz >> 1;
        spawned->Rotation = 1;
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 10) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801D8564;
extern VECTOR D_801D8544;
extern ModelRenderDesc D_801D8554;
extern SpriteRenderDesc D_801D856C;

void func_801B0810(void) {
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    Hari1000Data* effect;
    Hari1000Data* spawned;
    s16 frame;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleMatrixFromDirection(&effect->Velocity, &direction);
    RotMatrix(&D_801D8564, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &D_801D8544);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    D_801F05B4 = func_800D29D4(&D_801D8554, g_cDb->unk70, 12, D_801F05B4);
    BattleSetBillboardMatrix(&effect->Pos, 0x2000, 0);
    frame = (u16)effect->AnimationFrame;
    D_801D856C.frameIndex = frame % 3;
    D_801F05B4 = func_800D4D90(&D_801D856C, g_cDb->unk70, 12, D_801F05B4);
    if (D_80062D98 == 0) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
        spawned->Pos.vx = (u16)effect->Pos.vx;
        spawned->Pos.vy = (u16)effect->Pos.vy;
        spawned->Pos.vz = (u16)effect->Pos.vz;
        spawned->Rotation = 3;
        effect->Pos.vx = (u16)effect->Pos.vx + (u16)effect->Velocity.vx;
        effect->Pos.vy = (u16)effect->Pos.vy + (u16)effect->Velocity.vy;
        effect->Pos.vz = (u16)effect->Pos.vz + (u16)effect->Velocity.vz;
        effect->Velocity.vy = (u16)effect->Velocity.vy + 30;
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 20) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A34(void) {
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
    D_801D8580 = effect->FrameIndex;
    if (brightness == 8) {
        D_801D857C.cd = 0x2C;
    } else {
        D_801D857C.cd = 0x2E;
    }
    color = &D_801D857C;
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

void func_801B0C50(void) {
    MATRIX rotation;
    MATRIX matrix;
    VECTOR scale;
    Hari1000Data* effect;
    s16* frameSlot;
    s32 frameFixed;
    s32 scaleValue;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    RotMatrix(&D_801D8584, &rotation);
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
    frameSlot = &D_801D8596;
    *frameSlot = frameFixed;
    D_801F05B4 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801F05B4);
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0D98(void) {
    MATRIX rotation;
    MATRIX view;
    struct {
        SVECTOR angles;
        // Preserve the original spacing between the rotation and scale locals.
        u8 pad[0x18];
        VECTOR scale;
    } workspace;
    Hari1000Data* effect;
    Hari1000TargetData* particle;
    ModelRenderDesc* desc;
    SVECTOR* controls;
    SVECTOR* destination;
    SVECTOR* source;
    s16* controlCount;
    s32* flags;
    u16* progress;
    void* drawBuffer;
    void* renderBuffer;
    s32 primitiveCount;
    u32** primitiveList;
    s32 scaleValue;
    s32 angleFrame;
    s16 pointCount;
    s16 pointLimit;
    SVECTOR* startPoint;
    SVECTOR* endPoint;
    SVECTOR* outPoint;
    s32 progressValue;
    s32 shade;
    s16 i;
    s16 angle;
    u8 pauseFlag;
    s16 radius;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angleFrame = effect->AnimationFrame;
    workspace.angles.vz = 0;
    workspace.angles.vx = 0;
    workspace.angles.vy = angleFrame << 5;
    RotMatrix(&workspace.angles, &rotation);
    scaleValue = effect->AnimationFrame * 0x190 + 0x1000;
    workspace.scale.vx = workspace.scale.vy = workspace.scale.vz = scaleValue;
    ScaleMatrix(&rotation, &workspace.scale);
    rotation.t[0] = effect->Pos.vx;
    rotation.t[1] = effect->Pos.vy;
    rotation.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &rotation, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    flags = &D_801D85A4;
    desc = (ModelRenderDesc*)((u8*)flags - 4);
    controlCount = &D_801D5B6C;
    desc->flags = 0;
    desc->model = controlCount;
    D_801D85AA = D_801D859C << 4;
    primitiveCount = 0xC;
    renderBuffer = D_801F05B4;
    drawBuffer = func_800D29D4(desc, (u32**)g_cDb->unk70, primitiveCount, renderBuffer);
    primitiveList = (u32**)g_cDb->unk70;
    desc->flags = 0x28;
    renderBuffer = drawBuffer;
    primitiveCount = 0xC;
    D_801F05B4 = renderBuffer;
    desc->model = &D_801D7910;
    drawBuffer = func_800D29D4(desc, primitiveList, primitiveCount, renderBuffer);
    primitiveList = (u32**)g_cDb->unk70;
    shade = D_801D859C;
    desc->flags = 0xA8;
    desc->model = &D_801D7A54;
    D_801D85AA = 0x1000 - (shade << 9);
    D_801F05B4 = drawBuffer;
    primitiveCount = 0xC;
    renderBuffer = D_801F05B4;
    D_801F05B4 = func_800D29D4(desc, primitiveList, primitiveCount, renderBuffer);

    pauseFlag = D_80062D98;
    if (pauseFlag == 0) {
        pointCount = *controlCount;
        destination = D_801D2028;
        source = D_801D3DCC;
        controls = (SVECTOR*)((u8*)controlCount + 4);
        pointCount /= 8;
        i = 0;
        if (pauseFlag < pointCount) {
            pointLimit = pointCount;
            do {
                startPoint = &destination[i];
                endPoint = &source[i];
                outPoint = &controls[i];
                outPoint->vx = startPoint->vx + (endPoint->vx - startPoint->vx) * effect->AnimationFrame / 30;
                outPoint->vy = startPoint->vy + (endPoint->vy - startPoint->vy) * effect->AnimationFrame / 30;
                outPoint->vz = startPoint->vz + (endPoint->vz - startPoint->vz) * effect->AnimationFrame / 30;
            } while (++i < pointLimit);
        }
        if (effect->AnimationFrame < 0x16) {
            radius = effect->AnimationFrame * 0x50;
            i = 0;
            do {
                angle = rand() % 0x1000;
                particle = &g_BattleDetachedSlots[BattleDetachedRegister(func_801B060C)];
                particle->SourcePos.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                particle->SourcePos.vz = (u16)effect->Pos.vz + ((rsin(angle) * radius) >> 12);
                particle->SourcePos.vy = -0x96;
                particle->unk1A = 2;
                i++;
            } while (i < 4);
        }
        progress = &D_801031EA;
        progressValue = *progress;
        frame = effect->AnimationFrame;
        progressValue -= 8;
        *progress = progressValue + (frame % 2) * 16;
        if (effect->AnimationFrame >= 0x17) {
            D_801D859C--;
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B11FC(void) {
    // These unused locals preserve the original 0x60-byte stack frame.
    MATRIX unusedMatrix;
    VECTOR unusedVector;
    SVECTOR unusedRotation;
    Hari1000Data* effect;
    Hari1000Data* spawned;
    s16 angle;
    s16 i;
    s16 frame;
    s32 angleOffset;
    s32 horizontalVelocity;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 != 0) {
        return;
    }
    if (effect->AnimationFrame < 0xA) {
        for (i = 0; i < 4; i++) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B04C8)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vy = effect->Pos.vy;
            spawned->Pos.vz = effect->Pos.vz;
            angle = rand() % 0x1000;
            spawned->Velocity.vx = (s16)((u32)(rcos(angle) * 5) >> 8);
            spawned->Velocity.vz = (s16)((u32)(rsin(angle) * 5) >> 8);
            spawned->Velocity.vy = -rand() % 80;
            spawned->Rotation = 0;
        }
    }
    if (effect->AnimationFrame == 5) {
        angle = ratan2(effect->Velocity.vx - effect->Pos.vx, effect->Velocity.vz - effect->Pos.vz);
        i = 0;
        do {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B06F0)];
            spawned->Pos.vx = effect->Pos.vx;
            spawned->Pos.vy = effect->Pos.vy;
            spawned->Pos.vz = effect->Pos.vz;
            angleOffset = i * 0x258 - 0x12C;
            spawned->Velocity.vx = (s16)((u32)(rsin(angle + angleOffset) * 0x4B) >> 0xB);
            spawned->Velocity.vz = (s16)((u32)(rcos(angle + angleOffset) * 0x4B) >> 0xB);
            spawned->Velocity.vy = (-rand() % 200) - 0xC8;
        } while (++i < 2);
    }
    if (effect->AnimationFrame == 0xA) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0810)];
        spawned->Pos.vx = effect->Pos.vx;
        spawned->Pos.vy = effect->Pos.vy;
        spawned->Pos.vz = effect->Pos.vz;
        horizontalVelocity = (effect->Velocity.vx - effect->Pos.vx) / 20;
        spawned->Velocity.vy = -0x12C;
        spawned->Velocity.vx = horizontalVelocity;
        spawned->Velocity.vz = (effect->Velocity.vz - effect->Pos.vz) / 20;
    }
    if (effect->AnimationFrame == 0x32) {
        func_800D5774((u32)effect->FrameIndex);
    }
    if (effect->AnimationFrame == 0x1E) {
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D98)];
        {
            s16 targetX = effect->Velocity.vx;

            spawned->Pos.vy = 0;
            spawned->Pos.vx = targetX;
            spawned->Pos.vz = effect->Velocity.vz;
        }
        spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0C50)];
        {
            s16 targetX = effect->Velocity.vx;

            spawned->Pos.vy = -0x12C;
            spawned->Pos.vx = targetX;
            spawned->Pos.vz = effect->Velocity.vz;
        }
        for (i = 0; i < 0x14; i++) {
            spawned = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A34)];
            spawned->Pos.vx = effect->Velocity.vx;
            spawned->Pos.vz = effect->Velocity.vz;
            spawned->Pos.vy = 0;
            func_801B01CC(-0xFA, 0x64, &spawned->Velocity);
            spawned->Rotation = rand() % 7;
        }
        BattleFixedPointRampUpdateInit(0x1000, 0xA);
        D_800F5B70.r = 0x20;
        D_800F5B70.g = 0;
        D_800F5B70.b = 0;
        func_800BBA84(0x176, effect->FrameIndex, 0x40);
    }
    effect->AnimationFrame++;
    frame = effect->AnimationFrame;
    if (frame == 0x3C) {
        BattleFixedPointRampUpdateInit(0, 0xA);
        effect->StartFrame = -1;
    }
}

void func_801B16C4(s32 target, s32 callbackArg) {
    Hari1000TargetData* effect;

    effect = (Hari1000TargetData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B11FC)];
    BattleGetPartPosition(callbackArg, g_BattleModels[callbackArg].boneIndices[9], &effect->SourcePos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
    effect->TargetIndex = target;
}

void func_801B1784(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(func_801B045C);
    BattleSetLoadTimToVram(D_801B1800, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 4, func_801B16C4);
    func_800BBA84(0x82, callbackArg, 0x40);
}
