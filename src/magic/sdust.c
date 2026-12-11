//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include <psxsdk/inline_c.h>
#include "magic.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ s16 Scale;
    /* 0x0E */ union {
        s16 TargetIndex;       // ring / sprite / attach effects
        s16 FadeOutStartFrame; // screen-fade effect only
    } u;
    /* 0x10 */ u16 BillboardScale; // the depth bias is the same value >> 4, negated
    /* 0x12 */ s16 unk12;
    /* 0x14 */ char pad14[6];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ char pad1C[4];
} Lv5DeathData; // size:0x20

typedef struct {
    /* 0x00 */ s16 Active;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ SVECTOR Pos;
    /* 0x0C */ SVECTOR Velocity;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 Scale;
} SdustParticle; // size:0x18

typedef struct {
    char pad00[8];
    s32 Depth;
    s32 unk0C;
    SVECTOR Points[24];
    SVECTOR Origin;
    SVECTOR Offset;
    s32 Screen[25];
} SdustLineContext;

typedef struct {
    u8 pad00[0xD0];
    SVECTOR Rotation;
    u8 padD8[0x88];
    MATRIX Matrix;
    VECTOR Scale;
} SdustScratch;

extern SpriteRenderDesc D_801B95D4;
extern SpriteRenderDesc D_801B95E0;
extern SpriteRenderDesc D_801B95EC;
extern s32 D_801B91B0[256];
extern u16 D_800D3546;

extern SdustParticle D_801E1604[180];
extern SdustParticle D_801E26E4[120];
extern SdustParticle D_801E3224[120];
extern SdustParticle D_801E3D64[30];
extern s32 D_801E4034;
extern CVECTOR D_800F5B70;
extern u8 D_800F8380;
extern u8 D_801517F0[0x4E];
void func_801B0DCC(void);
void func_801B1ADC(void);
void func_801B276C(void);
void func_801B05BC(void);

void func_801B2F04(void);

extern Lv5DeathData g_BattleEffectSlots[];
extern u_long D_801B35D8[];
extern s32 D_801E1600;
void func_801B3418(void);

extern EffectModel D_801B7428;
extern EffectModel D_801B7A00;
extern s32 D_801B72D8;
extern VECTOR D_801B91A0;
extern void* D_801E15F8;
extern char D_801B95F8[];
extern char D_801CD5F8[];
extern Lv5DeathData* D_801E15FC;

void func_801B355C(s32 targetMask);
MATRIX* BattleSetMatrixPosition(SVECTOR* pos, s32 depthBias, MATRIX* matrix);

static void func_801B0000(void) {
    D_801E15F8 = g_dbIndex == 0 ? D_801B95F8 : D_801CD5F8;
    if (g_BattleEffectCount < 2) {
        *(s32*)D_801E15FC = -1;
    }
}

EffectModel* func_801B0054(s32 targetMask) {
    func_801B355C(targetMask);
    return &D_801B7A00;
}

extern u16 D_801B95B8;

void func_801B007C(void) {
    Lv5DeathData* effect;
    u16* frameIndex;
    s32 scaleWord;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frameIndex = &D_801B95B8;
    *frameIndex = effect->AnimationFrame;
    scaleWord = effect->BillboardScale << 0x10;
    BattleSetBillboardMatrix(&effect->Pos, scaleWord >> 0x10, -(scaleWord >> 0x14));
    D_801E15F8 = func_800D4D90((SpriteRenderDesc*)((u8*)frameIndex - 8), g_cDb->unk70, 12, D_801E15F8);
    if (effect->AnimationFrame >= 3) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->AnimationFrame++;
    }
}

s32 rand();

void func_801B0148(void) {
    Lv5DeathData* particle;
    Lv5DeathData* effect;
    s32 scale;
    s32 range;
    s32 angle;
    s32 i;
    s32 size;
    s32 rnd;

    if (D_80062D98 == 0) {
        size = 0xC80;
        effect = &g_BattleEffectSlots[g_BattleEffectCursor];
        scale = (s16)effect->BillboardScale;
        i = 0;
        range = scale * 2;
        do {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B007C)];
            particle->Pos.vx = ((u16)effect->Pos.vx + (rand() % range)) - scale;
            particle->Pos.vy = ((u16)effect->Pos.vy + (rand() % range)) - scale;
            particle->Pos.vz = ((u16)effect->Pos.vz + (rand() % range)) - scale;
            rnd = rand();
            angle = rnd;
            if (angle < 0) {
                rnd = angle + 0xFFF;
            }
            i += 1;
            particle->BillboardScale = (u16)((s32)(size * ((angle - ((rnd >> 0xC) << 0xC)) + 0x800)) >> 0xC);
        } while (i < 4);
        if (effect->AnimationFrame >= 4) {
            effect->StartFrame = -1;
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0318(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    VECTOR velocity;
    ModelRenderDesc* desc;
    Lv5DeathData* effect;

    rotation.vx = 0;
    rotation.vy = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation.vz = effect->Scale;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = 0x200;
    ApplyMatrixLV(&matrix, &D_801B91A0, &velocity);
    scale.vx = scale.vy = scale.vz = (s16)effect->BillboardScale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B72D8;
    desc->flags = 0x80;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    D_801E15F8 = func_800D29D4(desc, (u32**)&g_cDb->unk70[0xFFE], 0, D_801E15F8);
    if (effect->AnimationFrame >= 0x14) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->Pos.vx += (effect->unk12 * velocity.vx) >> 12;
        effect->Pos.vy += (effect->unk12 * velocity.vy) >> 12;
        effect->unk12 += effect->unk12 >> 4;
        effect->AnimationFrame++;
    }
}

void func_801B04C4(SVECTOR* pos, s32 firstHalf, s32 rgb) {
    POLY_FT4* prim;
    u32 address;
    u32* orderingTable;
    u32 tag;

    prim = D_801E15F8;
    prim->x0 = prim->x2 = pos->vx;
    prim->y1 = prim->y0 = pos->vy;
    prim->x1 = prim->x3 = prim->x0 + 0x20;
    prim->y2 = prim->y3 = prim->y0 + 0x20;
    if (firstHalf != 0) {
        *(u32*)&prim->u0 = 0x78C80000;
        *(u32*)&prim->u1 = 0x2D001F;
        *(u32*)&prim->u2 = 0x1F00;
        *(u32*)&prim->u3 = 0x1F;
    } else {
        *(u32*)&prim->u0 = 0x78C80020;
        *(u32*)&prim->u1 = 0x2D003F;
        *(u32*)&prim->u2 = 0x1F20;
        *(u32*)&prim->u3 = 0x3F;
    }
    *(u32*)&prim->r0 = rgb | 0x2C000000;
    setlen(prim, 9);
#ifdef PLATFORM_PSYZ
    // the PS1 links 24-bit addresses by hand; a PSY-Z tag is a pointer
    addPrim(&g_cDb->unk70[0xFFF], prim);
    prim++;
    D_801E15F8 = prim;
#else
    orderingTable = &g_cDb->unk70[0xFFF];
    *(u32*)prim = (*(u32*)prim & 0xFF000000) | (*orderingTable & 0xFFFFFF);
    address = (u32)prim & 0xFFFFFF;
    tag = *orderingTable;
    prim++;
    D_801E15F8 = prim;
    *orderingTable = (tag & 0xFF000000) | address;
#endif
}

void func_801B05BC(void) {
    Lv5DeathData* effect;
    s32 intensity;
    s32 value;
    s32 i;
    s32 id;
    s32 rnd;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame < 8) {
        intensity = effect->AnimationFrame * 0x10;
    } else if (effect->AnimationFrame < 0x39) {
        intensity = 0x80;
    } else {
        intensity = 0x80 - ((effect->AnimationFrame - 0x39) * 0x10);
    }
    value = (intensity << 0x10) | (intensity << 8) | intensity;
    for (i = 0; i < 0x1E; i++) {
        if (D_801E3D64[i].Active != 0) {
            func_801B04C4(&D_801E3D64[i].Pos, D_801E3D64[i].AnimationFrame, value);
        }
    }
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 0x41) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame == 0) {
            for (i = 0; i < 0x18; i++) {
                for (value = 0; value < 0x1E; value++) {
                    if (D_801E3D64[value].Active == 0) {
                        break;
                    }
                }
                if (value >= 0x1E) {
                    break;
                }
                D_801E3D64[value].Active = 1;
                id = (D_801E4034 + 1) & 0xFF;
                D_801E4034 = id;
                D_801E3D64[value].AnimationFrame = id;
                rnd = rand();
                D_801E3D64[value].Pos.vx = rnd % 300;
                D_801E3D64[value].Pos.vy = rand() % 150;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B0818(void) {
    s16 rotation[3];
    MATRIX matrix;
    VECTOR scale;
    Lv5DeathData* effect;
    ModelRenderDesc* desc;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    rotation[0] = 0;
    rotation[1] = 0;
    rotation[2] = 0;
    RotMatrix((SVECTOR*)rotation, &matrix);
    matrix.t[0] = effect->Pos.vx;
    matrix.t[1] = effect->Pos.vy;
    matrix.t[2] = effect->Pos.vz;
    scale.vx = scale.vy = scale.vz = (s16)effect->BillboardScale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = (ModelRenderDesc*)0x1F800000;
    desc->model = &D_801B7428;
    desc->flags = 0x88;
    desc->uvOffset = 0;
    desc->color = 0;
    desc->tpage = 0;
    desc->clut = 0;
    frame = effect->AnimationFrame;
    if (frame >= 4) {
        desc->color = (frame - 4) << 9;
    }
    SetFarColor(0, 0, 0);
    D_801E15F8 = func_800D29D4(desc, g_cDb->unk70, 0xC, D_801E15F8);
    if (effect->AnimationFrame >= 0xC) {
        effect->StartFrame = -1;
    }
    if (D_80062D98 == 0) {
        effect->BillboardScale += effect->unk12;
        effect->AnimationFrame++;
    }
}

void func_801B09AC(SdustLineContext* context, SVECTOR* position, s32 count, s32 brightness) {
    s32 i;
    s32 point;
    s32 offset;
    u32 color;
    LINE_G2* line;

    gte_SetRotMatrix(&g_BattleWorldView.m);
    gte_SetTransMatrix(&g_BattleWorldView.m);
    context->Origin = *position;
    context->Points[0] = context->Origin;
    point = 1;
    for (i = 0; i < count; i++) {
        D_801E4034 = (D_801E4034 + 1) & 0xFF;
        offset = D_801B91B0[D_801E4034] % 200 - 100;
        context->Offset.vx = offset + (offset > 0 ? 70 : -70);
        D_801E4034 = (D_801E4034 + 1) & 0xFF;
        offset = D_801B91B0[D_801E4034] % 200 - 100;
        context->Offset.vy = offset + (offset > 0 ? 70 : -70);
        D_801E4034 = (D_801E4034 + 1) & 0xFF;
        offset = D_801B91B0[D_801E4034] % 200 - 100;
        context->Offset.vz = offset + (offset > 0 ? 70 : -70);
        gte_ldv0(&context->Points[point - 1]);
        gte_rtps();
        context->Points[point].vx = (u16)context->Origin.vx + (u16)context->Offset.vx;
        context->Points[point].vy = (u16)context->Origin.vy + (u16)context->Offset.vy;
        context->Points[point].vz = (u16)context->Origin.vz + (u16)context->Offset.vz;
        gte_stsxy(&context->Screen[point - 1]);
        point++;
        gte_ldv0(&context->Points[point - 1]);
        gte_rtps();
        context->Points[point].vx = (u16)context->Origin.vx - (u16)context->Offset.vx;
        context->Points[point].vy = (u16)context->Origin.vy - (u16)context->Offset.vy;
        context->Points[point].vz = (u16)context->Origin.vz - (u16)context->Offset.vz;
        gte_stsxy(&context->Screen[point - 1]);
        point++;
    }
    gte_ldv0(&context->Points[point - 1]);
    gte_rtps();
    gte_stsxy(&context->Screen[point - 1]);
    line = D_801E15F8;
    color = ((brightness & 0xFF) << 16) | ((brightness & 0xFF) << 8) | (brightness & 0xFF) | 0x52000000;
    for (point = 1; point <= count * 2; point++) {
        *(s32*)&line->x0 = context->Screen[0];
        *(s32*)&line->x1 = context->Screen[point];
        *(u32*)&line->r0 = color;
        *(s32*)&line->r1 = 0;
        setlen(line, 4);
        addPrim(&g_cDb->unk70[context->Depth], line);
        D_800D3546++;
        line++;
    }
    D_801E15F8 = line;
}

extern SpriteRenderDesc D_801B95BC;

void func_801B0DCC(void) {
    s32 unused[1];
    Lv5DeathData* effect;
    s32 particleIndex;
    u8* frame;
    CVECTOR* color;
    SVECTOR* position;
    s32 spawnCount;
    s32 spawned;
    s32 index;
    s32 angle;
    s32 radius;
    s32 scale;
    s32 frameScale;
    s16 velocityY;
    s32 scaleWord;
    SdustLineContext* context;

    context = (SdustLineContext*)0x1F800000;
    color = &D_801B95BC.color;
    frame = (u8*)&D_801E1604[0].AnimationFrame;
    particleIndex = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        if (D_801E1604[particleIndex].Active != 0) {
            position = &D_801E1604[particleIndex].Pos;
            color->r = color->g = color->b = -0x80 - (*(u8*)frame * 4);
            scaleWord = D_801E1604[particleIndex].Scale << 16;
            context->Depth = BattleSetBillboardMatrix(position, scaleWord >> 16, -(scaleWord >> 19))->t[2] >> 4;
            D_801E15F8 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801E15F8);
            func_801B09AC(context, position, D_801E1604[particleIndex].unk14, color->r);
            if (D_80062D98 == 0) {
                D_801E1604[particleIndex].Pos.vx =
                    (u16)D_801E1604[particleIndex].Pos.vx + (u16)D_801E1604[particleIndex].Velocity.vx;
                D_801E1604[particleIndex].Pos.vy =
                    (u16)D_801E1604[particleIndex].Pos.vy + (u16)D_801E1604[particleIndex].Velocity.vy;
                D_801E1604[particleIndex].Pos.vz =
                    (u16)D_801E1604[particleIndex].Pos.vz + (u16)D_801E1604[particleIndex].Velocity.vz;
                velocityY = (u16)D_801E1604[particleIndex].Velocity.vy + (u16)D_801E1604[particleIndex].Velocity.pad;
                D_801E1604[particleIndex].Velocity.vy = velocityY;
                if (velocityY < 0) {
                    D_801E1604[particleIndex].Velocity.vy = 0;
                } else {
                    D_801E1604[particleIndex].Velocity.pad = (u16)D_801E1604[particleIndex].Velocity.pad - 1;
                }
                if (D_801E1604[particleIndex].Pos.vy > 0 || D_801E1604[particleIndex].AnimationFrame >= 31) {
                    D_801E1604[particleIndex].Active = 0;
                }
                D_801E1604[particleIndex].AnimationFrame = *(u16*)frame + 1;
            }
        }
        frame += sizeof(SdustParticle);
        particleIndex++;
    } while ((s32)frame < (s32)&D_801E26E4[0].AnimationFrame);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 55) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 25) {
            spawnCount = 8 - (effect->AnimationFrame >> 1);
            if (spawnCount < 4) {
                spawnCount = 4;
            }
            scale = 0xF33;
            for (spawned = 0; spawned < spawnCount; spawned++) {
                for (index = 0; index < 180; index++) {
                    if (!D_801E1604[index].Active) {
                        break;
                    }
                }
                if (index >= 180) {
                    break;
                }
                D_801E1604[index].Active = 1;
                D_801E1604[index].AnimationFrame = 0;
                angle = rand() % 4096;
                radius = rand() % 180 + 80;
                D_801E1604[index].Pos.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                D_801E1604[index].Pos.vy = (u16)effect->Pos.vy;
                D_801E1604[index].Pos.vz = (u16)effect->Pos.vz + ((rsin(angle) * radius) >> 12);
                radius = rand() % 80 + 50;
                D_801E1604[index].Velocity.vx = (rcos(angle) * radius) >> 12;
                D_801E1604[index].Velocity.vy = rand() % 110 + 220;
                D_801E1604[index].Velocity.vz = (rsin(angle) * radius) >> 12;
                D_801E1604[index].Velocity.pad = -(rand() % 4 + 4);
                D_801E1604[index].unk14 = rand() % 5 + 3;
                angle = rand() % 4096 - (frameScale = effect->AnimationFrame * 20 - 2560);
                D_801E1604[index].Scale = (scale * angle) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

extern SpriteRenderDesc D_801B95C8;

void func_801B1424(void) {
    SdustScratch* scratch = (SdustScratch*)0x1F800000;
    CVECTOR* color = &D_801B95C8.color;
    MATRIX* matrix = (MATRIX*)0x1F800160;
    Lv5DeathData* effect;
    s16* frame;
    s32 index;
    s32 created;
    s32 count;
    s32 angle;
    s32 radius;
    s32 zVelocity;
    s32 scaleFactor;

    frame = &D_801E26E4[0].AnimationFrame;
    index = 0;
    scratch->Rotation.vx = 0;
    scratch->Rotation.vy = 0;
    scratch->Rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        if (D_801E26E4[index].Active != 0) {
            if (*frame >= 16) {
                color->r = color->g = color->b = 0x80 - (((u8)*frame - 16) * 8);
            } else {
                color->r = color->g = color->b = 0x80;
            }
            scratch->Rotation.vz = D_801E26E4[index].Velocity.pad;
            RotMatrix(&scratch->Rotation, matrix);
            scratch->Scale.vx = scratch->Scale.vy = scratch->Scale.vz = (s16)D_801E26E4[index].Scale;
            ScaleMatrix(matrix, &scratch->Scale);
            BattleSetMatrixPosition(&D_801E26E4[index].Pos, -((s16)D_801E26E4[index].Scale >> 3), matrix);
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            D_801E15F8 = func_800D4D90(&D_801B95C8, g_cDb->unk70, 12, D_801E15F8);
            if (D_80062D98 == 0) {
                D_801E26E4[index].Pos.vx += D_801E26E4[index].Velocity.vx;
                D_801E26E4[index].Pos.vy += D_801E26E4[index].Velocity.vy;
                D_801E26E4[index].Pos.vz += D_801E26E4[index].Velocity.vz;
                D_801E26E4[index].Velocity.pad += D_801E26E4[index].unk14;
                if (D_801E26E4[index].Pos.vy > 0 || D_801E26E4[index].AnimationFrame >= 31) {
                    D_801E26E4[index].Active = 0;
                }
                D_801E26E4[index].AnimationFrame = (u16)*frame + 1;
            }
        }
        frame = (s16*)((u8*)frame + sizeof(SdustParticle));
        index++;
    } while ((s32)frame < (s32)&D_801E3224[0].AnimationFrame);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 55) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 25) {
            count = 6 - (effect->AnimationFrame >> 1);
            if (count < 3) {
                count = 3;
            }
            scaleFactor = 0x10E0;
            for (created = 0; created < count; created++) {
                for (index = 0; index < 120; index++) {
                    if (D_801E26E4[index].Active == 0) {
                        break;
                    }
                }
                if (index >= 120) {
                    break;
                }
                D_801E26E4[index].Active = 1;
                D_801E26E4[index].AnimationFrame = 0;
                angle = rand() % 4096;
                radius = rand() % 180 + 80;
                D_801E26E4[index].Pos.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                D_801E26E4[index].Pos.vy = (u16)effect->Pos.vy + radius;
                D_801E26E4[index].Pos.vz = (u16)effect->Pos.vz + ((rsin(angle) * radius) >> 12);
                radius = rand() % 110 + 90;
                D_801E26E4[index].Velocity.vx = (rcos(angle) * radius) >> 12;
                D_801E26E4[index].Velocity.vy = rand() % 170 + 130;
                zVelocity = rsin(angle) * radius;
                D_801E26E4[index].Velocity.pad = D_801E4034 = (D_801E4034 + 1) & 0xFF;
                D_801E26E4[index].Velocity.vz = zVelocity >> 12;
                D_801E26E4[index].unk14 = rand() % 220 + 150;
                if (D_801E26E4[index].Velocity.pad & 1) {
                    D_801E26E4[index].unk14 = -D_801E26E4[index].unk14;
                }
                {
                    s32 randomValue = rand();
                    s32 frameScale;
                    randomValue %= 5120;
                    frameScale = (effect->AnimationFrame << 2) - 2048;
                    angle = randomValue - frameScale;
                }
                D_801E26E4[index].Scale = (scaleFactor * angle) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B1ADC(void) {
    SdustScratch* scratch;
    MATRIX* matrix;
    CVECTOR* color;
    Lv5DeathData* effect;
    s16* frame;
    s32 i;
    s32 count;
    s32 spawned;
    s32 angle;
    s32 radius;
    s32 size;
    s16 rotationStep;
    u16 effectFrame;

    scratch = (SdustScratch*)0x1F800000;
    color = &D_801B95D4.color;
    matrix = (MATRIX*)0x1F800160;
    frame = &D_801E26E4[0].AnimationFrame;
    i = 0;
    scratch->Rotation.vx = 0;
    scratch->Rotation.vy = 0;
    scratch->Rotation.vz = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        if (D_801E26E4[i].Active != 0) {
            if (*frame >= 16) {
                color->r = color->g = color->b = 0x80 - ((u8)*frame - 16) * 8;
            } else {
                color->r = color->g = color->b = 0x80;
            }
            scratch->Rotation.vz = (u16)D_801E26E4[i].Pos.pad;
            RotMatrix(&scratch->Rotation, matrix);
            scratch->Scale.vx = scratch->Scale.vy = scratch->Scale.vz = (s16)D_801E26E4[i].Scale;
            ScaleMatrix(matrix, &scratch->Scale);
            BattleSetMatrixPosition(&D_801E26E4[i].Pos, -((s16)D_801E26E4[i].Scale >> 3), matrix);
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            D_801E15F8 = func_800D4D90(&D_801B95D4, g_cDb->unk70, 12, D_801E15F8);
            if (D_80062D98 == 0) {
                D_801E26E4[i].Pos.vx = (u16)D_801E26E4[i].Pos.vx + (u16)D_801E26E4[i].Velocity.vx;
                D_801E26E4[i].Pos.vy = (u16)D_801E26E4[i].Pos.vy + (u16)D_801E26E4[i].Velocity.vy;
                D_801E26E4[i].Pos.vz = (u16)D_801E26E4[i].Pos.vz + (u16)D_801E26E4[i].Velocity.vz;
                D_801E26E4[i].Velocity.vy = (u16)D_801E26E4[i].Velocity.vy + (u16)D_801E26E4[i].Velocity.pad;
                D_801E26E4[i].Pos.pad = (u16)D_801E26E4[i].Pos.pad + (u16)D_801E26E4[i].unk14;
                if (D_801E26E4[i].Velocity.vy < 0) {
                    D_801E26E4[i].Velocity.vy = 0;
                } else {
                    D_801E26E4[i].Velocity.pad = (u16)D_801E26E4[i].Velocity.pad - 1;
                }
                if (D_801E26E4[i].Pos.vy > 0 || D_801E26E4[i].AnimationFrame >= 31) {
                    D_801E26E4[i].Active = 0;
                }
                D_801E26E4[i].AnimationFrame = (u16)*frame + 1;
            }
        }
        frame += sizeof(SdustParticle) / sizeof(s16);
        i++;
    } while ((s32)frame < (s32)&D_801E3224[0].AnimationFrame);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 55) {
            effect->StartFrame = -1;
        }
        effectFrame = effect->AnimationFrame;
        if ((s16)effectFrame < 25) {
            count = 6 - ((s16)effectFrame >> 1);
            if (count < 3) {
                count = 3;
            }
            size = 4320;
            for (spawned = 0; spawned < count; spawned++) {
                for (i = 0; i < 120; i++) {
                    if (D_801E26E4[i].Active == 0) {
                        break;
                    }
                }
                if (i >= 120) {
                    break;
                }
                D_801E26E4[i].Active = 1;
                D_801E26E4[i].AnimationFrame = 0;
                angle = rand() % 4096;
                radius = rand() % 180 + 80;
                D_801E26E4[i].Pos.vx = (u16)effect->Pos.vx + ((rcos(angle) * radius) >> 12);
                D_801E26E4[i].Pos.vy = (u16)effect->Pos.vy + radius;
                D_801E26E4[i].Pos.vz = (u16)effect->Pos.vz + ((rsin(angle) * radius) >> 12);
                D_801E26E4[i].Pos.pad = D_801E4034 = (D_801E4034 + 1) & 0xFF;
                radius = rand() % 85 + 50;
                D_801E26E4[i].Velocity.vx = (rcos(angle) * radius) >> 12;
                D_801E26E4[i].Velocity.vy = rand() % 130 + 200;
                D_801E26E4[i].Velocity.vz = (rsin(angle) * radius) >> 12;
                D_801E26E4[i].Velocity.pad = -(rand() % 4 + 4);
                rotationStep = rand() % 220 + 150;
                D_801E26E4[i].unk14 = rotationStep;
                if (D_801E26E4[i].Pos.pad & 1) {
                    D_801E26E4[i].unk14 = -rotationStep;
                }
                {
                    s32 randomValue = rand();
                    s32 frameScale;
                    randomValue %= 5120;
                    frameScale = (effect->AnimationFrame << 2) - 2048;
                    angle = randomValue - frameScale;
                }
                D_801E26E4[i].Scale = (size * angle) >> 12;
            }
        }
        effect->AnimationFrame = (u16)effect->AnimationFrame + 1;
    }
}

void func_801B2250(void) {
    CVECTOR* color;
    s16* frame;
    Lv5DeathData* effect;
    s32 particleIndex;
    s32 i;
    s32 count;
    s32 slot;
    s32 randomValue;
    s32 radius;
    s32 scale;
    s32 scaleWord;

    color = &D_801B95E0.color;
    frame = &D_801E3224[0].AnimationFrame;
    particleIndex = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        if (D_801E3224[particleIndex].Active) {
            color->r = color->g = color->b = 128 - (*(u8*)frame << 2);
            scaleWord = D_801E3224[particleIndex].Scale << 16;
            BattleSetBillboardMatrix(&D_801E3224[particleIndex].Pos, scaleWord >> 16, -(scaleWord >> 19));
            D_801E15F8 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801E15F8);
            if (D_80062D98 == 0) {
                D_801E3224[particleIndex].Pos.vx =
                    (u16)D_801E3224[particleIndex].Pos.vx + (u16)D_801E3224[particleIndex].Velocity.vx;
                D_801E3224[particleIndex].Pos.vy =
                    (u16)D_801E3224[particleIndex].Pos.vy + (u16)D_801E3224[particleIndex].Velocity.vy;
                D_801E3224[particleIndex].Pos.vz =
                    (u16)D_801E3224[particleIndex].Pos.vz + (u16)D_801E3224[particleIndex].Velocity.vz;
                if (D_801E3224[particleIndex].Pos.vy > 0 || *frame >= 31) {
                    D_801E3224[particleIndex].Active = 0;
                }
                D_801E3224[particleIndex].AnimationFrame = (u16)*frame + 1;
            }
        }
        frame += sizeof(SdustParticle) / sizeof(s16);
        particleIndex++;
    } while ((s32)frame < (s32)&D_801E3D64[0].AnimationFrame);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 55) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 25) {
            count = 6 - (effect->AnimationFrame >> 1);
            if (count < 3) {
                count = 3;
            }
            scale = 5120;
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < 120; slot++) {
                    if (!D_801E3224[slot].Active) {
                        break;
                    }
                }
                if (slot >= 120) {
                    break;
                }
                D_801E3224[slot].Active = 1;
                D_801E3224[slot].AnimationFrame = 0;
                randomValue = rand() % 4096;
                radius = rand() % 180 + 80;
                D_801E3224[slot].Pos.vx = (u16)effect->Pos.vx + ((rcos(randomValue) * radius) >> 12);
                D_801E3224[slot].Pos.vy = (u16)effect->Pos.vy + radius;
                D_801E3224[slot].Pos.vz = (u16)effect->Pos.vz + ((rsin(randomValue) * radius) >> 12);
                radius = rand() % 110 + 90;
                D_801E3224[slot].Velocity.vx = (rcos(randomValue) * radius) >> 12;
                D_801E3224[slot].Velocity.vy = rand() % 180 + 120;
                D_801E3224[slot].Velocity.vz = (rsin(randomValue) * radius) >> 12;
                randomValue = rand() % 4608 + 2560;
                D_801E3224[slot].Scale = (scale * randomValue) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B276C(void) {
    CVECTOR* color;
    u8* frame;
    Lv5DeathData* effect;
    s32 particleIndex;
    s32 i;
    s32 count;
    s32 slot;
    s32 randomValue;
    s32 radius;
    s32 scale;
    s32 scaleWord;
    s16 velocity;

    color = &D_801B95EC.color;
    frame = (u8*)&D_801E3224[0].AnimationFrame;
    particleIndex = 0;
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    do {
        if (D_801E3224[particleIndex].Active) {
            color->r = color->g = color->b = -128 - (*(u8*)frame << 2);
            scaleWord = D_801E3224[particleIndex].Scale << 16;
            BattleSetBillboardMatrix(&D_801E3224[particleIndex].Pos, scaleWord >> 16, -(scaleWord >> 19));
            D_801E15F8 = func_800D4D90((SpriteRenderDesc*)((u8*)color - 4), g_cDb->unk70, 12, D_801E15F8);
            if (D_80062D98 == 0) {
                D_801E3224[particleIndex].Pos.vx =
                    (u16)D_801E3224[particleIndex].Pos.vx + (u16)D_801E3224[particleIndex].Velocity.vx;
                D_801E3224[particleIndex].Pos.vy =
                    (u16)D_801E3224[particleIndex].Pos.vy + (u16)D_801E3224[particleIndex].Velocity.vy;
                D_801E3224[particleIndex].Pos.vz =
                    (u16)D_801E3224[particleIndex].Pos.vz + (u16)D_801E3224[particleIndex].Velocity.vz;
                velocity = (u16)D_801E3224[particleIndex].Velocity.vy + (u16)D_801E3224[particleIndex].Velocity.pad;
                D_801E3224[particleIndex].Velocity.vy = velocity;
                if (velocity < 0) {
                    D_801E3224[particleIndex].Velocity.vy = 0;
                } else {
                    D_801E3224[particleIndex].Velocity.pad = (u16)D_801E3224[particleIndex].Velocity.pad - 1;
                }
                if (D_801E3224[particleIndex].Pos.vy > 0 || D_801E3224[particleIndex].AnimationFrame >= 31) {
                    D_801E3224[particleIndex].Active = 0;
                }
                D_801E3224[particleIndex].AnimationFrame = *(u16*)frame + 1;
            }
        }
        frame += sizeof(SdustParticle);
        particleIndex++;
    } while ((s32)frame < (s32)&D_801E3D64[0].AnimationFrame);
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame >= 55) {
            effect->StartFrame = -1;
        }
        if (effect->AnimationFrame < 25) {
            count = 6 - (effect->AnimationFrame >> 1);
            if (count < 3) {
                count = 3;
            }
            scale = 5120;
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < 120; slot++) {
                    if (!D_801E3224[slot].Active) {
                        break;
                    }
                }
                if (slot >= 120) {
                    break;
                }
                D_801E3224[slot].Active = 1;
                D_801E3224[slot].AnimationFrame = 0;
                randomValue = rand() % 4096;
                radius = rand() % 180 + 80;
                D_801E3224[slot].Pos.vx = (u16)effect->Pos.vx + ((rcos(randomValue) * radius) >> 12);
                D_801E3224[slot].Pos.vy = (u16)effect->Pos.vy + radius;
                D_801E3224[slot].Pos.vz = (u16)effect->Pos.vz + ((rsin(randomValue) * radius) >> 12);
                radius = rand() % 90 + 50;
                D_801E3224[slot].Velocity.vx = (rcos(randomValue) * radius) >> 12;
                D_801E3224[slot].Velocity.vy = rand() % 130 + 200;
                D_801E3224[slot].Velocity.vz = (rsin(randomValue) * radius) >> 12;
                D_801E3224[slot].Velocity.pad = -(rand() % 4 + 4);
                randomValue = rand() % 4096 + 2048;
                D_801E3224[slot].Scale = (scale * randomValue) >> 12;
            }
        }
        effect->AnimationFrame++;
    }
}

void func_801B2D3C(s32 colorStep, s32 startY, s32 stepY) {
    POLY_G4* quad;
    s32 leftPosition;
    s32 rightPosition;
    s32 positionStep;
    s32 row;
    s32 color;

    quad = D_801E15F8;
    color = 0;
    leftPosition = startY << 16;
    rightPosition = leftPosition + 0x13F;
    positionStep = stepY << 16;
    for (row = 0; row < 70; row++) {
        *(s32*)&quad->x0 = leftPosition;
        leftPosition += positionStep;
        *(s32*)&quad->x1 = rightPosition;
        rightPosition += positionStep;
        if ((u32)(leftPosition & 0xFFFF0000) > 0xAA0000U) {
            color += colorStep;
        } else {
            *(s32*)&quad->r0 = *(s32*)&quad->r1 = color;
            color += colorStep;
            *(s32*)&quad->x2 = leftPosition;
            *(s32*)&quad->x3 = rightPosition;
            if (color > 0xE0E0E0) {
                color = 0xE0E0E0;
            }
            *(s32*)&quad->r2 = *(s32*)&quad->r3 = color;
            setPolyG4(quad);
            addPrim(&g_cDb->unk70[0xFFF], quad);
            quad++;
        }
    }
    D_801E15F8 = quad;
}

void func_801B2E38(s32 intensity) {
    POLY_G4* quad;
    u32 color;
    s32 leftPosition;
    s32 rightPosition;
    s32 i;
    s32 positionStep;

    quad = D_801E15F8;
    leftPosition = 0;
    rightPosition = 0x13F;
    positionStep = 0x40000;
    color = (intensity << 16) | (intensity << 8) | intensity;
    for (i = 0; i < 42; i++) {
        *(s32*)&quad->x0 = leftPosition;
        leftPosition += positionStep;
        *(s32*)&quad->x1 = rightPosition;
        rightPosition += positionStep;
        *(s32*)&quad->x2 = leftPosition;
        *(s32*)&quad->x3 = rightPosition;
        *(u32*)&quad->r0 = *(u32*)&quad->r1 = *(u32*)&quad->r2 = *(u32*)&quad->r3 = color;
        setPolyG4(quad);
        addPrim(&g_cDb->unk70[0xFFF], quad);
        quad++;
    }
    D_801E15F8 = quad;
}

void func_801B2F04(void) {
    Lv5DeathData* effect;
    Lv5DeathData* particle;
    s16* event;
    s32 radius;
    s32 range;
    s32 target;
    s32 frame;
    s16* fade = &D_800F5B74;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 31) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0DCC)];
            particle->Pos = effect->Pos;
            BattleAkaoCommand(0x29, BattlePositionToStereoPan(&effect->Pos), 0x265);
        }
        if (effect->AnimationFrame == 31) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B1ADC)];
            particle->Pos = effect->Pos;
        }
        if (effect->AnimationFrame == 31) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B276C)];
            particle->Pos = effect->Pos;
        }
        if (effect->AnimationFrame == 8) {
            g_BattleEffectSlots[BattleEffectRegister(func_801B05BC)].Pos = effect->Pos;
        }
        if (effect->AnimationFrame == 54) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0318)];
            particle->Pos.vx = 170;
            particle->Pos.vy = -80;
            particle->Scale = -1234;
            particle->BillboardScale = 655;
            particle->unk12 = 16;
        }
        frame = (u16)effect->AnimationFrame;
        if ((u32)(frame - 40) < 21 && (frame & 1)) {
            radius = (s16)effect->BillboardScale;
            range = radius * 2;
            particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0818)];
            particle->Pos.vx = (u16)effect->Pos.vx + rand() % range - radius;
            particle->Pos.vy = 0;
            particle->Pos.vz = (u16)effect->Pos.vz + rand() % range - radius;
            target = rand() % 2560 + 2048;
            radius = 4468;
            particle->BillboardScale = 0;
            particle->unk12 = ((target * radius) >> 12) / 6;
        }
        if (effect->AnimationFrame < 8) {
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            radius = effect->AnimationFrame << 9;
        } else if (effect->AnimationFrame >= 72) {
            D_800F8380 &= ~7;
            radius = 4096 - ((effect->AnimationFrame - 72) << 9);
        } else {
            radius = 4096;
            D_800F8380 |= 7;
        }
        if (effect->AnimationFrame >= 38 && ((u16)effect->AnimationFrame % 4 == 0)) {
            target = D_801517F0[effect->unk1A];
            if (target != 255) {
                event = BattleEventQueuePush(10);
                event[0] = target;
                event[8] = effect->unk1A;
                effect->unk1A++;
                particle = &g_BattleEffectSlots[BattleEffectRegister(func_801B0148)];
                BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &particle->Pos);
                particle->BillboardScale = g_BattleModels[target].collisionRadius;
            }
        }
        if (effect->AnimationFrame >= 80) {
            radius = 0;
            D_800F5B70.r = D_800F5B70.g = D_800F5B70.b = 0;
            effect->StartFrame = -1;
            BattleAkaoCommand(0x28, BattlePositionToStereoPan(&effect->Pos), 0);
        }
        *fade = radius;
        effect->AnimationFrame++;
    }
}

void func_801B3418(void) {
    Lv5DeathData* effect;
    s32 offset;
    s32 slot;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    effect->StartFrame = -1;
    effect = &g_BattleEffectSlots[BattleEffectRegister(func_801B2F04)];
    BattleEntityGetCenter(D_801E1600, &effect->Pos);
    effect->Pos.vy = -0x10E0;
    effect->BillboardScale = 0x900;
    effect->unk1A = 0;
    for (offset = sizeof(D_801E1604) - sizeof(SdustParticle); offset >= 0; offset -= sizeof(SdustParticle)) {
        ((SdustParticle*)((u8*)D_801E1604 + offset))->Active = 0;
    }
    for (slot = sizeof(D_801E26E4) - sizeof(SdustParticle); slot >= 0; slot -= sizeof(SdustParticle)) {
        ((SdustParticle*)((u8*)D_801E26E4 + slot))->Active = 0;
    }
    for (slot = sizeof(D_801E3224) - sizeof(SdustParticle); slot >= 0; slot -= sizeof(SdustParticle)) {
        ((SdustParticle*)((u8*)D_801E3224 + slot))->Active = 0;
    }
    for (slot = sizeof(D_801E3D64) - sizeof(SdustParticle); slot >= 0; slot -= sizeof(SdustParticle)) {
        ((SdustParticle*)((u8*)D_801E3D64 + slot))->Active = 0;
    }
    D_801E4034 = rand() % 0x100;
    BattleAkaoCommand(0x28, BattlePositionToStereoPan(&effect->Pos), 0x128);
}

void func_801B355C(s32 targetMask) {
    D_801E15FC = &g_BattleEffectSlots[BattleEffectRegister(func_801B0000)];
    BattleSetLoadTimToVram(D_801B35D8, 0, 0, 0);
    BattleEffectRegister(func_801B3418);
    D_801E1600 = targetMask;
}
