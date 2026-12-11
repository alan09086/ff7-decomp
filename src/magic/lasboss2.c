//! PSYQ=3.3 CC1=2.6.3

#include "common.h"

#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u32* Data;
    /* 0x10 */ s16 Command;
} LasbossQueueEvent;

extern u8 D_800F8380;
extern s16 D_801CD6EC;
extern u16 D_801CD6F0[4];
extern s16 D_801E5EEC[10];
extern s8 D_800F5B70;
extern s8 D_800F5B71;
extern s8 D_800F5B72;
extern s8 D_800FAFDC;
extern u8 D_80151918[];
extern u32 D_801B19FC;
extern s32 D_801E5F00;

void func_800C610C(void);
void BattleFixedPointRampUpdateInit(s32 arg0, s32 arg1);

extern SVECTOR D_801CD5D8;
extern SpriteRenderDesc D_801CD5CC;
extern SpriteAnim* D_801CD5E0[];
extern MATRIX D_801CD6F8;
extern MATRIX D_801CD6CC;
extern SVECTOR D_801CD69C;
extern SpriteRenderDesc D_801CD690;
extern SVECTOR D_801CD6C4;
extern SpriteRenderDesc D_801CD6B8;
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
typedef struct {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ char pad0A[0xA];
} LasbossSlot;
extern u8 D_801CDEE8[2][0xC000];
extern void* D_801E5EE8;
extern Hari1000Data g_BattleEffectSlots[];

void func_801B1834(s32 targetMask, s32 callbackArg);

static void func_801B0000(s32 targetMask, s32 callbackArg) { func_801B1834(targetMask, callbackArg); }

static void func_801B0020(void) {
    Hari1000Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801E5EE8 = D_801CDEE8[effect->AnimationFrame];
    effect->AnimationFrame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->StartFrame = -1;
    }
}

static MATRIX* func_801B008C(SVECTOR* pos, SVECTOR* rot, s16 scale) {
    VECTOR size;
    RotMatrixYXZ(rot, &D_801CD6F8);
    size.vx = size.vy = size.vz = scale;
    ScaleMatrix(&D_801CD6F8, &size);
    D_801CD6F8.t[0] = pos->vx;
    D_801CD6F8.t[1] = pos->vy;
    D_801CD6F8.t[2] = pos->vz;
    SetRotMatrix(&D_801CD6F8);
    SetTransMatrix(&D_801CD6F8);
    return &D_801CD6F8;
}

void func_801B013C(void) {
    Hari1000Data* effect;
    s16 animFrame;
    u8 rotation;
    u8* base;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD5D8, 0x1000);
    base = (u8*)&D_801CD5CC.color.r;
    rotation = (u8)effect->Rotation * 8;
    D_801CD5CC.color.b = rotation;
    D_801CD5CC.color.g = rotation;
    desc = (SpriteRenderDesc*)(base - 4);
    desc->color.r = rotation;
    desc->frames = D_801CD5E0[effect->Scale];
    D_801E5EE8 = func_800D4D90(desc, (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            effect->Rotation = (u16)effect->Rotation + 1;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0xBE) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801CD5E8;
extern s16 D_801CD5FA;

void func_801B0248(void) {
    Hari1000Data* effect;
    s16* frameSlot;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD5E8, (s16)(effect->AnimationFrame * 0x3E8));
    SetFarColor(0, 0, 0);
    frameSlot = &D_801CD5FA;
    *frameSlot = effect->AnimationFrame * 0x111;
    D_801E5EE8 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801CD600;
extern ModelRenderDesc D_801CD608;

void func_801B0338(void) {
    Hari1000Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD600, (s16)((s32)(rsin(effect->AnimationFrame * 0x22) << 0xE) >> 0x10));
    SetFarColor(0, 0, 0);
    D_801E5EE8 = func_800D29D4(&D_801CD608, (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x3C) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801CD624;
extern SpriteRenderDesc D_801CD618;
extern SpriteAnim* D_801CD62C[];

void func_801B0410(void) {
    Hari1000Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD624, (s16)(0x800 - effect->AnimationFrame * 0x88));
    D_801CD618.frames = D_801CD62C[effect->Scale];
    D_801E5EE8 = func_800D4D90(&D_801CD618, (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0xF) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801CD634;
extern s16 D_801CD646;

void func_801B04F4(void) {
    Hari1000Data* effect;
    s16* frameSlot;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD634, effect->unk18);
    SetFarColor(0, 0, 0);
    frameSlot = &D_801CD646;
    *frameSlot = effect->Rotation * 0x200;
    D_801E5EE8 = func_800D29D4((ModelRenderDesc*)((u8*)frameSlot - 0xA), (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        if ((effect->AnimationFrame >= 8) ||
            (effect->unk18 = (u16)effect->unk18 + 0x80, (effect->AnimationFrame < 8) == 0)) {
            effect->Rotation = (u16)effect->Rotation + 1;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x10) {
            effect->StartFrame = -1;
        }
    }
}

extern SVECTOR D_801CD64C;
extern ModelRenderDesc D_801CD654;

void func_801B05FC(void) {
    Hari1000Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD64C, effect->unk18);
    SetFarColor(0, 0, 0);
    D_801E5EE8 = func_800D29D4(&D_801CD654, (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 8) {
            effect->unk18 += 0x100;
        }
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x1E) {
            effect->StartFrame = -1;
        }
    }
}

s32 func_800C4FC8(s16 arg0, s16 arg1, s16 arg2);
extern s32 D_80163C74;
extern SVECTOR D_801CD664;
extern ModelRenderDesc D_801CD66C;

void func_801B06DC(void) {
    Hari1000Data* effect;
    s16 shade;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD664, effect->unk18);
    SetFarColor(0, 0, 0);
    D_801E5EE8 = func_800D29D4(&D_801CD66C, (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    shade = effect->unk18 / 65;
    D_80163C74 = func_800C4FC8(shade, shade, shade);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            effect->unk18 = (u16)effect->unk18 + 0x400;
        }
        if (effect->AnimationFrame >= 0x20) {
            effect->unk18 = (u16)effect->unk18 - 0x200;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x40) {
            effect->StartFrame = -1;
        }
    }
}

extern s8 D_801CD680;
extern s8 D_801CD681;
extern s8 D_801CD682;
extern s16 D_801CD68C;

void func_801B0824(void) {
    Hari1000Data* effect;
    s16* rotZ;
    u8* colorSlot;
    u8 color;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotZ = &D_801CD68C;
    *rotZ = ((u16)effect->AnimationFrame * (u16)effect->Scale) + ((s16)effect->Scale * 0x300);
    func_801B008C(&effect->Pos, (SVECTOR*)((u8*)rotZ - 4), 0x2000);
    colorSlot = &D_801CD680;
    color = effect->Rotation * 4;
    D_801CD682 = color;
    D_801CD681 = color;
    *colorSlot = color;
    D_801E5EE8 = func_800D4D90((SpriteRenderDesc*)((u8*)colorSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame < 0x10) {
            effect->Rotation = (u16)effect->Rotation + 1;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0xA0) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0948(void) {
    Hari1000Data* effect;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD69C, 0x2000);
    D_801CD690.color.r = D_801CD690.color.g = D_801CD690.color.b = effect->Rotation;
    D_801E5EE8 = func_800D4D90(&D_801CD690, (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x58) {
            effect->Rotation -= 2;
        }
        animFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x78) {
            effect->StartFrame = -1;
        }
    }
}

extern u8 D_801CD6A8;
extern u8 D_801CD6A9;
extern u8 D_801CD6AA;
extern s16 D_801CD6B4;

void func_801B0A34(void) {
    Hari1000Data* effect;
    s16* rotZ;
    u8* colorSlot;
    u8 color;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotZ = &D_801CD6B4;
    *rotZ = -effect->AnimationFrame * 6;
    func_801B008C(&effect->Pos, (SVECTOR*)((u8*)rotZ - 4), 0x3000);
    colorSlot = &D_801CD6A8;
    color = effect->Rotation;
    D_801CD6AA = color;
    D_801CD6A9 = color;
    *colorSlot = color;
    D_801E5EE8 = func_800D4D90((SpriteRenderDesc*)((u8*)colorSlot - 4), (u32**)g_cDb->unk70, 0xC, D_801E5EE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x58) {
            effect->Rotation = (u16)effect->Rotation - 2;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x78) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B0B3C(void) {
    Hari1000Data* effect;
    u8 shade;
    u8* color;
    s16 nextFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    func_801B008C(&effect->Pos, &D_801CD6C4, 0x1800);
    color = &D_801CD6B8.color.r;
    shade = effect->Rotation;
    D_801CD6B8.color.b = shade;
    D_801CD6B8.color.g = shade;
    *color = shade;
    D_801E5EE8 = func_800D4D90(&D_801CD6B8, g_cDb->unk70, 12, D_801E5EE8);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 88) {
            effect->Rotation = (u16)effect->Rotation - 4;
        }
        nextFrame = effect->AnimationFrame + 1;
        effect->AnimationFrame = nextFrame;
        if (nextFrame == 120) {
            effect->StartFrame = -1;
        }
    }
}

s32 rand();
extern LasbossSlot D_801CD718[100];

void func_801B0C28(void) {
    s16 i;
    s32 ret;
    s32 offset;

    i = 0;
    do {
        if (D_801CD718[i].active == 0) {
            rand();
            D_801CD718[i].active = 1;
            D_801CD718[i].unk02 = 0;
            ret = rand();
            D_801CD718[i].unk04 = (ret % 3000) - 1500;
            offset = rand(ret / 3000);
            D_801CD718[i].unk08 = 12000;
            D_801CD718[i].unk06 = (offset % 3000) - 1500;
            return;
        }
        i++;
    } while (i < 100);
}

void func_801B0D8C(void) {
    s32 geomX;
    s32 geomY;
    long p;
    long flag;
    long otz;
    Hari1000Data* effect;
    TILE_1* tile;
    u8 color;
    s16 i;
    s16 age;
    s16 animFrame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    ReadGeomOffset(&geomX, &geomY);
    SetGeomOffset(0xA0, 0x5A);
    SetRotMatrix(&D_801CD6CC);
    SetTransMatrix(&D_801CD6CC);
    for (i = 0; i < 100; i++) {
        if (D_801CD718[i].active == 1) {
            tile = D_801E5EE8;
            otz = RotTransPers((SVECTOR*)&D_801CD718[i].unk04, (long*)&tile->x0, &p, &flag);
            if (otz > 0) {
                SetTile1(tile);
                SetSemiTrans(tile, 1);
                color = (u8)effect->Rotation;
                tile->r0 = tile->g0 = tile->b0 = color;
                AddPrim(&g_cDb->unk70[otz >> 2], tile);
                D_801E5EE8 = tile + 1;
            }
        }
    }
    SetGeomOffset(geomX, geomY);
    if (D_80062D98 == 0) {
        for (i = 0; i < 4; i++) {
            func_801B0C28();
        }
        for (i = 0; i < 100; i++) {
            if (D_801CD718[i].active != 0) {
                D_801CD718[i].unk08 -= 0x190;
                age = ++D_801CD718[i].unk02;
                if (age == 0x1E) {
                    D_801CD718[i].active = 0;
                }
            }
        }
        if (effect->AnimationFrame >= 0x58) {
            effect->Rotation = (u16)effect->Rotation - 4;
        }
        animFrame = (u16)effect->AnimationFrame + 1;
        effect->AnimationFrame = animFrame;
        if (animFrame == 0x78) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B1024(void) {
    s32 unused[12]; // Original stack reservation.
    Hari1000Data* effect;
    Hari1000Data* child;
    LasbossQueueEvent* event;
    u16 animationFrame;
    s16 i;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 10) {
            i = 0;
            D_800F8380 |= 7;
            for (; i < 10; i++) {
                D_801E5EEC[i] = g_BattleModels[i].specialFlags;
                g_BattleModels[i].specialFlags |= 2;
            }
            event = (LasbossQueueEvent*)BattleEventQueuePush(7);
            event->Command = 0x1B;
            event->Data = &D_801B19FC;
        }
        if (effect->AnimationFrame == 10) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B013C)];
            child->Pos.vx = -1600;
            child->Pos.vy = -800;
            child->Pos.vz = 5000;
            child->Scale = 0;
            child->Rotation = 0;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B013C)];
            child->Pos.vx = 320;
            child->Pos.vy = -1150;
            child->Pos.vz = 5000;
            child->Scale = 1;
            child->Rotation = 0;
        }
        if (effect->AnimationFrame == 40) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0248)];
            child->Pos.vx = 0;
            child->Pos.vy = -300;
            child->Pos.vz = 4800;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0338)];
            child->Pos.vx = 0;
            child->Pos.vy = -300;
            child->Pos.vz = 4800;
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0824)];
                child->Pos.vx = 0;
                child->Pos.vy = -300;
                child->Pos.vz = 4800;
                child->Scale = -(i * 4 + 8);
                child->Rotation = 0;
            }
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x28F;
            AkaoExec();
        }
        if ((u32)((u16)effect->AnimationFrame - 80) < 60 && !(effect->AnimationFrame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0410)];
            child->Pos.vx = rand() % 400 - 200;
            child->Pos.vy = rand() % 400 - 500;
            child->Pos.vz = 4800;
            child->Scale = rand() % 2;
        }
        animationFrame = effect->AnimationFrame;
        if ((u32)(animationFrame - 120) < 40 && (s16)((s16)animationFrame % 3) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B04F4)];
            child->Pos.vx = rand() % 800 - 400;
            child->Pos.vy = rand() % 800 - 700;
            child->Pos.vz = 4800;
            child->Rotation = 0;
            child->unk18 = 0;
        }
        if ((u32)((u16)effect->AnimationFrame - 168) < 8 && !(effect->AnimationFrame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B05FC)];
            child->Pos.vx = D_801CD6F0[D_801CD6EC++] - 600;
            child->Pos.vy = rand() % 800 - 700;
            child->Pos.vz = 4800;
            child->unk18 = 0;
        }
        if (effect->AnimationFrame == 180) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B06DC)];
            child->Pos.vy = -300;
            child->Pos.vz = 4800;
            child->Pos.vx = 0;
            child->unk18 = 0;
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x182;
            AkaoExec();
        }
        if (effect->AnimationFrame == 196) {
            func_800C610C();
            BattleSetLoadTimToVram(&D_801B19FC, 0, 0, 0);
        }
        if (effect->AnimationFrame == 200) {
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0948)];
            child->Pos.vx = 0;
            child->Pos.vy = -300;
            child->Pos.vz = 5000;
            child->Rotation = 64;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0A34)];
            child->Pos.vx = 0;
            child->Pos.vy = -300;
            child->Pos.vz = 5000;
            child->Rotation = 64;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0B3C)];
            child->Pos.vx = 50;
            child->Pos.vy = -400;
            child->Pos.vz = 4800;
            child->Rotation = 128;
            child = &g_BattleEffectSlots[BattleEffectRegister(func_801B0D8C)];
            child->Rotation = 128;
        }
        if (effect->AnimationFrame == 245) {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x145;
            AkaoExec();
        }
        if (effect->AnimationFrame == 320) {
            i = 0;
            D_800F8380 &= 0xF8;
            for (; i < 10; i++) {
                g_BattleModels[i].specialFlags = D_801E5EEC[i];
                g_BattleModels[i].animControlFlags |= 4;
            }
            BattleFixedPointRampUpdateInit(0, 16);
        }
        if (effect->AnimationFrame == 330) {
            for (i = 0; i < 10; i++) {
                if ((D_801E5F00 >> i) & 1) {
                    func_800D5774(i);
                }
            }
        }
        frame = effect->AnimationFrame + 1;
        effect->AnimationFrame = frame;
        if (frame == 350) {
            D_800FAFDC = 0;
            effect->StartFrame = -1;
        }
    }
}

void func_801B1834(s32 targetMask, s32 callbackArg) {
    Hari1000Data* slot;
    s16 i;

    BattleEffectRegister(func_801B0020);
    D_801E5F00 = targetMask;
    BattleSetLoadTimToVram(&D_801B19FC, 0, 0, 0);
    slot = &g_BattleEffectSlots[BattleEffectRegister(func_801B1024)];
    BattleGetPartPosition(callbackArg, (s32)D_80151918[callbackArg * 0xB9C], &slot->Pos);
    BattleEntityGetCenter(targetMask, &slot->Velocity);
    D_800F5B72 = 0;
    D_800F5B71 = 0;
    D_800F5B70 = 0;
    BattleFixedPointRampUpdateInit(0x1000, 0x10);
    i = 0;
    do {
        g_BattleModels[i].animControlFlags |= 2;
        i++;
    } while (i < 10);
    i = 0;
    do {
        D_801CD718[i].active = 0;
        i++;
    } while (i < 100);
    g_AkaoCmd.opcode = 0x29;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0x28C;
    AkaoExec();
    D_800FAFDC = 1;
}
