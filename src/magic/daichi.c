//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic.h"
#include "magic_private.h"
#include "../battle/battle.h"

typedef struct {
    /* 0x00 */ s16 Head;
    /* 0x02 */ s16 Count;
    /* 0x04 */ SVECTOR Pos[21];
} DaichiRing; // size:0xAC

typedef struct {
    SVECTOR Vertex[4];
    s32 Depth;
    s32 Perspective;
    s32 Flag;
    u32 Color;
} DaichiProjection;

extern DaichiProjection* D_801B7784;

typedef struct {
    u8 bytes[8];
} Block;

extern DaichiRing D_801D7794[];
extern s32 D_801B6D08;
extern s32 D_801B778C;
extern SVECTOR* D_801B7788;
void func_801B03DC(void);

typedef struct {
    /* 0x00 */ s16 TargetIndex;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ char pad04[4];
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ char pad10[0x10];
} DaichiAttachData; // size:0x20

typedef struct {
    /* 0x00 */ s16 StartFrame;
    /* 0x02 */ s16 AnimationFrame;
    /* 0x04 */ DaichiRing* Model;
    /* 0x08 */ SVECTOR Pos;
    /* 0x10 */ SVECTOR Rot;
    /* 0x18 */ u16 FaceIndex; // 0..3, straight into descriptor mirror bits 0x1 and 0x2
    /* 0x1A */ char pad1A[6];
} BarrierData; // size:0x20

extern u_long daichi_texture_tim[];
extern void* D_801D7790;
extern u8 D_801B7790[2][MAGIC_PAGE_SIZE];
extern BarrierData g_BattleEffectSlots[];
extern EffectModel D_801B6D0C;
extern u8 D_801B6C14[];
extern u16 D_801B7780[2];

void func_801B0858(void);
static void func_801B0B28(s32 targetMask, s32 callbackArg);

EffectModel* func_801B0000(s32 targetMask, s32 callbackArg) {
    func_801B0B28(targetMask, callbackArg);
    return &D_801B6D0C;
}

static void func_801B0028(void) {
    BarrierData* effect;
    SpriteRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->Pos, 0x1000, 0);
    D_801B7780[0] = effect->AnimationFrame;
    desc = (SpriteRenderDesc*)((u8*)D_801B7780 - 8);
    D_801D7790 = func_800D4D90(desc, g_cDb->unk70, 12, D_801D7790);
    if (D_80062D98 == 0) {
        if (++effect->AnimationFrame >= D_801B6C14[0]) {
            effect->StartFrame = -1;
        }
    }
}

void func_801B00E8(DaichiRing* ring, s32 intensity) {
    POLY_FT4* poly;
    s32 i;
    s32 index;
    s32 next;
    s32 count;
    s32 color;
    u32 colorWord;
    s32 high;

    color = intensity;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    color = (color << 7) >> 12;
    high = color << 16;
    colorWord = (color << 8) | 0x2E000000;
    D_801B7784->Color = high | colorWord | color;
    count = ring->Count - 21;
    index = (ring->Head - count - 1) % 21;
    poly = D_801D7790;
    for (i = 0; i < ring->Count; i++) {
        D_801B7784->Vertex[0].vx = ring->Pos[index].vx;
        D_801B7784->Vertex[0].vy = ring->Pos[index].vy - 100;
        D_801B7784->Vertex[0].vz = ring->Pos[index].vz;
        D_801B7784->Vertex[1].vx = ring->Pos[index].vx;
        D_801B7784->Vertex[1].vy = ring->Pos[index].vy + 100;
        D_801B7784->Vertex[1].vz = ring->Pos[index].vz;
        next = (index + 1) % 21;
        D_801B7784->Vertex[2].vx = ring->Pos[next].vx;
        D_801B7784->Vertex[2].vy = ring->Pos[next].vy - 100;
        D_801B7784->Vertex[2].vz = ring->Pos[next].vz;
        D_801B7784->Vertex[3].vx = ring->Pos[next].vx;
        D_801B7784->Vertex[3].vy = ring->Pos[next].vy + 100;
        D_801B7784->Vertex[3].vz = ring->Pos[next].vz;
        D_801B7784->Depth = RotAverage4(&D_801B7784->Vertex[0], &D_801B7784->Vertex[1], &D_801B7784->Vertex[2],
                                        &D_801B7784->Vertex[3], (long*)&poly->x0, (long*)&poly->x1, (long*)&poly->x2,
                                        (long*)&poly->x3, &D_801B7784->Perspective, &D_801B7784->Flag);
        if (!(D_801B7784->Flag & 0x60000)) {
            poly->tag = 0x09000000;
            PSYZ_TAG_WORD(poly, 0x09000000);
            *(u32*)&poly->r0 = D_801B7784->Color;
            if (i == 0) {
                *(u16*)&poly->u0 = 0x3F40;
                *(u16*)&poly->u1 = 0x3F7F;
                *(u16*)&poly->u2 = 0x40;
                *(u16*)&poly->u3 = 0x7F;
            } else if (i == ring->Count - 1) {
                *(u16*)&poly->u0 = 0x40;
                *(u16*)&poly->u1 = 0x7F;
                *(u16*)&poly->u2 = 0x3F40;
                *(u16*)&poly->u3 = 0x3F7F;
            } else {
                *(u16*)&poly->u0 = 0;
                *(u16*)&poly->u1 = 0x3F;
                *(u16*)&poly->u2 = 0x3F00;
                *(u16*)&poly->u3 = 0x3F3F;
            }
            poly->clut = 0x7848;
            poly->tpage = 0x2D;
            AddPrim(&g_cDb->unk70[D_801B7784->Depth >> 2], poly);
            poly++;
        }
        index = next;
    }
    D_801D7790 = poly;
}

void func_801B03DC(void) {
    BarrierData* effect;
    BarrierData* spawn;
    s32 i;
    s32 height;
    s32 scale;
    s32 progress;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->AnimationFrame == 0) {
        effect->Model->Pos[0].vx = (effect->Rot.vx * rcos(effect->Rot.vz)) >> 12;
        effect->Model->Pos[0].vy = 0;
        effect->Model->Pos[0].vz = (-effect->Rot.vx * rsin(effect->Rot.vz)) >> 12;
        effect->Model->Count = 0;
        effect->Model->Head = 1;
    }
    if (D_80062D98 == 0) {
        for (i = 0; i < 2; i++) {
            effect->Rot.vz += 128000 / effect->Rot.vx;
            frame = effect->AnimationFrame;
            if (frame < 30) {
                progress = (frame << 12) / 30;
                effect->Rot.vx += effect->Rot.vy;
                if (effect->Model->Count < 20) {
                    effect->Model->Count++;
                }
                height = 0;
                scale = progress;
            } else if ((frame -= 30) < 60) {
                progress = (frame << 12) / 60;
                height = -(progress * 2000) >> 12;
                if (frame >= 41 && effect->Model->Count > 0) {
                    effect->Model->Count--;
                }
                scale = (effect->Model->Count << 12) / 20;
            } else {
                effect->StartFrame = -1;
                return;
            }
            effect->Model->Pos[effect->Model->Head].vx = D_801B7788->vx =
                effect->Pos.vx + ((effect->Rot.vx * rcos(effect->Rot.vz)) >> 12);
            effect->Model->Pos[effect->Model->Head].vy = D_801B7788->vy = height;
            effect->Model->Pos[effect->Model->Head].vz = D_801B7788->vz =
                effect->Pos.vz - ((effect->Rot.vx * rsin(effect->Rot.vz)) >> 12);
            effect->Model->Head = (effect->Model->Head + 1) % 21;
            effect->AnimationFrame++;
        }
        for (i = 0; i < 1; i++) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B0028)];
            spawn->Pos.vx = (s16)(D_801B7788->vx - 300) + rand() % 600;
            spawn->Pos.vy = (s16)(D_801B7788->vy - 300) + rand() % 600;
            spawn->Pos.vz = (s16)(D_801B7788->vz - 300) + rand() % 600;
        }
    }
    func_801B00E8(effect->Model, scale);
}

void func_801B0858(void) {
    BarrierData* effect;
    s16 frame;
    s32 index;
    BarrierData* spawn;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (D_80062D98 == 0) {
        if (effect->AnimationFrame == 0) {
            spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B03DC)];
            *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
            spawn->Rot.vx = 0xBB8;
            spawn->Rot.vy = -0x53;
            spawn->Model = &D_801D7794[D_801B6D08++];
            spawn->Rot.vz = (s16)D_801B778C;
            if (effect->AnimationFrame == 0) {
                spawn = &g_BattleEffectSlots[BattleEffectRegister(func_801B03DC)];
                *(Block*)&spawn->Pos = *(Block*)&effect->Pos;
                index = D_801B6D08;
                spawn->Rot.vx = -0xBB8;
                spawn->Rot.vy = 0x53;
                D_801B6D08 = index + 1;
                spawn->Model = &D_801D7794[index];
                spawn->Rot.vz = (s16)D_801B778C;
                D_801B778C = D_801B778C ^ 0x800;
            }
        }
        frame = effect->AnimationFrame;
        if (frame == 0xF) {
            func_800D5774((u32)effect->StartFrame);
            if (effect->AnimationFrame == frame) {
                effect->StartFrame = -1;
            }
        }
        effect->AnimationFrame = effect->AnimationFrame + 1;
    }
}

static void func_801B0A48(s32 target, s32 callbackArg) {
    DaichiAttachData* effect;

    effect = (DaichiAttachData*)&g_BattleEffectSlots[BattleEffectRegister(func_801B0858)];
    effect->TargetIndex = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->Pos);
}

static void func_801B0AC8(void) {
    BarrierData* barrier;

    barrier = &g_BattleEffectSlots[g_BattleEffectCursor];
    D_801D7790 = D_801B7790[barrier->AnimationFrame];
    barrier->AnimationFrame ^= 1;

    if (g_BattleEffectCount < 2) {
        barrier->StartFrame = -1;
    }
}

static void func_801B0B28(s32 targetMask, s32 callbackArg) {
    char pad[8];

    BattleSetLoadTimToVram(daichi_texture_tim, 0, 0, 0);
    BattleEffectRegister(func_801B0AC8);
    MagicAnimationRegister(targetMask, callbackArg, 0, func_801B0A48);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), 0x1DB);
}
