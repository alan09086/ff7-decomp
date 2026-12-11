//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"

#include "../battle/battle.h"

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
extern s16 D_801DC8D4;
extern SVECTOR D_801C4858;
extern SVECTOR D_801C4860;
extern VECTOR D_801C4890;
extern ModelRenderDesc D_801C48A0;
extern CVECTOR D_801C48B4;
extern u16 D_801C48B8;
extern void* D_80163C74;
extern VECTOR D_801C4868;
extern ModelRenderDesc D_801C4878;
extern s16 D_801C488A;
extern s16 D_801C488C;
void func_801B04D0(SVECTOR* pos, SVECTOR* rotation, s16 angle);

extern u8 D_801C48D0[2][0xC000];
extern void* D_801DC8D0;
extern ScopeData g_BattleEffectSlots[];

extern EffectModel D_801C2648;
extern s16 D_801C48CA[1];

void func_801B13F8(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B13F8(targetMask, callbackArg);
    return &D_801C2648;
}

static void func_801B0028(s16 targetMask, SVECTOR* center) {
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

static void func_801B01D4(s32 base, s16 range, SVECTOR* out) {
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

static void func_801B0304(SVECTOR* pos, SVECTOR* rot, s16 scale, s32 depthBias) {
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

static void func_801B0464(void) {
    ScopeData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801DC8D0 = D_801C48D0[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

void func_801B04D0(SVECTOR* pos, SVECTOR* rotation, s16 angle) {
    SVECTOR randomRotation;
    SVECTOR origin;
    SVECTOR endpoint;
    MATRIX matrix;
    s32 flag;
    s32 p;
    s16 i;
    LINE_G2* line;
    TILE_1* tile;
    s32 depth;

    RotMatrix(rotation, &matrix);
    RotMatrixY(angle, &matrix);
    matrix.t[0] = pos->vx;
    matrix.t[1] = pos->vy;
    matrix.t[2] = pos->vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&D_801C4858, &origin, &flag);
    for (i = 0; i < 10; i++) {
        randomRotation.vx = rand() % 0x1000;
        randomRotation.vy = rand() % 0x1000;
        randomRotation.vz = 0;
        RotMatrixYXZ(&randomRotation, &matrix);
        matrix.t[0] = origin.vx;
        matrix.t[1] = origin.vy;
        matrix.t[2] = origin.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_801C4860.vz = rand() % 100 + 100;
        RotTransSV(&D_801C4860, &endpoint, &flag);
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        line = D_801DC8D0;
        SetLineG2(line);
        SetSemiTrans(line, 1);
        depth = RotTransPers(&origin, (s32*)&line->x0, &p, &flag);
        if (depth > 0) {
            line->g1 = 0x40;
            line->b1 = 0;
            line->r0 = line->g0 = line->b0 = 0;
            line->r1 = 0x80;
            RotTransPers(&endpoint, (s32*)&line->x1, &p, &flag);
            AddPrim(&g_cDb->unk70[depth >> 2], line);
            D_801DC8D0 = line + 1;
        }
        randomRotation.vx = rand() % 0x1000;
        randomRotation.vy = rand() % 0x1000;
        randomRotation.vz = 0;
        RotMatrixYXZ(&randomRotation, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        D_801C4860.vz = rand() % 100 + 100;
        RotTransSV(&D_801C4860, &endpoint, &flag);
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        tile = D_801DC8D0;
        SetTile1(tile);
        SetSemiTrans(tile, 1);
        depth = RotTransPers(&endpoint, (s32*)&tile->x0, &p, &flag);
        if (depth > 0) {
            tile->r0 = 0x80;
            tile->g0 = 0x40;
            tile->b0 = 0;
            AddPrim(&g_cDb->unk70[depth >> 2], tile);
            D_801DC8D0 = tile + 1;
        }
    }
}

void func_801B0898(void) {
    s32 unused[8]; // 32 bytes of frame that the function never uses
    MATRIX localMatrix;
    MATRIX drawMatrix;
    ScopeData* effect;
    SVECTOR* rotation;
    s16 animationFrame;
    s32 frame;
    s16* frameSlot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameSlot = &D_801C488C;
    rotation = (SVECTOR*)((u8*)frameSlot - 4);
    frame = effect->AnimationFrame;
    *frameSlot = -frame * 0x200;
    D_801C488A = effect->unk14 + 0x400;
    RotMatrix(rotation, &localMatrix);
    ScaleMatrix(&localMatrix, &D_801C4868);
    localMatrix.t[0] = (s32)effect->Pos.vx;
    localMatrix.t[1] = (s32)effect->Pos.vy;
    localMatrix.t[2] = (s32)effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &localMatrix, &drawMatrix);
    SetRotMatrix(&drawMatrix);
    SetTransMatrix(&drawMatrix);
    SetFarColor(0, 0, 0);
    D_801DC8D0 = func_800D29D4(&D_801C4878, g_cDb->unk70, 0xC, D_801DC8D0);
    func_801B04D0(&effect->Pos, rotation, 0);
    if (D_80062D98 == 0) {
        effect->Pos.vx += effect->Center.vx;
        effect->Pos.vy += effect->Center.vy;
        effect->Pos.vz += effect->Center.vz;
        effect->Center.vy += 0x14;
        animationFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animationFrame;
        if (animationFrame == 0x14) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0A30(void) {
    s32 unused[8]; // 32 unused bytes in the original stack frame
    MATRIX matrix;
    MATRIX drawMatrix;
    SVECTOR rotation;
    SVECTOR pos;
    SVECTOR offset;
    s32 flag[5]; // Only the first word is used; the original frame reserves 20 bytes.
    ScopeData* effect;
    s16 yaw;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleGetPartPosition(effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[6], &pos);
    rotation.vx =
        g_BattleModels[effect->CallbackArg].boneTransforms[g_BattleModels[effect->CallbackArg].boneIndices[6]].rot.vx;
    rotation.vy =
        g_BattleModels[effect->CallbackArg].boneTransforms[g_BattleModels[effect->CallbackArg].boneIndices[6]].rot.vy;
    rotation.vz =
        g_BattleModels[effect->CallbackArg].boneTransforms[g_BattleModels[effect->CallbackArg].boneIndices[6]].rot.vz;
    yaw = g_BattleModels[effect->CallbackArg].rootRot.vy;
    RotMatrix(&rotation, &matrix);
    RotMatrixY(yaw, &matrix);
    matrix.t[0] = pos.vx;
    matrix.t[1] = pos.vy;
    matrix.t[2] = pos.vz;
    offset.vx = 20;
    offset.vy = -50;
    offset.vz = -30;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &pos, flag);
    rotation.vx -= 600;
    rotation.vz -= 400;
    RotMatrix(&rotation, &matrix);
    RotMatrixY(yaw, &matrix);
    ScaleMatrix(&matrix, &D_801C4890);
    matrix.t[0] = pos.vx;
    matrix.t[1] = pos.vy;
    matrix.t[2] = pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &drawMatrix);
    SetRotMatrix(&drawMatrix);
    SetTransMatrix(&drawMatrix);
    SetFarColor(0, 0, 0);
    D_801DC8D0 = func_800D29D4(&D_801C48A0, g_cDb->unk70, 12, D_801DC8D0);
    if (effect->AnimationFrame >= 25) {
        func_801B04D0(&pos, &rotation, yaw);
    }
    if (D_80062D98 == 0) {
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 53) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0DB4(void) {
    MATRIX rotationMatrix;
    MATRIX matrix;
    SVECTOR rotation;
    s32 flag;
    ScopeData* effect;
    s16 brightness;
    s16 i;
    CVECTOR* color;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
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
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x800;
    RotMatrixYXZ(&rotation, &rotationMatrix);
    MulMatrix(&matrix, &rotationMatrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    D_801C48B8 = effect->FrameIndex;
    if (brightness == 8) {
        D_801C48B4.cd = 0x2C;
    } else {
        D_801C48B4.cd = 0x2E;
    }
    color = &D_801C48B4;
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

void func_801B0FD0(void) {
    MATRIX matrix;
    MATRIX viewMatrix;
    SVECTOR rotation;
    s32 unused[6]; // 24 bytes of frame that the function never uses
    VECTOR scale;
    ScopeData* effect;
    s16* frameSlot;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = effect->AnimationFrame;
    rotation.vz = 0;
    rotation.vx = 0;
    rotation.vy = angle << 5;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = (effect->AnimationFrame * 0xC8) + 0x400;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    frameSlot = D_801C48CA;
    *frameSlot = effect->AnimationFrame * 0x78;
    D_801DC8D0 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801DC8D0);
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
        if (effect->AnimationFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B111C(void) {
    ScopeData* effect;
    ScopeData* newEffect;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 17) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A30)];
            newEffect->CallbackArg = effect->CallbackArg;
        }
        if (effect->AnimationFrame == 42) {
            func_800BBA84(0x116, effect->CallbackArg, 0x40);
        }
        if (effect->AnimationFrame == 70) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0898)];
            BattleGetPartPosition(
                effect->CallbackArg, g_BattleModels[effect->CallbackArg].boneIndices[9], &newEffect->Pos);
            newEffect->unk14 = ratan2(effect->Center.vx - newEffect->Pos.vx, effect->Center.vz - newEffect->Pos.vz);
            newEffect->Center.vx = (effect->Center.vx - newEffect->Pos.vx) / 20;
            newEffect->Center.vy = -200;
            newEffect->Center.vz = (effect->Center.vz - newEffect->Pos.vz) / 20;
        }
        if (effect->AnimationFrame == 110) {
            for (i = 0; i < 10; i++) {
                if ((D_801DC8D4 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        if (effect->AnimationFrame == 90) {
            newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0FD0)];
            newEffect->Pos.vx = effect->Center.vx;
            newEffect->Pos.vy = 0;
            newEffect->Pos.vz = effect->Center.vz;
            for (i = 0; i < 20; i++) {
                newEffect = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DB4)];
                newEffect->Pos.vx = effect->Center.vx;
                newEffect->Pos.vz = effect->Center.vz;
                newEffect->Pos.vy = 0;
                func_801B01D4(-300, 50, &newEffect->Center);
                newEffect->FrameIndex = rand() % 3;
            }
            func_800BBA84(250, -1, 0x40);
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 120) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B111C(void);
extern u_long D_801B1484[];

void func_801B13F8(s32 targetMask, s32 callbackArg) {
    ScopeData* effect;

    BattleEffectRegister(func_801B0464);
    D_801DC8D4 = (s16)targetMask;
    BattleSetLoadTimToVram(D_801B1484, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B111C)];
    BattleEntityGetCenter(targetMask, &effect->Center);
    effect->CallbackArg = (s16)callbackArg;
}
