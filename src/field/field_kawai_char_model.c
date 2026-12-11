//! PSYQ=3.3 CC1=2.6.3
#include <game.h>
#include <libetc.h>
#include <psxsdk/inline_c.h>
#define INLINE_O_WORK_ONLY // the fixed GTE work-register block only
#include <psxsdk/inline_o.h>
#include "field_private.h"

#ifdef PLATFORM_PSYZ
#define KAWAI_LOAD_COLOR_OFFSETS(r, g, b) (Psyz_GteDataWrite(25, r), Psyz_GteDataWrite(26, g), Psyz_GteDataWrite(27, b))
#define KAWAI_STORE_RGB0(dst) (*(u32*)(dst) = Psyz_GteDataRead(20))
#define KAWAI_STORE_RGB1(dst) (*(u32*)(dst) = Psyz_GteDataRead(21))
#else
#define KAWAI_LOAD_COLOR_OFFSETS(r, g, b)                                                                              \
    __asm__ volatile("mtc2 %0, $25;"                                                                                   \
                     "mtc2 %1, $26;"                                                                                   \
                     "mtc2 %2, $27"                                                                                    \
                     :                                                                                                 \
                     : "r"(r), "r"(g), "r"(b))
#define KAWAI_STORE_RGB0(dst) __asm__ volatile("swc2 $20, 0(%0)" : : "r"(dst) : "memory")
#define KAWAI_STORE_RGB1(dst) __asm__ volatile("swc2 $21, 0(%0)" : : "r"(dst) : "memory")
#endif

#ifdef PLATFORM_PSYZ
#define KAWAI_SET_BACK_COLOR(r, g, b) SetBackColor(r, g, b)
#else
// The SDK form of gte_SetBackColor: it shifts each value left by 4 before the load.
#define KAWAI_SET_BACK_COLOR(r, g, b)                                                                                  \
    __asm__ volatile(                                                                                                  \
        "sll $12, %0, 4;"                                                                                              \
        "sll $13, %1, 4;"                                                                                              \
        "sll $14, %2, 4;"                                                                                              \
        "ctc2 $12, $13;"                                                                                               \
        "ctc2 $13, $14;"                                                                                               \
        "ctc2 $14, $15"                                                                                                \
        :                                                                                                              \
        : "r"(r), "r"(g), "r"(b)                                                                                       \
        : "$12", "$13", "$14")
#endif

#ifdef PLATFORM_PSYZ
#define KAWAI_LOAD_TRANSLATION(x, y, z) (Psyz_GteCtrlWrite(5, x), Psyz_GteCtrlWrite(6, y), Psyz_GteCtrlWrite(7, z))
#else
#define KAWAI_LOAD_TRANSLATION(x, y, z)                                                                                \
    __asm__ volatile("ctc2 %0, $5;"                                                                                    \
                     "ctc2 %1, $6;"                                                                                    \
                     "ctc2 %2, $7"                                                                                     \
                     :                                                                                                 \
                     : "r"(x), "r"(y), "r"(z))
#endif

// The native primitive tag has two words; the PS1 tag has one.
#ifdef PLATFORM_PSYZ
#include <stddef.h>
#define KAWAI_PACKET_COLOR_OFFSET offsetof(POLY_F3, r0)
#else
#define KAWAI_PACKET_COLOR_OFFSET sizeof(u_long)
#endif

#ifdef NON_MATCHINGS
#define KAWAI_LOAD_IR_COLOR(c)                                                                                         \
    do {                                                                                                               \
        gte_ldIR1((c) & 0xFF);                                                                                         \
        gte_ldIR2(((c) >> 8) & 0xFF);                                                                                  \
        gte_ldIR3(((c) >> 16) & 0xFF);                                                                                 \
    } while (0)
#endif

typedef struct {
    u8 modelCount;
    u8 unused;
    u8 modelParams[15][2];
} FieldKawaiState; // size:0x20

// The colour parameters that the handlers pass on, then sixteen shared effect
// slots; each handler interprets each 60-byte slot differently.
typedef struct {
    /* 0x00 */ u8 params[32];
    /* 0x20 */ u32 slots[16][15];
} FieldKawaiWork; // size:0x3E0

// Per-model state of KawaiFadeModelColor, kept in a slot of g_FieldKawaiParams.
typedef struct {
    /* 0x00 */ s16 color[3];
    /* 0x06 */ s16 target[3];
    /* 0x0C */ s16 step[3];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 done;
} FieldKawaiFade;

typedef struct {
    /* 0x00 */ u8 ambient[3];
    /* 0x03 */ u8 lightColors[3][3];
    /* 0x0C */ s16 lightMatrix[3][3];
} FieldKawaiLighting; // size:0x1E

typedef struct {
    /* 0x00 */ s16 r;
    /* 0x02 */ s16 g;
    /* 0x04 */ s16 b;
    /* 0x06 */ s16 level;
    /* 0x08 */ s16 targetR;
    /* 0x0A */ s16 targetG;
    /* 0x0C */ s16 targetB;
    /* 0x0E */ s16 targetLevel;
    /* 0x10 */ s16 stepR;
    /* 0x12 */ s16 stepG;
    /* 0x14 */ s16 stepB;
    /* 0x16 */ s16 stepLevel;
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 finished;
} FieldKawaiColorFadeBelowLvl; // size:0x1A

// The gradient of KawaiDirectionalColorGradient, kept in a slot of g_FieldKawaiParams.
typedef struct {
    /* 0x00 */ s16 values[8];
    /* 0x10 */ u8 flags;
} FieldKawaiGradient;

// The active gradient, copied to the scratchpad; KawaiGradientColor reads it there.
#define KAWAI_GRADIENT_FLAGS (*(u32*)getScratchAddr(251))
#define KAWAI_GRADIENT_VALUES ((s16*)getScratchAddr(252))

// One per-bone slot for the waterline effect: a pair of blending textured quads plus the
// per-bone vector and scale used to displace them.
typedef struct {
    /* 0x00 */ POLY_FT4 poly[2];
    /* 0x50 */ s16 unk50;       // x, loaded into the GTE as the per-bone vertex
    /* 0x52 */ s16 unk52;       // y
    /* 0x54 */ s16 unk54;       // z
    /* 0x56 */ u16 unk56;       // never read or written by this module
    /* 0x58 */ s16 effectScale; // abs() divisor, negated bone length
    /* 0x5A */ u16 flags;       // bitmask
} FieldSplashEntry;             // size:0x5C

// Thirty slots of scratch per model, pointed at by D_800E0200.
#define FIELD_SPLASH_SLOTS 30

typedef struct {
    /* 0x00 */ s16 level;
    /* 0x02 */ s16 r;
    /* 0x04 */ s16 g;
    /* 0x06 */ s16 b;
    /* 0x08 */ s16 frame;
    /* 0x0A */ s16 tick;
    /* 0x0C */ u8 flags;
} FieldKawaiSplash; // size:0xE

typedef s32 (*FieldKawaiHandler)(FieldModelEntry* model, u8* params);

s32 KawaiSetModelTransparency(FieldModelEntry* model, u8* params);
s32 KawaiSetColorToModelPkts(FieldModelEntry* model, u8* params);
void KawaiSetColorToPartPkts(FieldModelPart* part, s16 r, s16 g, s16 b);
s32 KawaiSetCustomLightToModelPkts(FieldModelEntry* model, u8* params);
s32 KawaiSetColorToPktsBelowLvl(FieldModelEntry* model, u8* params);
void KawaiSetColorToPartPktsBelowLvl(FieldModelPart* part, s16 r, s16 g, s16 b);
s32 KawaiSetLightingToModelPkts(FieldModelEntry* model, u8* params);
void KawaiSetLightingToPartPkts(FieldModelPart* part, SVECTOR* light);
void KawaiLightingApplyToPolyColor(FieldModelPart* part, s32 force);
s32 KawaiFadeModelColor(FieldModelEntry* model, u8* params);
s32 KawaiSetCustomLighting(FieldModelEntry* model, u8* params);
s32 KawaiColorFadeBelowLvl(FieldModelEntry* model, u8* params);
s32 KawaiSetSplashToPktsBelowLvl(FieldModelEntry* model, u8* params);
void KawaiInitSplashPkts(FieldModelEntry* model, s32 slot);
s32 KawaiSetPartAttribute(FieldModelEntry* model, u8* params);
s32 KawaiDirectionalColorGradient(FieldModelEntry* model, u8* params);
void KawaiGradientColor(FieldModelPart* part);
s32 KawaiApplyBoneTransform(FieldModelEntry* model, u8* params);
s32 KawaiAnimatedPointLight(FieldModelEntry* model, u8* params);
void FieldModelAddToRender(FieldModelPart* part);

extern s8 D_8009A048[16];

// The animated light of KawaiAnimatedPointLight, kept in a slot of g_FieldKawaiParams.
typedef struct {
    /* 0x00 */ s16 angle;
    /* 0x02 */ s16 timer;
    /* 0x04 */ s16 phase;
    /* 0x06 */ s16 speed;
    /* 0x08 */ s16 color[3];
    /* 0x0E */ s16 duration;
    /* 0x10 */ s16 intensity;
    /* 0x12 */ s16 shiftX;
    /* 0x14 */ s16 shiftY;
    /* 0x16 */ s16 shiftZ;
    /* 0x18 */ s16 zShift;
    /* 0x1A */ s16 zOffset;
} FieldKawaiPointLight;

// A halfword parameter from two bytes, low byte first.
#define KAWAI_PARAM16(p, i) ((s16)((((p)[(i) + 1] << 8) & 0xFF00) | (p)[(i)]))

// g_FieldKawaiState lies just before g_FieldKawaiParams, and KawaiExecute
// reaches it from there. The native build cannot rely on that layout.
#ifdef PLATFORM_PSYZ
#define KAWAI_STATE_BEFORE(params) (&g_FieldKawaiState)
#else
#define KAWAI_STATE_BEFORE(params) ((FieldKawaiState*)(params) - 1)
#endif

FieldKawaiHandler g_FieldKawaiHandlerTable[14] = {
    KawaiLoadEyesMouthTexToVram, KawaiSetModelTransparency,    KawaiSetColorToModelPkts, KawaiSetCustomLightToModelPkts,
    KawaiSetColorToPktsBelowLvl, KawaiSetLightingToModelPkts,  KawaiFadeModelColor,      KawaiSetCustomLighting,
    KawaiColorFadeBelowLvl,      KawaiSetSplashToPktsBelowLvl, KawaiSetPartAttribute,    KawaiDirectionalColorGradient,
    KawaiApplyBoneTransform,     KawaiAnimatedPointLight,
};

u8 g_FieldPrimitiveBufferIndex = 0;
u8 D_800DF115 = 12;
u8 D_800DF116 = 14;
u8 D_800DF117 = 0;

FieldRenderData* D_800DF118 = NULL;
FieldKawaiHandler* g_FieldKawaiHandlers = g_FieldKawaiHandlerTable;

s16 D_800DF120[256][2] = {
    {0, 4096},      {100, 4094},    {200, 4091},    {301, 4084},    {401, 4076},    {501, 4065},    {601, 4051},
    {700, 4035},    {799, 4017},    {897, 3996},    {995, 3973},    {1092, 3947},   {1189, 3919},   {1284, 3889},
    {1379, 3856},   {1474, 3821},   {1567, 3784},   {1659, 3744},   {1751, 3702},   {1841, 3658},   {1930, 3612},
    {2018, 3563},   {2105, 3513},   {2191, 3460},   {2275, 3405},   {2358, 3348},   {2439, 3289},   {2519, 3229},
    {2598, 3166},   {2675, 3101},   {2750, 3034},   {2824, 2966},   {2896, 2896},   {2966, 2824},   {3034, 2750},
    {3101, 2675},   {3166, 2598},   {3229, 2519},   {3289, 2439},   {3348, 2358},   {3405, 2275},   {3460, 2191},
    {3513, 2105},   {3563, 2018},   {3612, 1930},   {3658, 1841},   {3702, 1751},   {3744, 1659},   {3784, 1567},
    {3821, 1474},   {3856, 1379},   {3889, 1284},   {3919, 1189},   {3947, 1092},   {3973, 995},    {3996, 897},
    {4017, 799},    {4035, 700},    {4051, 601},    {4065, 501},    {4076, 401},    {4084, 301},    {4091, 200},
    {4094, 100},    {4096, 0},      {4094, -100},   {4091, -200},   {4084, -301},   {4076, -401},   {4065, -501},
    {4051, -601},   {4035, -700},   {4017, -799},   {3996, -897},   {3973, -995},   {3947, -1092},  {3919, -1189},
    {3889, -1284},  {3856, -1379},  {3821, -1474},  {3784, -1567},  {3744, -1659},  {3702, -1751},  {3658, -1841},
    {3612, -1930},  {3563, -2018},  {3513, -2105},  {3460, -2191},  {3405, -2275},  {3348, -2358},  {3289, -2439},
    {3229, -2519},  {3166, -2598},  {3101, -2675},  {3034, -2750},  {2966, -2824},  {2896, -2896},  {2824, -2966},
    {2750, -3034},  {2675, -3101},  {2598, -3166},  {2519, -3229},  {2439, -3289},  {2358, -3348},  {2275, -3405},
    {2191, -3460},  {2105, -3513},  {2018, -3563},  {1930, -3612},  {1841, -3658},  {1751, -3702},  {1659, -3744},
    {1567, -3784},  {1474, -3821},  {1379, -3856},  {1284, -3889},  {1189, -3919},  {1092, -3947},  {995, -3973},
    {897, -3996},   {799, -4017},   {700, -4035},   {601, -4051},   {501, -4065},   {401, -4076},   {301, -4084},
    {200, -4091},   {100, -4094},   {0, -4096},     {-100, -4094},  {-200, -4091},  {-301, -4084},  {-401, -4076},
    {-501, -4065},  {-601, -4051},  {-700, -4035},  {-799, -4017},  {-897, -3996},  {-995, -3973},  {-1092, -3947},
    {-1189, -3919}, {-1284, -3889}, {-1379, -3856}, {-1474, -3821}, {-1567, -3784}, {-1659, -3744}, {-1751, -3702},
    {-1841, -3658}, {-1930, -3612}, {-2018, -3563}, {-2105, -3513}, {-2191, -3460}, {-2275, -3405}, {-2358, -3348},
    {-2439, -3289}, {-2519, -3229}, {-2598, -3166}, {-2675, -3101}, {-2750, -3034}, {-2824, -2966}, {-2896, -2896},
    {-2966, -2824}, {-3034, -2750}, {-3101, -2675}, {-3166, -2598}, {-3229, -2519}, {-3289, -2439}, {-3348, -2358},
    {-3405, -2275}, {-3460, -2191}, {-3513, -2105}, {-3563, -2018}, {-3612, -1930}, {-3658, -1841}, {-3702, -1751},
    {-3744, -1659}, {-3784, -1567}, {-3821, -1474}, {-3856, -1379}, {-3889, -1284}, {-3919, -1189}, {-3947, -1092},
    {-3973, -995},  {-3996, -897},  {-4017, -799},  {-4035, -700},  {-4051, -601},  {-4065, -501},  {-4076, -401},
    {-4084, -301},  {-4091, -200},  {-4094, -100},  {-4096, 0},     {-4094, 100},   {-4091, 200},   {-4084, 301},
    {-4076, 401},   {-4065, 501},   {-4051, 601},   {-4035, 700},   {-4017, 799},   {-3996, 897},   {-3973, 995},
    {-3947, 1092},  {-3919, 1189},  {-3889, 1284},  {-3856, 1379},  {-3821, 1474},  {-3784, 1567},  {-3744, 1659},
    {-3702, 1751},  {-3658, 1841},  {-3612, 1930},  {-3563, 2018},  {-3513, 2105},  {-3460, 2191},  {-3405, 2275},
    {-3348, 2358},  {-3289, 2439},  {-3229, 2519},  {-3166, 2598},  {-3101, 2675},  {-3034, 2750},  {-2966, 2824},
    {-2896, 2896},  {-2824, 2966},  {-2750, 3034},  {-2675, 3101},  {-2598, 3166},  {-2519, 3229},  {-2439, 3289},
    {-2358, 3348},  {-2275, 3405},  {-2191, 3460},  {-2105, 3513},  {-2018, 3563},  {-1930, 3612},  {-1841, 3658},
    {-1751, 3702},  {-1659, 3744},  {-1567, 3784},  {-1474, 3821},  {-1379, 3856},  {-1284, 3889},  {-1189, 3919},
    {-1092, 3947},  {-995, 3973},   {-897, 3996},   {-799, 4017},   {-700, 4035},   {-601, 4051},   {-501, 4065},
    {-401, 4076},   {-301, 4084},   {-200, 4091},   {-100, 4094},
};

SVECTOR D_800DF520[240] = {
    {4012, -69, 818, 0},      {4012, -700, 428, 0},     {4012, 700, -428, 0},     {4012, 69, -818, 0},
    {4011, 705, 435, 0},      {4011, -705, -435, 0},    {3853, -1181, -730, 0},   {3853, 1181, 730, 0},
    {3727, 69, -1696, 0},     {3727, -1486, 821, 0},    {3727, -69, 1696, 0},     {3727, 1486, -821, 0},
    {3546, 1181, 1673, 0},    {3546, -1181, -1673, 0},  {3546, -2025, -308, 0},   {3546, 2025, 308, 0},
    {3501, 705, 2005, 0},     {3501, -705, -2005, 0},   {3501, -2108, 265, 0},    {3501, 2108, -265, 0},
    {3498, 1486, -1526, 0},   {3498, 700, -2011, 0},    {3498, -700, 2011, 0},    {3498, -1486, 1526, 0},
    {3050, 2547, 991, 0},     {3050, 2025, 1835, 0},    {3050, -2547, -991, 0},   {3050, -2025, -1835, 0},
    {2994, -2733, 583, 0},    {2994, 700, 2705, 0},     {2994, 2733, -583, 0},    {2994, -700, -2705, 0},
    {2988, -705, 2710, 0},    {2988, 705, -2710, 0},    {2988, -2108, 1843, 0},   {2988, 2108, -1843, 0},
    {2765, 69, 3020, 0},      {2765, -69, -3020, 0},    {2765, -2733, 1288, 0},   {2765, 2733, -1288, 0},
    {2687, -2025, 2334, 0},   {2687, -1181, 2855, 0},   {2687, 1181, -2855, 0},   {2687, 2025, -2334, 0},
    {2676, 2108, 2273, 0},    {2676, 2976, 869, 0},     {2676, -2976, -869, 0},   {2676, -2108, -2273, 0},
    {2532, -3218, -52, 0},    {2532, 3218, 52, 0},      {2532, -1486, -2855, 0},  {2532, 1486, 2855, 0},
    {2079, 2733, 2231, 0},    {2079, 3218, 1446, 0},    {2079, -3218, -1446, 0},  {2079, -2733, -2231, 0},
    {2018, -3218, 1531, 0},   {2018, 69, 3563, 0},      {2018, -69, -3563, 0},    {2018, 3218, -1531, 0},
    {1932, 1486, 3291, 0},    {1932, -1486, -3291, 0},  {1932, 3608, -142, 0},    {1932, -3608, 142, 0},
    {1885, -1181, 3438, 0},   {1885, 1181, -3438, 0},   {1885, -2547, 2594, 0},   {1885, 2547, -2594, 0},
    {1654, 705, -3680, 0},    {1654, -2976, 2276, 0},   {1654, 2976, -2276, 0},   {1654, -705, 3680, 0},
    {1647, -700, -3683, 0},   {1647, -3608, 1020, 0},   {1647, 700, 3683, 0},     {1647, 3608, -1020, 0},
    {1480, -2733, -2667, 0},  {1480, 2733, 2667, 0},    {1480, 3608, 1251, 0},    {1480, -3608, -1251, 0},
    {1389, 2025, -3277, 0},   {1389, -2025, 3277, 0},   {1334, 2108, 3247, 0},    {1334, -2108, -3247, 0},
    {1334, -3848, -433, 0},   {1334, 3848, 433, 0},     {832, 3218, -2392, 0},    {832, -3218, 2392, 0},
    {832, 700, -3948, 0},     {832, -700, 3948, 0},     {829, 2108, -3412, 0},    {829, -2108, 3412, 0},
    {824, 3848, -1135, 0},    {824, -3848, 1135, 0},    {824, 705, 3949, 0},      {824, -705, -3949, 0},
    {802, -4008, -260, 0},    {802, 4008, 260, 0},      {802, 2025, 3468, 0},     {802, -2025, -3468, 0},
    {732, -3608, -1794, 0},   {732, -3218, -2425, 0},   {732, 3608, 1794, 0},     {732, 3218, 2425, 0},
    {496, -4008, 682, 0},     {496, 4008, -682, 0},     {496, 1181, 3890, 0},     {496, -1181, -3890, 0},
    {461, 69, -4069, 0},      {461, -69, 4069, 0},      {461, 3608, -1882, 0},    {461, -3608, 1882, 0},
    {370, 2733, -3028, 0},    {370, 1486, -3798, 0},    {370, -2733, 3028, 0},    {370, -1486, 3798, 0},
    {0, -2976, -2814, 0},     {0, -2547, -3207, 0},     {0, 2547, 3207, 0},       {0, 2976, 2814, 0},
    {0, 3848, 1403, 0},       {0, 4008, 843, 0},        {0, -4008, -843, 0},      {0, -3848, -1403, 0},
    {-370, -1486, 3798, 0},   {-370, 1486, -3798, 0},   {-370, -2733, 3028, 0},   {-370, 2733, -3028, 0},
    {-461, 3608, -1882, 0},   {-461, -3608, 1882, 0},   {-461, -69, 4069, 0},     {-461, 69, -4069, 0},
    {-496, 1181, 3890, 0},    {-496, 4008, -682, 0},    {-496, -4008, 682, 0},    {-496, -1181, -3890, 0},
    {-732, 3218, 2425, 0},    {-732, 3608, 1794, 0},    {-732, -3608, -1794, 0},  {-732, -3218, -2425, 0},
    {-802, -2025, -3468, 0},  {-802, 2025, 3468, 0},    {-802, 4008, 260, 0},     {-802, -4008, -260, 0},
    {-824, 705, 3949, 0},     {-824, -705, -3949, 0},   {-824, 3848, -1135, 0},   {-824, -3848, 1135, 0},
    {-829, -2108, 3412, 0},   {-829, 2108, -3412, 0},   {-832, -700, 3948, 0},    {-832, 700, -3948, 0},
    {-832, -3218, 2392, 0},   {-832, 3218, -2392, 0},   {-1334, 3848, 433, 0},    {-1334, -3848, -433, 0},
    {-1334, 2108, 3247, 0},   {-1334, -2108, -3247, 0}, {-1389, -2025, 3277, 0},  {-1389, 2025, -3277, 0},
    {-1479, 3608, 1251, 0},   {-1480, -3608, -1251, 0}, {-1480, 2733, 2667, 0},   {-1480, -2733, -2667, 0},
    {-1647, -3608, 1020, 0},  {-1647, 3608, -1020, 0},  {-1647, 700, 3683, 0},    {-1647, -700, -3683, 0},
    {-1654, -2976, 2276, 0},  {-1654, 2976, -2276, 0},  {-1654, -705, 3680, 0},   {-1654, 705, -3680, 0},
    {-1885, -2547, 2594, 0},  {-1885, 2547, -2594, 0},  {-1885, -1181, 3438, 0},  {-1885, 1181, -3438, 0},
    {-1932, 3608, -142, 0},   {-1932, -3608, 142, 0},   {-1932, 1486, 3291, 0},   {-1932, -1486, -3291, 0},
    {-2018, -3218, 1531, 0},  {-2018, 3218, -1531, 0},  {-2018, 69, 3563, 0},     {-2018, -69, -3563, 0},
    {-2079, 2733, 2231, 0},   {-2079, -2733, -2231, 0}, {-2079, -3218, -1446, 0}, {-2079, 3218, 1446, 0},
    {-2532, 1486, 2855, 0},   {-2532, -3218, -52, 0},   {-2532, -1486, -2855, 0}, {-2532, 3218, 52, 0},
    {-2676, 2108, 2273, 0},   {-2676, -2108, -2273, 0}, {-2676, -2976, -869, 0},  {-2676, 2976, 869, 0},
    {-2687, -1181, 2855, 0},  {-2687, 2025, -2334, 0},  {-2687, -2025, 2334, 0},  {-2687, 1181, -2855, 0},
    {-2765, 69, 3020, 0},     {-2765, -2733, 1288, 0},  {-2765, 2733, -1288, 0},  {-2765, -69, -3020, 0},
    {-2988, -705, 2710, 0},   {-2988, -2108, 1843, 0},  {-2988, 2108, -1843, 0},  {-2988, 705, -2710, 0},
    {-2994, -2733, 583, 0},   {-2994, 2733, -583, 0},   {-2994, -700, -2705, 0},  {-2994, 700, 2705, 0},
    {-3050, -2025, -1835, 0}, {-3050, 2025, 1835, 0},   {-3050, 2547, 991, 0},    {-3050, -2547, -991, 0},
    {-3498, 700, -2011, 0},   {-3498, 1486, -1526, 0},  {-3498, -700, 2011, 0},   {-3498, -1486, 1526, 0},
    {-3501, 705, 2005, 0},    {-3501, -705, -2005, 0},  {-3501, -2108, 265, 0},   {-3501, 2108, -265, 0},
    {-3546, 2025, 308, 0},    {-3546, -2025, -308, 0},  {-3546, 1181, 1673, 0},   {-3546, -1181, -1673, 0},
    {-3727, -1486, 821, 0},   {-3727, 1486, -821, 0},   {-3727, 69, -1696, 0},    {-3727, -69, 1696, 0},
    {-3853, 1181, 730, 0},    {-3853, -1181, -730, 0},  {-4011, 705, 435, 0},     {-4011, -705, -435, 0},
    {-4012, -69, 818, 0},     {-4012, -700, 428, 0},    {-4012, 700, -428, 0},    {-4012, 69, -818, 0},
};

FieldFaceTextureHeader* g_FieldFaceTextureData = (FieldFaceTextureHeader*)0x801E01F0;

u8 g_FieldEyeTextureIndices[34][7] = {
    {126, 0, 1, 2, 3, 4, 7},
    {126, 8, 9, 10, 11, 12, 15},
    {126, 16, 17, 18, 19, 20, 23},
    {126, 24, 25, 26, 27, 28, 31},
    {126, 32, 33, 34, 35, 36, 39},
    {126, 40, 41, 42, 43, 44, 47},
    {126, 48, 49, 50, 51, 52, 55},
    {126, 56, 57, 58, 59, 60, 63},
    {126, 64, 65, 66, 67, 68, 71},
    {126, 72, 73, 74, 75, 76, 79},
    {126, 80, 126, 126, 126, 126, 126},
    {126, 82, 126, 126, 126, 126, 126},
    {126, 84, 126, 126, 126, 126, 126},
    {126, 86, 126, 126, 126, 126, 126},
    {126, 88, 126, 126, 126, 126, 126},
    {126, 90, 126, 126, 126, 126, 126},
    {126, 92, 126, 126, 126, 126, 126},
    {126, 94, 126, 126, 126, 126, 126},
    {126, 96, 126, 126, 126, 126, 126},
    {126, 98, 126, 126, 126, 126, 126},
    {126, 100, 126, 126, 126, 126, 126},
    {126, 102, 126, 126, 126, 126, 126},
    {126, 104, 126, 126, 126, 126, 126},
    {126, 106, 126, 126, 126, 126, 126},
    {126, 108, 126, 126, 126, 126, 126},
    {126, 110, 126, 126, 126, 126, 126},
    {126, 112, 126, 126, 126, 126, 126},
    {126, 114, 126, 126, 126, 126, 126},
    {126, 116, 126, 126, 126, 126, 126},
    {126, 118, 126, 126, 126, 126, 126},
    {126, 120, 126, 126, 126, 126, 126},
    {126, 122, 126, 126, 126, 126, 126},
    {126, 124, 126, 126, 126, 126, 126},
    {126, 126, 126, 126, 126, 126, 126},
};

u8 g_FieldMouthTextureIndices[34][3] = {
    {126, 5, 6},     {126, 13, 14},   {126, 21, 22},   {126, 29, 30},   {126, 38, 39},   {126, 45, 46},
    {126, 53, 54},   {126, 61, 62},   {126, 69, 70},   {126, 77, 78},   {126, 81, 126},  {126, 83, 126},
    {126, 85, 126},  {126, 87, 126},  {126, 89, 126},  {126, 91, 126},  {126, 93, 126},  {126, 95, 126},
    {126, 97, 126},  {126, 99, 126},  {126, 101, 126}, {126, 103, 126}, {126, 105, 126}, {126, 107, 126},
    {126, 109, 126}, {126, 111, 126}, {126, 113, 126}, {126, 115, 126}, {126, 117, 126}, {126, 119, 126},
    {126, 121, 126}, {126, 123, 126}, {126, 125, 126}, {126, 126, 126},
};

FieldKawaiState g_FieldKawaiState = {0};
// One object: KawaiFadeModelColor reaches `params` from the address of `slots`.
FieldKawaiWork g_FieldKawaiParams = {0};
void* D_800E01FC = (void*)0x801AF800;
u8* D_800E0200 = NULL;
u8* D_800E0204 = NULL;

void KawaiClearData(void) {
    s32 count;
    s32 i;
    FieldKawaiState* state = &g_FieldKawaiState;

    count = 16;
    state->modelCount = count;
    // The original loop also clears the first two bytes of the following buffer.
    for (i = 0; i < count; i++) {
        state->modelParams[i][0] = 0;
        state->modelParams[i][1] = 0;
    }
}

s32 KawaiExecute(FieldModelEntry* model, u8* params, s32 modelId, MATRIX* matrix) {
    FieldModelPart* parts;
    FieldModelPart* lightParts;
    MATRIX* partMatrices;
    SVECTOR* input;
    SVECTOR* output;
    FieldKawaiState* state;
    FieldKawaiState* pointLightState;
    u8* lightParams;
    u8* pointLightParams;
    s32 i;
    s32 j;

    if (D_8009A048[modelId] == 1 || D_8009A048[modelId] == 2) {
        if (model->kawaiType != 13) {
            model->kawaiType = 13;
            D_8009A048[modelId] = -1;
        }
    }
    if (model->kawaiType == -1) {
        parts = (FieldModelPart*)(model->modelData + model->partsOffset);
        for (i = 0; i < model->partCount; i++) {
            parts[i].flags = 1;
        }
        return 1;
    }
    switch (model->kawaiType) {
    case 0:
        params[3] = modelId;
        g_FieldKawaiHandlers[model->kawaiType](model, params);
        model->kawaiType = -1;
        return 1;
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
        state = &g_FieldKawaiState;
        if (params[0] == 0) {
            state->modelParams[modelId][0] = 0;
            state->modelParams[modelId][1] = modelId;
            params[1] = modelId;
            return g_FieldKawaiHandlers[model->kawaiType](model, params);
        }
        if (state->modelParams[modelId][0] == 1) {
            return g_FieldKawaiHandlers[model->kawaiType](model, state->modelParams[modelId]);
        }
        if (params[0] != 1) {
            return 1;
        }
        state->modelParams[modelId][0] = 1;
        state->modelParams[modelId][1] = modelId;
        return g_FieldKawaiHandlers[model->kawaiType](model, state->modelParams[modelId]);
    case 1:
    case 2:
    case 3:
    case 4:
    case 10:
        g_FieldKawaiHandlers[model->kawaiType](model, params);
        model->kawaiType = -1;
        return 1;
    case 5:
        lightParams = g_FieldKawaiParams.params;
        input = (SVECTOR*)getScratchAddr(128);
        output = (SVECTOR*)getScratchAddr(130);
        input->vx = KAWAI_PARAM16(params, 0);
        input->vy = KAWAI_PARAM16(params, 2);
        input->vz = KAWAI_PARAM16(params, 4);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv0(input);
        gte_rt();
        gte_stsv(output);
        lightParams[0] = output->vx;
        lightParams[1] = output->vx >> 8;
        lightParams[2] = output->vy;
        lightParams[3] = output->vy >> 8;
        lightParams[4] = output->vz;
        lightParams[5] = output->vz >> 8;
        lightParams[6] = KAWAI_PARAM16(params, 6);
        lightParams[7] = KAWAI_PARAM16(params, 6) >> 8;
        lightParams[8] = KAWAI_PARAM16(params, 8);
        lightParams[9] = KAWAI_PARAM16(params, 8) >> 8;
        lightParams[10] = KAWAI_PARAM16(params, 10);
        lightParams[11] = KAWAI_PARAM16(params, 10) >> 8;
        lightParams[12] = KAWAI_PARAM16(params, 12);
        lightParams[13] = KAWAI_PARAM16(params, 12) >> 8;
        lightParams[14] = KAWAI_PARAM16(params, 14);
        lightParams[15] = KAWAI_PARAM16(params, 14) >> 8;
        lightParams[16] = KAWAI_PARAM16(params, 16);
        lightParams[17] = KAWAI_PARAM16(params, 16) >> 8;
        lightParams[18] = KAWAI_PARAM16(params, 18);
        lightParams[19] = KAWAI_PARAM16(params, 18) >> 8;
        g_FieldKawaiHandlers[model->kawaiType](model, lightParams);
        model->kawaiType = -1;
        return 1;
    case 13:
        pointLightParams = g_FieldKawaiParams.params;
        pointLightState = KAWAI_STATE_BEFORE(pointLightParams);
        if (params[0] == 2) {
            lightParts = (FieldModelPart*)(model->modelData + model->partsOffset);
            partMatrices = (MATRIX*)model->partMatrices;
            D_8009A048[modelId] = -1;
            model->kawaiType = -1;
            pointLightState->modelParams[modelId][0] = 0;
            for (j = 0; j < model->partCount; j++) {
                lightParts[j].flags = 1;
                gte_SetRotMatrix(&partMatrices[lightParts[j].boneIndex]);
                gte_SetTransMatrix(&partMatrices[lightParts[j].boneIndex]);
                FieldModelAddToRender(&lightParts[j]);
            }
            return 0;
        }
        if (pointLightState->modelParams[modelId][0] == 1) {
            D_8009A048[modelId] = 2;
            pointLightParams[0] = 1;
        } else if (D_8009A048[modelId] == -1) {
            D_8009A048[modelId] = 1;
            pointLightParams[0] = 0;
        } else if (D_8009A048[modelId] == 1) {
            D_8009A048[modelId] = 2;
            pointLightState->modelParams[modelId][0] = 1;
            pointLightState->modelParams[modelId][1] = modelId;
            pointLightParams[0] = 1;
        }
        pointLightParams[1] = modelId;
        pointLightParams[2] = matrix->m[0][0];
        pointLightParams[3] = matrix->m[0][0] >> 8;
        pointLightParams[4] = matrix->m[0][1];
        pointLightParams[5] = matrix->m[0][1] >> 8;
        pointLightParams[6] = matrix->m[0][2];
        pointLightParams[7] = matrix->m[0][2] >> 8;
        pointLightParams[8] = matrix->m[1][0];
        pointLightParams[9] = matrix->m[1][0] >> 8;
        pointLightParams[10] = matrix->m[1][1];
        pointLightParams[11] = matrix->m[1][1] >> 8;
        pointLightParams[12] = matrix->m[1][2];
        pointLightParams[13] = matrix->m[1][2] >> 8;
        pointLightParams[14] = matrix->m[2][0];
        pointLightParams[15] = matrix->m[2][0] >> 8;
        pointLightParams[16] = matrix->m[2][1];
        pointLightParams[17] = matrix->m[2][1] >> 8;
        pointLightParams[18] = matrix->m[2][2];
        pointLightParams[19] = matrix->m[2][2] >> 8;
        pointLightParams[14] = matrix->m[2][0];
        pointLightParams[15] = matrix->m[2][0] >> 8;
        pointLightParams[16] = matrix->m[2][1];
        pointLightParams[17] = matrix->m[2][1] >> 8;
        pointLightParams[18] = matrix->m[2][2];
        pointLightParams[19] = matrix->m[2][2] >> 8;
        pointLightParams[20] = matrix->t[0];
        pointLightParams[21] = matrix->t[0] >> 8;
        pointLightParams[22] = matrix->t[0] >> 16;
        pointLightParams[23] = matrix->t[0] >> 24;
        pointLightParams[24] = matrix->t[1];
        pointLightParams[25] = matrix->t[1] >> 8;
        pointLightParams[26] = matrix->t[1] >> 16;
        pointLightParams[27] = matrix->t[1] >> 24;
        pointLightParams[28] = matrix->t[2];
        pointLightParams[29] = matrix->t[2] >> 8;
        pointLightParams[30] = matrix->t[2] >> 16;
        pointLightParams[31] = matrix->t[2] >> 24;
        g_FieldKawaiHandlers[model->kawaiType](model, pointLightParams);
        return 0;
    }
    return 1;
}

s32 KawaiSetCustomLightToModelPkts(FieldModelEntry* model, u8* params) {
    MATRIX direction;
    MATRIX* partMatrices;
    FieldModelPart* parts;
    u32 i;
    MATRIX* color;
    u8 unused[56]; // Reserved space in the original stack frame.

    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    partMatrices = (MATRIX*)model->partMatrices;
    KAWAI_SET_BACK_COLOR(params[0], params[1], params[2]);
    color = (MATRIX*)getScratchAddr(128);
    color->m[0][0] = params[3] << 4;
    color->m[1][0] = params[4] << 4;
    color->m[2][0] = params[5] << 4;
    color->m[0][1] = params[6] << 4;
    color->m[1][1] = params[7] << 4;
    color->m[2][1] = params[8] << 4;
    color->m[0][2] = params[9] << 4;
    color->m[1][2] = params[10] << 4;
    color->m[2][2] = params[11] << 4;
    color->t[0] = color->t[1] = color->t[2] = 0;
    gte_SetColorMatrix(color);
    direction.m[0][0] = (s16)((params[13] << 8) | params[12]);
    direction.m[0][1] = (s16)((params[15] << 8) | params[14]);
    direction.m[0][2] = (s16)((params[17] << 8) | params[16]);
    direction.m[1][0] = (s16)((params[19] << 8) | params[18]);
    direction.m[1][1] = (s16)((params[21] << 8) | params[20]);
    direction.m[1][2] = (s16)((params[23] << 8) | params[22]);
    direction.m[2][0] = (s16)((params[25] << 8) | params[24]);
    direction.m[2][1] = (s16)((params[27] << 8) | params[26]);
    direction.m[2][2] = (s16)((params[29] << 8) | params[28]);
    direction.t[0] = direction.t[1] = direction.t[2] = 0;
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].flags) {
            MATRIX* light = (MATRIX*)getScratchAddr(136);
            gte_SetRotMatrix(&direction);
            gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][0]);
            gte_rtir();
            gte_stclmv(&light->m[0][0]);
            gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][1]);
            gte_rtir();
            gte_stclmv(&light->m[0][1]);
            gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][2]);
            gte_rtir();
            gte_stclmv(&light->m[0][2]);
            gte_SetTransMatrix(&direction);
            gte_ldlv0(partMatrices[parts[i].boneIndex].t);
            gte_rt();
            gte_stlvl(light->t);
            gte_SetLightMatrix(light);
        }
        KawaiSetVertexColorFromLighting(&parts[i]);
    }
    return 1;
}

void KawaiSetVertexColorFromLighting(FieldModelPart* part) {
    SVECTOR* normals = D_800DF520;
    u8* polygons;
    u8* packets;
    u32 counts;
    u32 count;
    u32 i;
    u32 j;

    polygons = part->data + part->polygonsOffset;
    packets = part->packets;
    if (g_FieldPrimitiveBufferIndex) {
        packets += part->packetBufferSize;
    }
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 0x18) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            // natively r0 follows an 8-byte tag
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 4; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 4; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 12;
            }
            setcode(packets, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 0x14) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            // natively r0 follows an 8-byte tag
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 3; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 3; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 12;
            }
            setcode(packets, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 0xC) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 0xC) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 8) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 8) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            u32 code = getcode(packets);
#ifdef PLATFORM_PSYZ
            u8* rgb = &((P_TAG*)packets)->r0;
#else
            u8* rgb = &packets[4];
#endif

            gte_ldv0(&normals[polygons[7]]);
            gte_ldrgb(&polygons[4]);
            gte_nccs();
            gte_strgb(rgb);
            setcode(packets, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 0x10) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            // natively r0 follows an 8-byte tag
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 3; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 3; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 8;
            }
            setcode(packets, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 0x14) {
#ifdef PLATFORM_PSYZ
        // A PS1 tag holds the link and the length in one word.
        if (getaddr(packets) || getlen(packets)) {
#else
        if (*(u_long*)packets) {
#endif
            CVECTOR* colors = (CVECTOR*)polygons;
            u32 code = getcode(packets);
            u8* rgb;

#ifdef PLATFORM_PSYZ
            // natively r0 follows an 8-byte tag
            for (j = 0, rgb = &((P_TAG*)packets)->r0; j < 4; j++) {
#else
            for (j = 0, rgb = &packets[4]; j < 4; j++) {
#endif
                gte_ldv0(&normals[polygons[j * 4 + 7]]);
                gte_ldrgb(&colors[j + 1]);
                gte_nccs();
                gte_strgb(rgb);
                rgb += 8;
            }
            setcode(packets, code);
        }
    }
}

s32 KawaiSetColorToModelPkts(FieldModelEntry* model, u8* params) {
    FieldModelPart* parts;
    u32 i;
    u32 count;
    s16 r;
    s16 g;
    s16 b;
    u8 unused[8]; // Never read; only here to pad the stack frame out to 0x40.

    count = model->partCount;
    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    r = (params[1] << 8) | params[0];
    g = (params[3] << 8) | params[2];
    b = (params[5] << 8) | params[4];
    *(s32*)getScratchAddr(128) = params[6];
    for (i = 0; i < count; i++) {
        KawaiSetColorToPartPkts(&parts[i], r, g, b);
    }
    return 1;
}

void KawaiSetColorToPartPkts(FieldModelPart* part, s16 r, s16 g, s16 b) {
    u8* packets;
    u32* polygons;
    u32 counts;
    u32 count;
    u32 i;
    u32 code;
    s32 rOffset, gOffset, bOffset;

    packets = part->packets;
    polygons = (u32*)(part->data + part->polygonsOffset);
    if (g_FieldPrimitiveBufferIndex) {
        packets += part->packetBufferSize;
    }
    gte_lddp(16);
    rOffset = r << 4;
    gOffset = g << 4;
    bOffset = b << 4;

    if (*(s32*)getScratchAddr(128) & 1) {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
            POLY_GT4* polyGT4 = (POLY_GT4*)packets;
            code = getcode(polyGT4);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            KAWAI_STORE_RGB0(&polyGT4->r0);
            KAWAI_STORE_RGB1(&polyGT4->r1);
            gte_strgb(&polyGT4->r2);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[4]);
            gte_gpl0();
            gte_strgb(&polyGT4->r3);
            setcode(polyGT4, code);
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
            POLY_GT3* polyGT3 = (POLY_GT3*)packets;
            code = getcode(polyGT3);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            KAWAI_STORE_RGB0(&polyGT3->r0);
            KAWAI_STORE_RGB1(&polyGT3->r1);
            gte_strgb(&polyGT3->r2);
            setcode(polyGT3, code);
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
            POLY_FT4* polyFT4 = (POLY_FT4*)packets;
            code = getcode(polyFT4);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyFT4->r0);
            setcode(polyFT4, code);
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
            POLY_FT3* polyFT3 = (POLY_FT3*)packets;
            code = getcode(polyFT3);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyFT3->r0);
            setcode(polyFT3, code);
        }

        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
            POLY_F3* polyF3 = (POLY_F3*)packets;
            code = getcode(polyF3);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyF3->r0);
            setcode(polyF3, code);
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
            POLY_F4* polyF4 = (POLY_F4*)packets;
            code = getcode(polyF4);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            gte_strgb(&polyF4->r0);
            setcode(polyF4, code);
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
            POLY_G3* polyG3 = (POLY_G3*)packets;
            code = getcode(polyG3);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            KAWAI_STORE_RGB0(&polyG3->r0);
            KAWAI_STORE_RGB1(&polyG3->r1);
            gte_strgb(&polyG3->r2);
            setcode(polyG3, code);
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
            POLY_G4* polyG4 = (POLY_G4*)packets;
            code = getcode(polyG4);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[1]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[2]);
            gte_gpl0();
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[3]);
            gte_gpl0();
            KAWAI_STORE_RGB0(&polyG4->r0);
            KAWAI_STORE_RGB1(&polyG4->r1);
            gte_strgb(&polyG4->r2);
            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
            gte_ldcv(&polygons[4]);
            gte_gpl0();
            gte_strgb(&polyG4->r3);
            setcode(polyG4, code);
        }

    } else {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
            POLY_GT4* polyGT4 = (POLY_GT4*)packets;
            if (polyGT4->tag << 8) {
                code = getcode(polyGT4);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                KAWAI_STORE_RGB0(&polyGT4->r0);
                KAWAI_STORE_RGB1(&polyGT4->r1);
                gte_strgb(&polyGT4->r2);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[4]);
                gte_gpl0();
                gte_strgb(&polyGT4->r3);
                setcode(polyGT4, code);
            }
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
            POLY_GT3* polyGT3 = (POLY_GT3*)packets;
            if (polyGT3->tag << 8) {
                code = getcode(polyGT3);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                KAWAI_STORE_RGB0(&polyGT3->r0);
                KAWAI_STORE_RGB1(&polyGT3->r1);
                gte_strgb(&polyGT3->r2);
                setcode(polyGT3, code);
            }
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
            POLY_FT4* polyFT4 = (POLY_FT4*)packets;
            if (polyFT4->tag << 8) {
                code = getcode(polyFT4);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyFT4->r0);
                setcode(polyFT4, code);
            }
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
            POLY_FT3* polyFT3 = (POLY_FT3*)packets;
            if (polyFT3->tag << 8) {
                code = getcode(polyFT3);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyFT3->r0);
                setcode(polyFT3, code);
            }
        }

        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
            POLY_F3* polyF3 = (POLY_F3*)packets;
            if (polyF3->tag << 8) {
                code = getcode(polyF3);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyF3->r0);
                setcode(polyF3, code);
            }
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
            POLY_F4* polyF4 = (POLY_F4*)packets;
            if (polyF4->tag << 8) {
                code = getcode(polyF4);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                gte_strgb(&polyF4->r0);
                setcode(polyF4, code);
            }
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
            POLY_G3* polyG3 = (POLY_G3*)packets;
            if (polyG3->tag << 8) {
                code = getcode(polyG3);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                KAWAI_STORE_RGB0(&polyG3->r0);
                KAWAI_STORE_RGB1(&polyG3->r1);
                gte_strgb(&polyG3->r2);
                setcode(polyG3, code);
            }
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
            POLY_G4* polyG4 = (POLY_G4*)packets;
            if (polyG4->tag << 8) {
                code = getcode(polyG4);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[1]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[2]);
                gte_gpl0();
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[3]);
                gte_gpl0();
                KAWAI_STORE_RGB0(&polyG4->r0);
                KAWAI_STORE_RGB1(&polyG4->r1);
                gte_strgb(&polyG4->r2);
                KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                gte_ldcv(&polygons[4]);
                gte_gpl0();
                gte_strgb(&polyG4->r3);
                setcode(polyG4, code);
            }
        }
    }
}

s32 KawaiLoadEyesMouthTexToVram(FieldModelEntry* model, u8* params) {
    RECT rect;
    s32 slot;
    s32 x;
    s32 y;
    u_long* image;
    s32 textureIndex;

    slot = params[3];
    if (slot < 33) {
        textureIndex = params[0];
        image = (u_long*)((u8*)g_FieldFaceTextureData + g_FieldFaceTextureData->texturesOffset +
                          g_FieldEyeTextureIndices[model->textureFaceId][textureIndex] * 512);
        x = (slot % 4) * 16;
        y = (slot / 4) * 32 + 256;
        setRECT(&rect, x + 768, y, 8, 32);
        LoadImage(&rect, image);

        textureIndex = params[1];
        image = (u_long*)((u8*)g_FieldFaceTextureData + g_FieldFaceTextureData->texturesOffset +
                          g_FieldEyeTextureIndices[model->textureFaceId][textureIndex] * 512);
        setRECT(&rect, x + 776, y, 8, 32);
        LoadImage(&rect, image);

        textureIndex = params[2];
        image = (u_long*)((u8*)g_FieldFaceTextureData + g_FieldFaceTextureData->texturesOffset +
                          g_FieldMouthTextureIndices[model->textureFaceId][textureIndex] * 512);
        setRECT(&rect, (slot % 8) * 8 + 768, (slot / 8) * 32 + 416, 8, 32);
        LoadImage(&rect, image);
    }
    return 1;
}

s32 KawaiLightingApplyToModel(FieldModelEntry* model, u8* params) {
    MATRIX direction;
    MATRIX* partMatrices;
    FieldModelPart* parts;
    u32 i;
    MATRIX* color;
    s32 force;
    u8 unused[56]; // Reserved space in the original stack frame.

    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    partMatrices = (MATRIX*)model->partMatrices;
    KAWAI_SET_BACK_COLOR((s32)params[0], (s32)params[1], (s32)params[2]);
    color = (MATRIX*)getScratchAddr(128);
    color->m[0][0] = params[3] << 4;
    color->m[1][0] = params[4] << 4;
    color->m[2][0] = params[5] << 4;
    color->m[0][1] = params[6] << 4;
    color->m[1][1] = params[7] << 4;
    color->m[2][1] = params[8] << 4;
    color->m[0][2] = params[9] << 4;
    color->m[1][2] = params[10] << 4;
    color->m[2][2] = params[11] << 4;
    color->t[0] = color->t[1] = color->t[2] = 0;
    gte_SetColorMatrix(color);
    direction.m[0][0] = (s16)((params[13] << 8) | params[12]);
    direction.m[0][1] = (s16)((params[15] << 8) | params[14]);
    direction.m[0][2] = (s16)((params[17] << 8) | params[16]);
    direction.m[1][0] = (s16)((params[19] << 8) | params[18]);
    direction.m[1][1] = (s16)((params[21] << 8) | params[20]);
    direction.m[1][2] = (s16)((params[23] << 8) | params[22]);
    direction.m[2][0] = (s16)((params[25] << 8) | params[24]);
    direction.m[2][1] = (s16)((params[27] << 8) | params[26]);
    direction.m[2][2] = (s16)((params[29] << 8) | params[28]);
    direction.t[0] = direction.t[1] = direction.t[2] = 0;
    force = params[30];
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].flags) {
            MATRIX* light = (MATRIX*)getScratchAddr(136);
            if (model->kawaiType != -1) {
                MATRIX* transformedLight = (MATRIX*)getScratchAddr(144);
                gte_SetRotMatrix(partMatrices);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][0]);
                gte_rtir();
                gte_stclmv(&light->m[0][0]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][1]);
                gte_rtir();
                gte_stclmv(&light->m[0][1]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][2]);
                gte_rtir();
                gte_stclmv(&light->m[0][2]);
                gte_SetTransMatrix(partMatrices);
                gte_ldlv0(partMatrices[parts[i].boneIndex].t);
                gte_rt();
                gte_stlvl(light->t);
                gte_SetRotMatrix(&direction);
                gte_ldclmv(&light->m[0][0]);
                gte_rtir();
                gte_stclmv(&transformedLight->m[0][0]);
                gte_ldclmv(&light->m[0][1]);
                gte_rtir();
                gte_stclmv(&transformedLight->m[0][1]);
                gte_ldclmv(&light->m[0][2]);
                gte_rtir();
                gte_stclmv(&transformedLight->m[0][2]);
                gte_SetTransMatrix(&direction);
                gte_ldlv0(light->t);
                gte_rt();
                gte_stlvl(transformedLight->t);
                gte_SetLightMatrix(transformedLight);
            } else {
                gte_SetRotMatrix(&direction);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][0]);
                gte_rtir();
                gte_stclmv(&light->m[0][0]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][1]);
                gte_rtir();
                gte_stclmv(&light->m[0][1]);
                gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][2]);
                gte_rtir();
                gte_stclmv(&light->m[0][2]);
                gte_SetTransMatrix(&direction);
                gte_ldlv0(partMatrices[parts[i].boneIndex].t);
                gte_rt();
                gte_stlvl(light->t);
                gte_SetLightMatrix(light);
            }
        }
        KawaiLightingApplyToPolyColor(&parts[i], force);
    }
    return 1;
}

void KawaiLightingApplyToPolyColor(FieldModelPart* part, s32 force) {
    SVECTOR* normals = D_800DF520;
    u8* scratch = (u8*)getScratchAddr(0);
    u8* polygons;
    u32 counts;
    u32 count;
    u32 i;
    u32 j;

    if ((*(u32*)part->data & 2) && !force) {
        return;
    }
    polygons = part->data + part->polygonsOffset;
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, polygons += 24) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 4; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, polygons += 20) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 3; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, polygons += 12) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, polygons += 12) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, polygons += 8) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, polygons += 8) {
        gte_ldv0(&normals[polygons[7]]);
        gte_ldrgb(&polygons[4]);
        gte_nccs();
        gte_strgb(scratch);
        polygons[4] = scratch[0];
        polygons[5] = scratch[1];
        polygons[6] = scratch[2];
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, polygons += 16) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 3; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, polygons += 20) {
        CVECTOR* colors = (CVECTOR*)polygons;

        for (j = 0; j < 4; j++) {
            gte_ldv0(&normals[polygons[j * 4 + 7]]);
            gte_ldrgb(&colors[j + 1]);
            gte_nccs();
            gte_strgb(scratch);
            polygons[j * 4 + 4] = scratch[0];
            polygons[j * 4 + 5] = scratch[1];
            polygons[j * 4 + 6] = scratch[2];
        }
    }
    *(u32*)part->data |= 2;
}

s32 KawaiSetModelTransparency(FieldModelEntry* model, u8* params) {
    FieldModelPart* parts;
    FieldModelPart* part;
    u8* packets;
    POLY_GT4* polyGT4;
    POLY_GT3* polyGT3;
    POLY_FT4* polyFT4;
    POLY_FT3* polyFT3;
    POLY_F3* polyF3;
    POLY_F4* polyF4;
    POLY_G3* polyG3;
    POLY_G4* polyG4;
    u32 i, j, k;
    u32 polygonCount;
    u32 enabled;

    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    enabled = params[0];
    for (i = 0; i < model->partCount; i++) {
        part = &parts[i];
        for (j = 0; j < 2; j++) {
            packets = part->packets;
            if (j) {
                packets += part->packetBufferSize;
            }

            polyGT4 = (POLY_GT4*)packets;
            polygonCount = part->polyGT4Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyGT4, enabled);
                setShadeTex(polyGT4, enabled);
                polyGT4++;
                packets += sizeof(POLY_GT4);
            }

            polyGT3 = (POLY_GT3*)packets;
            polygonCount = part->polyGT3Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyGT3, enabled);
                setShadeTex(polyGT3, enabled);
                polyGT3++;
                packets += sizeof(POLY_GT3);
            }

            polyFT4 = (POLY_FT4*)packets;
            polygonCount = part->polyFT4Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyFT4, enabled);
                setShadeTex(polyFT4, enabled);
                polyFT4++;
                packets += sizeof(POLY_FT4);
            }

            polyFT3 = (POLY_FT3*)packets;
            polygonCount = part->polyFT3Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyFT3, enabled);
                setShadeTex(polyFT3, enabled);
                polyFT3++;
                packets += sizeof(POLY_FT3);
            }

            polyF3 = (POLY_F3*)packets;
            polygonCount = part->polyF3Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyF3, enabled);
                setShadeTex(polyF3, enabled);
                polyF3++;
                packets += sizeof(POLY_F3);
            }

            polyF4 = (POLY_F4*)packets;
            polygonCount = part->polyF4Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyF4, enabled);
                setShadeTex(polyF4, enabled);
                polyF4++;
                packets += sizeof(POLY_F4);
            }

            polyG3 = (POLY_G3*)packets;
            polygonCount = part->polyG3Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyG3, enabled);
                setShadeTex(polyG3, enabled);
                polyG3++;
                packets += sizeof(POLY_G3);
            }

            polyG4 = (POLY_G4*)packets;
            polygonCount = part->polyG4Count;
            for (k = 0; k < polygonCount; k++) {
                setSemiTrans(polyG4, enabled);
                setShadeTex(polyG4, enabled);
                polyG4++;
                packets += sizeof(POLY_G4);
            }
        }
    }
    return 1;
}

s32 KawaiSetColorToPktsBelowLvl(FieldModelEntry* model, u8* params) {
    FieldModelPart* parts;
    u32 i;
    u32 count;
    s16 r;
    s16 g;
    s16 b;
    s16 unk6;
    s32 unk8;
    u8 unused[24]; // Never read; only here to pad the stack frame out to 0x58.

    count = model->partCount;
    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    r = (params[1] << 8) | params[0];
    g = (params[3] << 8) | params[2];
    b = (params[5] << 8) | params[4];
    unk6 = (params[7] << 8) | params[6];
    unk8 = (s16)((params[9] << 8) | params[8]);
    for (i = 0; i < count; i++) {
        *(s16*)getScratchAddr(129) = unk6;
        *(s32*)getScratchAddr(128) = unk8;
        gte_SetRotMatrix(&((MATRIX*)model->partMatrices)[parts[i].boneIndex]);
        gte_SetTransMatrix(&((MATRIX*)model->partMatrices)[parts[i].boneIndex]);
        KawaiSetColorToPartPktsBelowLvl(&parts[i], r, g, b);
    }
    return 1;
}

#ifdef PLATFORM_PSYZ
// The native copy of the next vertex, which the PS1 loop preloads into $12 and $14 (GTE_KAWAI_PRELOAD_V0).
static u32 kawaiNextVertex[2];
#endif

#define KAWAI_LEVEL_HEIGHTS ((s32*)getScratchAddr(4))
#define KAWAI_LEVEL_FLAGS (*(s32*)getScratchAddr(128))
#define KAWAI_LEVEL (*(u16*)getScratchAddr(129))

// Applies a colour offset to polygons whose vertices lie below the selected level.
void KawaiSetColorToPartPktsBelowLvl(FieldModelPart* part, s16 r, s16 g, s16 b) {
    s32* heights;
    SVECTOR* vertices;
    u8* packets;
    u32* polygons;
    s32 flags;
    u16 level;
    u32 counts;
    u32 count;
    u32 i;
    u32 j;
    s32 k;
    u32 indices;
    u8* dst;
    u32* src;
    u32* srcf;
    s32 heightSum, heightHigh, heightSign;
    u8* dstf;
    s32 kf;
    u32 color;
    s32 rOffset, gOffset, bOffset;
    u8 code;
    u32 ghost3, ghost4; // Dead comparison locals.

    heights = KAWAI_LEVEL_HEIGHTS;
    count = part->vertexCount;
    vertices = (SVECTOR*)(part->data + 4);
    flags = KAWAI_LEVEL_FLAGS;
    level = KAWAI_LEVEL;
    if (flags & 4) {
        i = 0;
        if (i < count) {
            s32* depth = heights;
            SVECTOR* vertex = vertices;
            GTE_KAWAI_PRELOAD_V0(vertex);
            for (; i < count;) {
                GTE_KAWAI_LOAD_PRELOADED_V0();
                depth++;
                i++;
                GTE_KAWAI_RTV0TR_B();
#ifdef PLATFORM_PSYZ
                if (i < count) {
                    GTE_KAWAI_PRELOAD_V0(vertex + 1);
                }
#else
                GTE_KAWAI_PRELOAD_V0(vertex + 1);
#endif
                GTE_KAWAI_STORE_MAC2(depth - 1);
                vertex++;
            }
        }
    } else {
        i = 0;
        if (i < count) {
            s32* depth = heights;
            SVECTOR* vertex = vertices;
            GTE_KAWAI_PRELOAD_V0(vertex);
            for (; i < count;) {
                GTE_KAWAI_LOAD_PRELOADED_V0();
                depth++;
                i++;
                GTE_KAWAI_RTV0TR_B();
#ifdef PLATFORM_PSYZ
                if (i < count) {
                    GTE_KAWAI_PRELOAD_V0(vertex + 1);
                }
#else
                GTE_KAWAI_PRELOAD_V0(vertex + 1);
#endif
                GTE_KAWAI_STORE_MAC3(depth - 1);
                vertex++;
            }
        }
    }

    packets = part->packets;
    polygons = (u32*)(part->data + part->polygonsOffset);
    // The dead store needs a defined source if the loops are skipped.
    srcf = polygons;
    if (g_FieldPrimitiveBufferIndex) {
        packets += part->packetBufferSize;
    }
    gte_lddp(16);
    rOffset = r << 4;
    gOffset = g << 4;
    bOffset = b << 4;

    if (flags & 2) {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
            indices = polygons[0];
            code = getcode((POLY_GT4*)packets);
            if (flags & 1) {
                for (j = 0; j < 4; j++) {
                    color = polygons[j + 1];
                    if (heights[(indices >> (j * 8)) & 0xFF] < (s16)level) {
                        GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        GTE_KAWAI_GPL0_SPLIT();
                        gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                    } else {
                        *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = color;
                    }
                }
            } else if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                        heights[indices >> 24]) /
                           4 <
                       (s16)level) {
                for (j = 0; j < 4; j++) {
                    color = polygons[j + 1];
                    KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = polygons[j + 1];
                }
            }
            setcode((POLY_GT4*)packets, code);
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
            indices = polygons[0];
            code = getcode((POLY_GT3*)packets);
            if (flags & 1) {
                for (j = 0; j < 3; j++) {
                    color = polygons[j + 1];
                    if (heights[(indices >> (j * 8)) & 0xFF] < (s16)level) {
                        GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        GTE_KAWAI_GPL0_SPLIT();
                        gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                    } else {
                        *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = color;
                    }
                }
            } else if (
                (heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                (s16)level) {
                for (j = 0; j < 3; j++) {
                    color = polygons[j + 1];
                    KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                }
            } else {
                for (j = 0; j < 3; j++) {
                    *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = polygons[j + 1];
                }
            }
            setcode((POLY_GT3*)packets, code);
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
            indices = polygons[0];
            code = getcode((POLY_FT4*)packets);
            if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                 heights[indices >> 24]) /
                    4 <
                (s16)level) {
                color = polygons[1];
                GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                GTE_KAWAI_LOAD_IR_COLOR(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode((POLY_FT4*)packets, code);
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
            indices = polygons[0];
            code = getcode((POLY_FT3*)packets);
            if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                (s16)level) {
                color = polygons[1];
                GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                GTE_KAWAI_LOAD_IR_COLOR(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode((POLY_FT3*)packets, code);
        }

        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
            indices = polygons[0];
            code = getcode((POLY_F3*)packets);
            if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                (s16)level) {
                color = polygons[1];
                GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                GTE_KAWAI_LOAD_IR_COLOR(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode((POLY_F3*)packets, code);
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
            indices = polygons[0];
            code = getcode((POLY_F4*)packets);
            if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                 heights[indices >> 24]) /
                    4 <
                (s16)level) {
                color = polygons[1];
                GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                GTE_KAWAI_LOAD_IR_COLOR(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode((POLY_F4*)packets, code);
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
            indices = polygons[0];
            code = getcode((POLY_G3*)packets);
            if (flags & 1) {
                for (j = 0; j < 3; j++) {
                    color = polygons[j + 1];
                    if (heights[(indices >> (j * 8)) & 0xFF] < (s16)level) {
                        GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        GTE_KAWAI_GPL0_SPLIT();
                        gte_strgb(&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                    } else {
                        *(u32*)&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET] = color;
                    }
                }
            } else if (
                (heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                (s16)level) {
                for (j = 0; j < 3; j++) {
                    color = polygons[j + 1];
                    KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                }
            } else {
                for (j = 0; j < 3; j++) {
                    *(u32*)&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET] = polygons[j + 1];
                }
            }
            setcode((POLY_G3*)packets, code);
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
            indices = polygons[0];
            code = getcode((POLY_G4*)packets);
            if (flags & 1) {
                for (j = 0; j < 4; j++) {
                    color = polygons[j + 1];
                    if (heights[(indices >> (j * 8)) & 0xFF] < (s16)level) {
                        GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        GTE_KAWAI_GPL0_SPLIT();
                        gte_strgb(&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                    } else {
                        *(u32*)&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET] = color;
                    }
                }
            } else if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                        heights[indices >> 24]) /
                           4 <
                       (s16)level) {
                for (j = 0; j < 4; j++) {
                    color = polygons[j + 1];
                    KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    *(u32*)&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET] = polygons[j + 1];
                }
            }
            setcode((POLY_G4*)packets, code);
        }
    } else {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_GT4*)packets);
                if (flags & 1) {
                    for (j = 0; j < 4; j++) {
                        color = polygons[j + 1];
                        if (heights[(indices >> (j * 8)) & 0xFF] < (s16)level) {
                            GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                            GTE_KAWAI_LOAD_IR_COLOR(color);
                            GTE_KAWAI_GPL0_SPLIT();
                            gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                        } else {
                            *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = color;
                        }
                    }
                } else if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                            heights[indices >> 24]) /
                               4 <
                           (s16)level) {
                    for (j = 0; j < 4; j++) {
                        color = polygons[j + 1];
                        KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        gte_gpl0();
                        gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                    }
                } else {
                    for (j = 0; j < 4; j++) {
                        *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = polygons[j + 1];
                    }
                }
                setcode((POLY_GT4*)packets, code);
            }
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_GT3*)packets);
                if (flags & 1) {
                    for (j = 0; j < 3; j++) {
                        color = polygons[j + 1];
                        if (heights[(indices >> (j * 8)) & 0xFF] < (s16)level) {
                            GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                            GTE_KAWAI_LOAD_IR_COLOR(color);
                            GTE_KAWAI_GPL0_SPLIT();
                            gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                        } else {
                            *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = color;
                        }
                    }
                } else if (
                    (heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                    (s16)level) {
                    for (j = 0; j < 3; j++) {
                        KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                        color = polygons[j + 1];
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        gte_gpl0();
                        gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                    }
                } else {
                    for (j = 0; j < 3; j++) {
                        *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = polygons[j + 1];
                    }
                }
                setcode((POLY_GT3*)packets, code);
            }
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_FT4*)packets);
                if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                     heights[indices >> 24]) /
                        4 <
                    (s16)level) {
                    color = polygons[1];
                    GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
                }
                setcode((POLY_FT4*)packets, code);
            }
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_FT3*)packets);
                if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                    (s16)level) {
                    color = polygons[1];
                    GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
                }
                setcode((POLY_FT3*)packets, code);
            }
        }

        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_F3*)packets);
                if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF]) / 3 <
                    (s16)level) {
                    color = polygons[1];
                    GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
                }
                setcode((POLY_F3*)packets, code);
            }
        }

        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_F4*)packets);
                if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                     heights[indices >> 24]) /
                        4 <
                    (s16)level) {
                    color = polygons[1];
                    GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                    GTE_KAWAI_LOAD_IR_COLOR(color);
                    gte_gpl0();
                    gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
                }
                setcode((POLY_F4*)packets, code);
            }
        }

        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_G3*)packets);
                if (flags & 1) {
                    kf = 0;
                    dstf = packets;
                    srcf = polygons;
                    color = srcf[1];
                g3_vertex: // A goto loop
                    srcf++;
                    if (heights[indices & 0xFF] < (s16)level) {
                        // A dead comparison local and two dead ifs. They leave no code, but the
                        // allocator gives the local a3, which keeps this loop's code pointer and level out of a3.
                        ghost3 = indices < (u32)kf;
                        if ((unsigned long)srcf < 3) {
                            k = 0;
                        }
                        if (ghost3) {
                            k = 0;
                        }
                        GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        kf++;
                        GTE_KAWAI_GPL0_SPLIT1();
#ifdef PLATFORM_PSYZ
                        if (kf < 3) {
                            color = srcf[1];
                        }
#else
                        color = srcf[1];
#endif
                        gte_strgb_m(&dstf[KAWAI_PACKET_COLOR_OFFSET]);
                        dstf += 8;
                    } else {
                        *(u32*)&dstf[KAWAI_PACKET_COLOR_OFFSET] = color;
                        dstf += 8;
                        // Identical conditional arms.
                        if (indices) {
                            kf++;
                        } else {
                            kf++;
                        }
#ifdef PLATFORM_PSYZ
                        if (kf < 3) {
                            color = srcf[1];
                        }
#else
                        color = srcf[1];
#endif
                    }
                    indices >>= 8;
                    if (kf < 3) {
                        goto g3_vertex;
                    }
                } else {
                    heightSum =
                        heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF];
                    heightSign = heightSum >> 31;
                    // The reciprocal multiply's high word precedes the signed division correction.
                    heightHigh = heightSign + heightSum / 3;
                    // Identical conditional arms.
                    if (heightHigh) {
                        dst = packets + KAWAI_PACKET_COLOR_OFFSET;
                    } else {
                        dst = packets + KAWAI_PACKET_COLOR_OFFSET;
                    }
                    src = polygons;
                    k = 0;
                    if (heightHigh - heightSign < (s16)level) {
                        color = src[1];
                        for (; k < 3;) {
                            KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                            GTE_KAWAI_LOAD_IR_COLOR(color);
                            k++;
                            src++;
                            GTE_KAWAI_GPL0_B();
#ifdef PLATFORM_PSYZ
                            if (k < 3) {
                                color = src[1];
                            }
#else
                            color = src[1];
#endif
                            gte_strgb(dst);
                            dst += 8;
                        }
                    } else {
                        for (; k < 3; k++) {
                            *(u32*)&packets[k * 8 + KAWAI_PACKET_COLOR_OFFSET] = src[1];
                            src++;
                        }
                    }
                }
                setcode((POLY_G3*)packets, code);
            }
        }

        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
            if (*(u32*)packets << 8) {
                indices = polygons[0];
                code = getcode((POLY_G4*)packets);
                if (flags & 1) {
                    kf = 0;
                    dstf = packets;
                    srcf = polygons;
                    color = srcf[1];
                    for (; kf < 4; indices >>= 8) {
                        if (heights[indices & 0xFF] < (s16)level) {
                            // A dead comparison local and two dead ifs, as in the G3 loop. The local
                            // also keeps the destination walker out of a3.
                            ghost4 = indices < (u32)kf;
                            if ((unsigned long)srcf - 3 < 5) {
                                k = 0;
                            }
                            if (ghost4) {
                                k = 0;
                            }
                            GTE_KAWAI_LOAD_COLOR_OFFSETS3(rOffset, gOffset, bOffset);
                            GTE_KAWAI_LOAD_IR_COLOR(color);
                            // Identical conditional arms.
                            if (indices) {
                                kf++;
                            } else {
                                kf++;
                            }
                            srcf++;
                            GTE_KAWAI_GPL0_B();
#ifdef PLATFORM_PSYZ
                            if (kf < 4) {
                                color = srcf[1];
                            }
#else
                            color = srcf[1];
#endif
                            gte_strgb_m(&dstf[KAWAI_PACKET_COLOR_OFFSET]);
                            dstf += 8;
                        } else {
                            *(u32*)&dstf[KAWAI_PACKET_COLOR_OFFSET] = color;
                            dstf += 8;
                            srcf++;
                            kf++;
#ifdef PLATFORM_PSYZ
                            if (kf < 4) {
                                color = srcf[1];
                            }
#else
                            color = srcf[1];
#endif
                        }
                    }
                } else if ((heights[indices & 0xFF] + heights[(indices >> 8) & 0xFF] + heights[(indices >> 16) & 0xFF] +
                            heights[indices >> 24]) /
                               4 <
                           (s16)level) {
                    for (k = 0; k < 4; k++) {
                        color = polygons[k + 1];
                        KAWAI_LOAD_COLOR_OFFSETS(rOffset, gOffset, bOffset);
                        GTE_KAWAI_LOAD_IR_COLOR(color);
                        gte_gpl0();
                        gte_strgb(&packets[k * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                    }
                } else {
                    for (k = 0; k < 4; k++) {
                        *(u32*)&packets[k * 8 + KAWAI_PACKET_COLOR_OFFSET] = polygons[k + 1];
                    }
                }
                setcode((POLY_G4*)packets, code);
            }
        }
    }
    // A dead store preserves the source-pointer identity during CSE.
    src = srcf;
    // A dead if. packets dies in its first comparison, whose result the allocator puts in t0,
    // so packets prefers t0 and the destination walker keeps out of it.
    if (((unsigned long)packets < 7) |
        ((((u32*)part)[0] < 1) |
         ((((u32*)part)[1] < 2) |
          ((((u32*)part)[2] < 3) | ((((u32*)part)[3] < 4) | ((((u32*)part)[4] < 5) | (((u32*)part)[5] < 6))))))) {
        k = 0;
    }
}

// Fades a model's colour toward a target, one step per call. Command 0 stores the
// start, the target and the step in the model's slot; command 1 applies a step.
s32 KawaiFadeModelColor(FieldModelEntry* model, u8* params) {
    FieldKawaiFade* fade = (FieldKawaiFade*)g_FieldKawaiParams.slots[params[1]];
    s32 reached;
    u8 unused[56]; // Never read; only here to pad the stack frame out to 0x58.

    switch (params[0]) {
    case 0:
        fade->color[0] = (params[3] << 8) | params[2];
        fade->color[1] = (params[5] << 8) | params[4];
        fade->color[2] = (params[7] << 8) | params[6];
        fade->target[0] = (params[9] << 8) | params[8];
        fade->target[1] = (params[11] << 8) | params[10];
        fade->target[2] = (params[13] << 8) | params[12];
        fade->step[0] = (params[15] << 8) | params[14];
        fade->step[1] = (params[17] << 8) | params[16];
        fade->step[2] = (params[19] << 8) | params[18];
        fade->unk12 = params[20];
        fade->done = 0;
        return 1;
    case 1:
        reached = 0;
        g_FieldKawaiParams.params[0] = fade->color[0];
        g_FieldKawaiParams.params[1] = fade->color[0] >> 8;
        g_FieldKawaiParams.params[2] = fade->color[1];
        g_FieldKawaiParams.params[3] = fade->color[1] >> 8;
        g_FieldKawaiParams.params[4] = fade->color[2];
        g_FieldKawaiParams.params[5] = fade->color[2] >> 8;
        g_FieldKawaiParams.params[6] = fade->unk12;
        KawaiSetColorToModelPkts(model, g_FieldKawaiParams.params);
        if (!fade->done) {
            fade->color[0] += fade->step[0];
            if (fade->step[0] >= 0 ? fade->color[0] >= fade->target[0] : fade->color[0] <= fade->target[0]) {
                fade->color[0] = fade->target[0];
                reached |= 1;
            }
            fade->color[1] += fade->step[1];
            if (fade->step[1] >= 0 ? fade->color[1] >= fade->target[1] : fade->color[1] <= fade->target[1]) {
                fade->color[1] = fade->target[1];
                reached |= 2;
            }
            fade->color[2] += fade->step[2];
            if (fade->step[2] >= 0 ? fade->color[2] >= fade->target[2] : fade->color[2] <= fade->target[2]) {
                fade->color[2] = fade->target[2];
                reached |= 4;
            }
            if (reached == 7) {
                fade->done++;
            }
            return 0;
        }
        break;
    }
    return 1;
}

s32 KawaiSetCustomLighting(FieldModelEntry* model, u8* params) {
    u8* lightParams;
    FieldKawaiLighting* lighting = (FieldKawaiLighting*)g_FieldKawaiParams.slots[params[1]];
    u8 unused[56]; // Unknown locals; preserve the original stack frame.

    switch (params[0]) {
    case 0:
        lighting->ambient[0] = params[2];
        lighting->ambient[1] = params[3];
        lighting->ambient[2] = params[4];
        lighting->lightColors[0][0] = params[5];
        lighting->lightColors[0][1] = params[6];
        lighting->lightColors[0][2] = params[7];
        lighting->lightColors[1][0] = params[8];
        lighting->lightColors[1][1] = params[9];
        lighting->lightColors[1][2] = params[10];
        lighting->lightColors[2][0] = params[11];
        lighting->lightColors[2][1] = params[12];
        lighting->lightColors[2][2] = params[13];
        lighting->lightMatrix[0][0] = ((params[15] << 8) | params[14]);
        lighting->lightMatrix[0][1] = ((params[17] << 8) | params[16]);
        lighting->lightMatrix[0][2] = ((params[19] << 8) | params[18]);
        lighting->lightMatrix[1][0] = ((params[21] << 8) | params[20]);
        lighting->lightMatrix[1][1] = ((params[23] << 8) | params[22]);
        lighting->lightMatrix[1][2] = ((params[25] << 8) | params[24]);
        lighting->lightMatrix[2][0] = ((params[27] << 8) | params[26]);
        lighting->lightMatrix[2][1] = ((params[29] << 8) | params[28]);
        lighting->lightMatrix[2][2] = ((params[31] << 8) | params[30]);
        return 1;
    case 1:
        lightParams = g_FieldKawaiParams.params;
        lightParams[0] = lighting->ambient[0];
        lightParams[1] = lighting->ambient[1];
        lightParams[2] = lighting->ambient[2];
        lightParams[3] = lighting->lightColors[0][0];
        lightParams[4] = lighting->lightColors[0][1];
        lightParams[5] = lighting->lightColors[0][2];
        lightParams[6] = lighting->lightColors[1][0];
        lightParams[7] = lighting->lightColors[1][1];
        lightParams[8] = lighting->lightColors[1][2];
        lightParams[9] = lighting->lightColors[2][0];
        lightParams[10] = lighting->lightColors[2][1];
        lightParams[11] = lighting->lightColors[2][2];
        lightParams[12] = lighting->lightMatrix[0][0];
        lightParams[13] = lighting->lightMatrix[0][0] >> 8;
        lightParams[14] = lighting->lightMatrix[0][1];
        lightParams[15] = lighting->lightMatrix[0][1] >> 8;
        lightParams[16] = lighting->lightMatrix[0][2];
        lightParams[17] = lighting->lightMatrix[0][2] >> 8;
        lightParams[18] = lighting->lightMatrix[1][0];
        lightParams[19] = lighting->lightMatrix[1][0] >> 8;
        lightParams[20] = lighting->lightMatrix[1][1];
        lightParams[21] = lighting->lightMatrix[1][1] >> 8;
        lightParams[22] = lighting->lightMatrix[1][2];
        lightParams[23] = lighting->lightMatrix[1][2] >> 8;
        lightParams[24] = lighting->lightMatrix[2][0];
        lightParams[25] = lighting->lightMatrix[2][0] >> 8;
        lightParams[26] = lighting->lightMatrix[2][1];
        lightParams[27] = lighting->lightMatrix[2][1] >> 8;
        lightParams[28] = lighting->lightMatrix[2][2];
        lightParams[29] = lighting->lightMatrix[2][2] >> 8;
        KawaiSetCustomLightToModelPkts(model, lightParams);
        break;
    }
    return 0;
}

s32 KawaiColorFadeBelowLvl(FieldModelEntry* model, u8* params) {
    u8* colorParams;
    s32 finished;
    FieldKawaiColorFadeBelowLvl* fade = (FieldKawaiColorFadeBelowLvl*)g_FieldKawaiParams.slots[params[1]];
    u8 unused[80]; // Unknown locals; preserve the original stack frame.

    switch (params[0]) {
    case 0:
        fade->r = ((params[3] << 8) | params[2]);
        fade->g = ((params[5] << 8) | params[4]);
        fade->b = ((params[7] << 8) | params[6]);
        fade->level = ((params[9] << 8) | params[8]);
        fade->targetR = ((params[11] << 8) | params[10]);
        fade->targetG = ((params[13] << 8) | params[12]);
        fade->targetB = ((params[15] << 8) | params[14]);
        fade->targetLevel = ((params[17] << 8) | params[16]);
        fade->stepR = ((params[19] << 8) | params[18]);
        fade->stepG = ((params[21] << 8) | params[20]);
        fade->stepB = ((params[23] << 8) | params[22]);
        fade->stepLevel = ((params[25] << 8) | params[24]);
        fade->flags = params[26];
        fade->finished = 0;
        return 1;
    case 1:
        finished = 0;
        colorParams = g_FieldKawaiParams.params;
        colorParams[0] = fade->r;
        colorParams[1] = fade->r >> 8;
        colorParams[2] = fade->g;
        colorParams[3] = fade->g >> 8;
        colorParams[4] = fade->b;
        colorParams[5] = fade->b >> 8;
        colorParams[6] = fade->level;
        colorParams[7] = fade->level >> 8;
        colorParams[8] = fade->flags;
        KawaiSetColorToPktsBelowLvl(model, colorParams);
        if (!fade->finished) {
            fade->r += fade->stepR;
            if ((fade->stepR >= 0 && fade->r >= fade->targetR) || (fade->stepR < 0 && fade->r <= fade->targetR)) {
                finished |= 1;
                fade->r = fade->targetR;
            }
            fade->g += fade->stepG;
            if ((fade->stepG >= 0 && fade->g >= fade->targetG) || (fade->stepG < 0 && fade->g <= fade->targetG)) {
                finished |= 2;
                fade->g = fade->targetG;
            }
            fade->b += fade->stepB;
            if ((fade->stepB >= 0 && fade->b >= fade->targetB) || (fade->stepB < 0 && fade->b <= fade->targetB)) {
                finished |= 4;
                fade->b = fade->targetB;
            }
            fade->level += fade->stepLevel;
            if ((fade->stepLevel >= 0 && fade->level >= fade->targetLevel) ||
                (fade->stepLevel < 0 && fade->level <= fade->targetLevel)) {
                finished |= 8;
                fade->level = fade->targetLevel;
            }
            if (finished == 0xF) {
                fade->finished++;
            }
            return 0;
        }
        break;
    }
    return 1;
}

s32 KawaiSetLightingToModelPkts(FieldModelEntry* model, u8* params) {
    MATRIX* matrix;
    MATRIX* matrices;
    FieldModelPart* parts;
    SVECTOR light;
    u32 i;
    s16 mask = 0xFF00;
    u8 unused[16]; // Never read; only here to pad the stack frame out to 0x48.

    parts = (FieldModelPart*)(model->modelData + model->partsOffset);
    matrices = (MATRIX*)model->partMatrices;
    KAWAI_SET_BACK_COLOR(
        params[14] | (params[15] << 8), params[16] | (params[17] << 8), params[18] | (params[19] << 8));
    matrix = (MATRIX*)getScratchAddr(128);
    matrix->m[0][0] = (((params[9] << 8) & mask) | params[8]) << 4;
    matrix->m[1][0] = (((params[11] << 8) & mask) | params[10]) << 4;
    matrix->m[2][0] = (((params[13] << 8) & mask) | params[12]) << 4;
    matrix->m[0][1] = 0;
    matrix->m[1][1] = 0;
    matrix->m[2][1] = 0;
    matrix->m[0][2] = 0;
    matrix->m[1][2] = 0;
    matrix->m[2][2] = 0;
    gte_SetColorMatrix(matrix);
    matrix->m[1][0] = 0;
    matrix->m[1][1] = 0;
    matrix->m[1][2] = 0;
    matrix->m[2][0] = 0;
    matrix->m[2][1] = 0;
    matrix->m[2][2] = 0;
    gte_SetLightMatrix(matrix);
    light.vx = ((params[1] << 8) & mask) | params[0];
    light.vy = ((params[3] << 8) & mask) | params[2];
    light.vz = ((params[5] << 8) & mask) | params[4];
    light.pad = ((params[7] << 8) & mask) | params[6];
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].flags) {
            gte_SetRotMatrix(&matrices[parts[i].boneIndex]);
            gte_SetTransMatrix(&matrices[parts[i].boneIndex]);
            KawaiSetLightingToPartPkts(&parts[i], &light);
        }
    }
    return 1;
}

typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 normalIndex;
} FieldModelColor; // size:0x04

typedef struct {
    /* 0x00 */ u8 vertexIndices[4];
    /* 0x04 */ FieldModelColor colors[4];
    /* 0x14 */ u8 texCoordIndices[4];
} FieldModelPolyGT4; // size:0x18

typedef struct {
    /* 0x00 */ u8 vertexIndices[3];
    /* 0x03 */ u8 pad1;
    /* 0x04 */ FieldModelColor colors[3];
    /* 0x10 */ u8 texCoordIndices[3];
    /* 0x13 */ u8 pad2;
} FieldModelPolyGT3; // size:0x14

typedef struct {
    /* 0x00 */ u8 vertexIndices[4];
    /* 0x04 */ FieldModelColor color;
    /* 0x08 */ u8 texCoordIndices[4];
} FieldModelPolyFT4; // size:0x0C

typedef struct {
    /* 0x00 */ u8 vertexIndices[3];
    /* 0x03 */ u8 pad1;
    /* 0x04 */ FieldModelColor color;
    /* 0x08 */ u8 texCoordIndices[3];
    /* 0x0B */ u8 pad2;
} FieldModelPolyFT3; // size:0x0C

typedef struct {
    /* 0x00 */ u8 vertexIndices[3];
    /* 0x03 */ u8 pad;
    /* 0x04 */ FieldModelColor color;
} FieldModelPolyF3; // size:0x08

typedef struct {
    /* 0x00 */ u8 vertexIndices[4];
    /* 0x04 */ FieldModelColor color;
} FieldModelPolyF4; // size:0x08

typedef struct {
    /* 0x00 */ u8 vertexIndices[3];
    /* 0x03 */ u8 pad;
    /* 0x04 */ FieldModelColor colors[3];
} FieldModelPolyG3; // size:0x10

typedef struct {
    /* 0x00 */ u8 vertexIndices[4];
    /* 0x04 */ FieldModelColor colors[4];
} FieldModelPolyG4; // size:0x14

void KawaiSetLightingToPartPkts(FieldModelPart* part, SVECTOR* light) {
    MATRIX* matrix;
    VECTOR* transformed;
    SVECTOR* lightVectors;
    SVECTOR* vertices;
    SVECTOR* vector;
    SVECTOR* normalTable;
    u8* packets;
    u8* polygons;
    u32 counts, count, i, j;
    s16 lightX, lightY, lightZ;
    s32 dx, dy, dz, distance, attenuation;

    lightVectors = (SVECTOR*)getScratchAddr(16);
    matrix = (MATRIX*)getScratchAddr(8);
    transformed = (VECTOR*)getScratchAddr(0);
    vector = (SVECTOR*)getScratchAddr(0);
    normalTable = D_800DF520;
    vertices = (SVECTOR*)(part->data + 4);
    count = part->vertexCount;
    light->pad++;
    lightX = light->vx;
    lightY = light->vy;
    lightZ = light->vz;
    for (i = 0; i < count; i++) {
        gte_ldv0(&vertices[i]);
        gte_rt();
        gte_stlvnl(transformed);
        dx = lightX - transformed->vx;
        dy = lightY - transformed->vy;
        dz = lightZ - transformed->vz;
        distance = SquareRoot0(dx * dx + dy * dy + dz * dz) + 2;
        setVector(&lightVectors[i], (dx << 12) / distance, (dy << 12) / distance, (dz << 12) / distance);
        attenuation = light->pad - distance;
        if (attenuation < 0) {
            attenuation = 0;
        }
        lightVectors[i].pad = (attenuation << 12) / light->pad; // Pad stores attenuation.
    }

    gte_ReadRotMatrix(matrix);
    TransposeMatrix(matrix, (MATRIX*)getScratchAddr(0));
    gte_SetRotMatrix((MATRIX*)getScratchAddr(0));
    gte_SetTransMatrix((MATRIX*)getScratchAddr(0));
    packets = part->packets;
    polygons = part->data + part->polygonsOffset;
    if (g_FieldPrimitiveBufferIndex) {
        packets += part->packetBufferSize;
    }
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += sizeof(FieldModelPolyGT4)) {
        POLY_GT4* poly = (POLY_GT4*)packets;
        if (poly->tag) {
            FieldModelPolyGT4* source = (FieldModelPolyGT4*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 4; output += 12, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_ldv0(&normalTable[source->colors[j].normalIndex]);
                gte_ldrgb(&source->colors[j]);
                gte_nccs();
                gte_strgb(output);
            }
            setcode(poly, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += sizeof(FieldModelPolyGT3)) {
        POLY_GT3* poly = (POLY_GT3*)packets;
        if (poly->tag) {
            FieldModelPolyGT3* source = (FieldModelPolyGT3*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 3; output += 12, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_ldv0(&normalTable[source->colors[j].normalIndex]);
                gte_ldrgb(&source->colors[j]);
                gte_nccs();
                gte_strgb(output);
            }
            setcode(poly, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += sizeof(FieldModelPolyFT4)) {
        POLY_FT4* poly = (POLY_FT4*)packets;
        if (poly->tag) {
            FieldModelPolyFT4* source = (FieldModelPolyFT4*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_ldv0(&normalTable[source->color.normalIndex]);
            gte_ldrgb(&source->color);
            gte_nccs();
            gte_strgb(output);
            setcode(poly, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += sizeof(FieldModelPolyFT3)) {
        POLY_FT3* poly = (POLY_FT3*)packets;
        if (poly->tag) {
            FieldModelPolyFT3* source = (FieldModelPolyFT3*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_ldv0(&normalTable[source->color.normalIndex]);
            gte_ldrgb(&source->color);
            gte_nccs();
            gte_strgb(output);
            setcode(poly, code);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += sizeof(FieldModelPolyF3)) {
        POLY_F3* poly = (POLY_F3*)packets;
        if (poly->tag) {
            FieldModelPolyF3* source = (FieldModelPolyF3*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_ldv0(&normalTable[source->color.normalIndex]);
            gte_ldrgb(&source->color);
            gte_nccs();
            gte_strgb(output);
            setcode(poly, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += sizeof(FieldModelPolyF4)) {
        POLY_F4* poly = (POLY_F4*)packets;
        if (poly->tag) {
            FieldModelPolyF4* source = (FieldModelPolyF4*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_ldv0(&normalTable[source->color.normalIndex]);
            gte_ldrgb(&source->color);
            gte_nccs();
            gte_strgb(output);
            setcode(poly, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += sizeof(FieldModelPolyG3)) {
        POLY_G3* poly = (POLY_G3*)packets;
        if (poly->tag) {
            FieldModelPolyG3* source = (FieldModelPolyG3*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 3; output += 8, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_ldv0(&normalTable[source->colors[j].normalIndex]);
                gte_ldrgb(&source->colors[j]);
                gte_nccs();
                gte_strgb(output);
            }
            setcode(poly, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += sizeof(FieldModelPolyG4)) {
        POLY_G4* poly = (POLY_G4*)packets;
        if (poly->tag) {
            FieldModelPolyG4* source = (FieldModelPolyG4*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 4; output += 8, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_ldv0(&normalTable[source->colors[j].normalIndex]);
                gte_ldrgb(&source->colors[j]);
                gte_nccs();
                gte_strgb(output);
            }
            setcode(poly, code);
        }
    }
}

s32 KawaiSetSplashToPktsBelowLvl(FieldModelEntry* model, u8* params) {
    MATRIX identity;
    SVECTOR vertex;
    DVECTOR screen;
    FieldKawaiSplash* splash;
    FieldSplashEntry* entries;
    FieldSplashEntry* entry;
    FieldModelBone* bones;
    FieldRenderData* render;
    MATRIX* matrix;
    SVECTOR* start;
    SVECTOR* end;
    s32* depth;
    s32 slot;
    s32 bone;
    s32 count;
    s32 buffer;
    s32 fraction;
    u8 unused[16]; // Remaining space in the original stack frame.

    slot = params[1];
    splash = (FieldKawaiSplash*)g_FieldKawaiParams.slots[slot];
    switch (params[0]) {
    case 0:
        splash->level = (params[3] << 8) | params[2];
        splash->r = (params[5] << 8) | params[4];
        splash->g = (params[7] << 8) | params[6];
        splash->b = (params[9] << 8) | params[8];
        splash->frame = 0;
        splash->tick = 0;
        splash->flags = params[10];
        KawaiInitSplashPkts(model, slot);
        break;
    case 1:
        g_FieldKawaiParams.params[0] = splash->r;
        g_FieldKawaiParams.params[1] = splash->r >> 8;
        g_FieldKawaiParams.params[2] = splash->g;
        g_FieldKawaiParams.params[3] = splash->g >> 8;
        g_FieldKawaiParams.params[4] = splash->b;
        g_FieldKawaiParams.params[5] = splash->b >> 8;
        g_FieldKawaiParams.params[6] = splash->level;
        g_FieldKawaiParams.params[7] = splash->level >> 8;
        render = D_800DF118;
        g_FieldKawaiParams.params[8] = splash->flags;
        KawaiSetColorToPktsBelowLvl(model, g_FieldKawaiParams.params);
        if (!g_FieldEntity[slot].activeAnimId) {
            break;
        }
        count = model->boneCount;
        bones = (FieldModelBone*)model->modelData;
        entries = (FieldSplashEntry*)(D_800E0200 + slot * FIELD_SPLASH_SLOTS * sizeof(FieldSplashEntry));
        buffer = g_FieldPrimitiveBufferIndex;
        identity.m[0][0] = identity.m[1][1] = identity.m[2][2] = 4096;
        identity.t[0] = identity.t[1] = identity.t[2] = 0;
        identity.m[0][1] = identity.m[0][2] = identity.m[1][0] = identity.m[1][2] = identity.m[2][0] =
            identity.m[2][1] = 0;
        for (bone = 1; bone < count; bone++) {
            entry = &entries[bone];
            if (!*(s8*)&bones[bone].hasPart) {
                continue;
            }
            matrix = &((MATRIX*)model->partMatrices)[bone];
            gte_SetRotMatrix(matrix);
            gte_SetTransMatrix(matrix);
            start = (SVECTOR*)getScratchAddr(128);
            end = (SVECTOR*)getScratchAddr(130);
            depth = (s32*)getScratchAddr(132);
            vertex.vx = 0;
            vertex.vy = 0;
            vertex.vz = 0;
            gte_ldv0(&vertex);
            gte_rtps();
            gte_stsv(start);
            gte_stsz(&depth[0]);
            vertex.vx = 0;
            vertex.vy = 0;
            vertex.vz = ~entry->effectScale;
            gte_ldv0(&vertex);
            gte_rtps();
            gte_stsv(end);
            gte_stsz(&depth[1]);
            if (end->vz != start->vz &&
                (u32)(fraction = ((splash->level - start->vz) << 12) / (end->vz - start->vz)) < 0x1200) {
                POLY_FT4* poly;
                s16 size;
                entry->flags = 1;
                entry->unk54 = splash->level;
                entry->unk50 = ((fraction * (end->vx - start->vx)) >> 12) + start->vx;
                entry->unk52 = ((fraction * (end->vy - start->vy)) >> 12) + start->vy;
                gte_SetRotMatrix((MATRIX*)model->partMatrices);
                gte_SetTransMatrix((MATRIX*)model->partMatrices);
                vertex.vx = entry->unk50;
                vertex.vy = entry->unk52;
                vertex.vz = entry->unk54;
                gte_ldv0(&vertex);
                gte_rtps();
                gte_stsxy(&screen);
                gte_stsz(&depth[2]);
                size = -(depth[2] * 20 / 2048) + 40;
                if (size < 8) {
                    size = 8;
                }
                poly = (POLY_FT4*)(buffer * sizeof(POLY_FT4) + (u_long)entry);
                setXY4(poly, screen.vx - size / 2, screen.vy - size / 2, size + (screen.vx - size / 2),
                       screen.vy - size / 2, screen.vx - size / 2, size + (screen.vy - size / 2),
                       size + (screen.vx - size / 2), size + (screen.vy - size / 2));
                setUV4(poly, splash->frame * 32, 0x90, splash->frame * 32 + 32, 0x90, splash->frame * 32, 0xB0,
                       splash->frame * 32 + 32, 0xB0);
            } else {
                entry->flags = 0;
            }
            {
                s32 average = depth[0];
                s32 scale = depth[1];
                average = (average + scale) >> 1;
                scale = entry->effectScale;
                // Dead if: the target keeps the mean, then discards its scale adjustment.
                if (average != scale) {
                    scale = (average + scale) - average;
                }
                depth[2] -= scale / 8 < 0;
            }
            if (depth[2]) {
                depth[2] = 0;
            }
            if ((s16)entry->flags == 1) {
                POLY_FT4* poly;
                poly = (POLY_FT4*)(buffer * sizeof(POLY_FT4) + (u_long)entry);
                addPrim(&render->ot[depth[2]], poly);
            }
        }
        break;
    }
    if (++splash->tick >= 3) {
        splash->tick = 0;
        if (++splash->frame >= 4) {
            splash->frame = 0;
        }
    }
    return 0;
}

void KawaiInitSplashPkts(FieldModelEntry* model, s32 slot) {
    FieldSplashEntry* entries;
    FieldModelBone* bones;
    u16 clut;
    u16 tpage;
    s32 last; // Named so gcc keeps the bound in a register (slt) rather than folding it to a slti.
    s32 i;

    entries = (FieldSplashEntry*)((u8*)D_800E0200 + slot * FIELD_SPLASH_SLOTS * sizeof(FieldSplashEntry));
    clut = 0x6C2C;
    // GetGraphType is deliberately called twice cache drops jal
    tpage = getTPage(1, 0, 0x2C0, 0x100);
    bones = (FieldModelBone*)model->modelData;
    last = FIELD_SPLASH_SLOTS + 1;
    for (i = 1; i < last; i++) {
        FieldSplashEntry* entry = &entries[i];

        setPolyFT4(&entry->poly[0]);
        setPolyFT4(&entry->poly[1]);
        entry->poly[1].b0 = 0x80;
        entry->poly[0].b0 = 0x80;
        entry->poly[1].g0 = 0x80;
        entry->poly[0].g0 = 0x80;
        entry->poly[1].r0 = 0x80;
        entry->poly[0].r0 = 0x80;
        entry->poly[1].clut = clut;
        entry->poly[0].clut = clut;
        entry->poly[1].tpage = tpage;
        entry->poly[0].tpage = tpage;
        entry->unk50 = 0;
        entry->unk52 = 0;
        entry->unk54 = 0;
        setSemiTrans(&entry->poly[0], 1);
        setSemiTrans(&entry->poly[1], 1);
        entry->effectScale = -bones[i].length;
        entry->flags = 0;
    }
}

s32 KawaiSetPartAttribute(FieldModelEntry* model, u8* params) {
    s32 count = params[0];
    s32 i;
    s32 partId;
    FieldModelPart* parts;

    if (count > 0) {
        parts = (FieldModelPart*)(model->modelData + model->partsOffset);
        for (i = 0; i < count; i++) {
            partId = params[i * 2 + 1];
            if (partId < model->partCount) {
                parts[partId].flags = params[i * 2 + 2];
            }
        }
    }
    return 1;
}

// The bone transform of KawaiApplyBoneTransform, kept in a slot of g_FieldKawaiParams: a plane
// (normal and distance), its unit normal, a point on it, and the rotation that takes the z axis
// to the normal.
typedef struct {
    /* 0x00 */ s16 plane[3];
    /* 0x06 */ s16 distance;
    /* 0x08 */ s16 normal[3];
    /* 0x0E */ s16 origin[3];
    /* 0x14 */ s16 rotation[3][3];
} FieldKawaiBoneTransform; // size:0x26

long VectorNormalSS(SVECTOR* v0, SVECTOR* v1);
void KawaiRenderClippedPart(FieldModelPart* part, SVECTOR* axis, MATRIX* clipMatrix, MATRIX* viewMatrix);

// params[0] 0 sets the transform in slot params[1] from a plane (KAWAI_PARAM16 words at params + 2)
// and clears every part's flags. params[0] 1 draws every part through that plane.
s32 KawaiApplyBoneTransform(FieldModelEntry* model, u8* params) {
    FieldKawaiBoneTransform* transform;
    FieldModelPart* parts;
    FieldModelPart* cleared;
    SVECTOR* input;
    SVECTOR* normal;
    SVECTOR* point;
    SVECTOR* up;
    SVECTOR* cross;
    SVECTOR* unit;
    MATRIX* translate;
    MATRIX* rotation;
    MATRIX* inverse;
    MATRIX* clip;
    MATRIX* view;
    MATRIX* partMatrices;
    s32 x, y, z;
    s32 xx, yy, zz, xy, xz, yz, xs, ys, zs;
    s32 oneMinusCosine;
    s16 cosine;
    s16 sine;
    u32 i;
    u32 j;

    transform = (FieldKawaiBoneTransform*)g_FieldKawaiParams.slots[params[1]];
    switch (params[0]) {
    case 0:
        normal = (SVECTOR*)getScratchAddr(130);
        point = (SVECTOR*)getScratchAddr(132);
        up = (SVECTOR*)getScratchAddr(134);
        input = (SVECTOR*)getScratchAddr(128);
        transform->plane[0] = KAWAI_PARAM16(params, 2);
        transform->plane[1] = KAWAI_PARAM16(params, 4);
        transform->plane[2] = KAWAI_PARAM16(params, 6);
        transform->distance = KAWAI_PARAM16(params, 8);
        input->vx = transform->plane[0];
        input->vy = transform->plane[1];
        input->vz = transform->plane[2];
        input->pad = 0;
        VectorNormalSS(input, normal);
        transform->normal[0] = normal->vx;
        transform->normal[1] = normal->vy;
        transform->normal[2] = normal->vz;
        cross = (SVECTOR*)getScratchAddr(136);
        unit = (SVECTOR*)getScratchAddr(138);
        if (normal->vz) {
            point->vy = 0;
            point->vx = 0;
            point->vz = (transform->distance << 12) / normal->vz;
        } else if (normal->vy) {
            point->vz = 0;
            point->vx = 0;
            point->vy = (transform->distance << 12) / normal->vy;
        } else if (normal->vx) {
            point->vz = 0;
            point->vy = 0;
            point->vx = (transform->distance << 12) / normal->vx;
        } else {
            return 1;
        }
        transform->origin[0] = point->vx;
        transform->origin[1] = point->vy;
        transform->origin[2] = point->vz;

        // The rotation that takes the z axis to the normal: about their cross product, by the
        // angle between them.
        up->vx = 0;
        up->vy = 0;
        up->vz = 4096;
        cosine = (normal->vx * up->vx + normal->vy * up->vy + normal->vz * up->vz) / 4096;
        cross->vx = (normal->vy * up->vz - up->vy * normal->vz) / 4096;
        cross->vy = (up->vx * normal->vz - normal->vx * up->vz) / 4096;
        cross->vz = (normal->vx * up->vy - up->vx * normal->vy) / 4096;
        sine = SquareRoot0(cross->vx * cross->vx + cross->vy * cross->vy + cross->vz * cross->vz);
        VectorNormalSS(cross, unit);
        if (!unit->vx && !unit->vy && !unit->vz) {
            transform->rotation[0][0] = 4096;
            transform->rotation[0][1] = 0;
            transform->rotation[0][2] = 0;
            transform->rotation[1][0] = 0;
            transform->rotation[1][1] = 4096;
            transform->rotation[1][2] = 0;
            transform->rotation[2][0] = 0;
            transform->rotation[2][1] = 0;
            transform->rotation[2][2] = 4096;
        } else {
            x = unit->vx;
            y = unit->vy;
            z = unit->vz;
            xx = x * x;
            yy = y * y;
            zz = z * z;
            xy = x * y;
            xz = x * z;
            yz = y * z;
            xs = x * sine;
            ys = y * sine;
            zs = z * sine;
            oneMinusCosine = 4096 - cosine;
            transform->rotation[0][0] = (xx + cosine * ((0x1000000 - xx) / 4096)) / 4096;
            transform->rotation[0][1] = ((xy / 4096) * oneMinusCosine - zs) / 4096;
            transform->rotation[0][2] = ((xz / 4096) * oneMinusCosine + ys) / 4096;
            transform->rotation[1][0] = ((xy / 4096) * oneMinusCosine + zs) / 4096;
            transform->rotation[1][1] = (yy + cosine * ((0x1000000 - yy) / 4096)) / 4096;
            transform->rotation[1][2] = ((yz / 4096) * oneMinusCosine - xs) / 4096;
            transform->rotation[2][0] = ((xz / 4096) * oneMinusCosine - ys) / 4096;
            transform->rotation[2][1] = ((yz / 4096) * oneMinusCosine + xs) / 4096;
            transform->rotation[2][2] = (zz + cosine * ((0x1000000 - zz) / 4096)) / 4096;
        }
        cleared = (FieldModelPart*)(model->modelData + model->partsOffset);
        for (j = 0; j < model->partCount; j++) {
            cleared[j].flags = 0;
        }
        break;
    case 1: {
        SVECTOR* axis = (SVECTOR*)getScratchAddr(128);
        translate = (MATRIX*)getScratchAddr(130);
        rotation = (MATRIX*)getScratchAddr(138);
        inverse = (MATRIX*)getScratchAddr(146);
        clip = (MATRIX*)getScratchAddr(154);
        parts = (FieldModelPart*)(model->modelData + model->partsOffset);
        partMatrices = (MATRIX*)model->partMatrices;
        translate->m[0][0] = translate->m[1][1] = translate->m[2][2] = 4096;
        translate->t[0] = translate->t[1] = translate->t[2] = 0;
        translate->m[0][1] = translate->m[0][2] = translate->m[1][0] = translate->m[1][2] = translate->m[2][0] =
            translate->m[2][1] = 0;
        rotation->t[0] = rotation->t[1] = rotation->t[2] = 0;
        inverse->t[0] = inverse->t[1] = inverse->t[2] = 0;
        axis->vx = transform->normal[0];
        view = (MATRIX*)getScratchAddr(162);
        axis->vy = transform->normal[1];
        axis->vz = transform->normal[2];
        axis->pad = 0;
        for (i = 0; i < model->partCount; i++) {
            translate->t[0] = -transform->origin[0];
            translate->t[1] = -transform->origin[1];
            translate->t[2] = -transform->origin[2];
            rotation->m[0][0] = transform->rotation[0][0];
            rotation->m[0][1] = transform->rotation[0][1];
            rotation->m[0][2] = transform->rotation[0][2];
            rotation->m[1][0] = transform->rotation[1][0];
            rotation->m[1][1] = transform->rotation[1][1];
            rotation->m[1][2] = transform->rotation[1][2];
            rotation->m[2][0] = transform->rotation[2][0];
            rotation->m[2][1] = transform->rotation[2][1];
            rotation->m[2][2] = transform->rotation[2][2];

            // The bone's matrix in the plane's space: moved to the plane's point, then rotated.
            gte_SetRotMatrix(translate);
            gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][0]);
            gte_rtir();
            gte_stclmv(&clip->m[0][0]);
            gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][1]);
            gte_rtir();
            gte_stclmv(&clip->m[0][1]);
            gte_ldclmv(&partMatrices[parts[i].boneIndex].m[0][2]);
            gte_rtir();
            gte_stclmv(&clip->m[0][2]);
            gte_SetTransMatrix(translate);
            gte_ldlv0(partMatrices[parts[i].boneIndex].t);
            gte_rt();
            gte_stlvl(clip->t);
            gte_SetRotMatrix(rotation);
            gte_ldclmv(&clip->m[0][0]);
            gte_rtir();
            gte_stclmv(&clip->m[0][0]);
            gte_ldclmv(&clip->m[0][1]);
            gte_rtir();
            gte_stclmv(&clip->m[0][1]);
            gte_ldclmv(&clip->m[0][2]);
            gte_rtir();
            gte_stclmv(&clip->m[0][2]);
            gte_SetTransMatrix(rotation);
            gte_ldlv0(clip->t);
            gte_rt();
            gte_stlvl(clip->t);

            // Back from the plane's space, then the model's root matrix.
            translate->t[0] = transform->origin[0];
            translate->t[1] = transform->origin[1];
            translate->t[2] = transform->origin[2];
            TransposeMatrix(rotation, inverse);
            gte_SetRotMatrix(partMatrices);
            gte_ldclmv(&translate->m[0][0]);
            gte_rtir();
            gte_stclmv(&view->m[0][0]);
            gte_ldclmv(&translate->m[0][1]);
            gte_rtir();
            gte_stclmv(&view->m[0][1]);
            gte_ldclmv(&translate->m[0][2]);
            gte_rtir();
            gte_stclmv(&view->m[0][2]);
            gte_SetTransMatrix(partMatrices);
            gte_ldlv0(translate->t);
            gte_rt();
            gte_stlvl(view->t);
            gte_SetRotMatrix(view);
            gte_ldclmv(&inverse->m[0][0]);
            gte_rtir();
            gte_stclmv(&view->m[0][0]);
            gte_ldclmv(&inverse->m[0][1]);
            gte_rtir();
            gte_stclmv(&view->m[0][1]);
            gte_ldclmv(&inverse->m[0][2]);
            gte_rtir();
            gte_stclmv(&view->m[0][2]);
            gte_SetTransMatrix(view);
            gte_ldlv0(inverse->t);
            gte_rt();
            gte_stlvl(view->t);
            KawaiRenderClippedPart(&parts[i], axis, clip, view);
        }
        return 0;
    }
    }
    return 1;
}

// The SDK forms of gte_ldsxy3 and gte_ldsz3 (mtc2 straight from the C values), and a read of OTZ
// after AVSZ3, with the nop the original assembler put after mfc2.
#ifdef PLATFORM_PSYZ
#define KAWAI_LOAD_SXY3(a, b, c) (Psyz_GteDataWrite(12, a), Psyz_GteDataWrite(14, c), Psyz_GteDataWrite(13, b))
#define KAWAI_LOAD_SZ3(a, b, c) (Psyz_GteDataWrite(17, a), Psyz_GteDataWrite(18, b), Psyz_GteDataWrite(19, c))
#define KAWAI_READ_OTZ(r) ((r) = Psyz_GteDataRead(7))
#else
#define KAWAI_LOAD_SXY3(a, b, c)                                                                                       \
    __asm__ volatile("mtc2 %0, $12;"                                                                                   \
                     "mtc2 %2, $14;"                                                                                   \
                     "mtc2 %1, $13"                                                                                    \
                     :                                                                                                 \
                     : "r"(a), "r"(b), "r"(c))
#define KAWAI_LOAD_SZ3(a, b, c)                                                                                        \
    __asm__ volatile("mtc2 %0, $17;"                                                                                   \
                     "mtc2 %1, $18;"                                                                                   \
                     "mtc2 %2, $19"                                                                                    \
                     :                                                                                                 \
                     : "r"(a), "r"(b), "r"(c))
#define KAWAI_READ_OTZ(r)                                                                                              \
    __asm__ volatile("mfc2 %0, $7;"                                                                                    \
                     "nop"                                                                                             \
                     : "=r"(r))
#endif

// One vertex of KawaiRenderClippedPart, kept at D_800E01FC: the screen position and depth, and the
// vertex after the first transform, whose z decides whether the polygon is drawn.
typedef struct {
    /* 0x00 */ u32 sxy;
    /* 0x04 */ u32 sz;
    /* 0x08 */ SVECTOR local;
} FieldKawaiClipVertex; // size:0x10

// Draws a part whose vertices on one side of a plane are flattened onto it. The first transform puts
// each vertex in the plane's space, where z is clamped to 0 on the far side (the side flips when
// axis is (0, 0, -4096)). A front-facing polygon is drawn unless all the depths it tests are 0;
// the F4 and G4 loops test only their first three vertices.
void KawaiRenderClippedPart(FieldModelPart* part, SVECTOR* axis, MATRIX* clipMatrix, MATRIX* viewMatrix) {
    OT_TYPE* ot = D_800DF118->ot;
    FieldKawaiClipVertex* vertices;
    u32* data;
    u8* packets;
    u32 counts, count, i;
    s32 flipped;
    s32 clip;
    u32 otz;

    gte_SetRotMatrix(clipMatrix);
    gte_SetTransMatrix(clipMatrix);
    data = (u32*)(part->data + 4);
    count = part->vertexCount;
    vertices = D_800E01FC;
    flipped = axis->vx == 0 && axis->vy == 0 && axis->vz == -4096;
    for (i = 0; i < count; i++) {
        gte_ldv0(data);
        gte_rt();
        data += 2;
        gte_stsv(&vertices[i].local);
        if (flipped) {
            if (vertices[i].local.vz > 0) {
                vertices[i].local.vz = 0;
            }
        } else if (vertices[i].local.vz < 0) {
            vertices[i].local.vz = 0;
        }
    }
    gte_SetRotMatrix(viewMatrix);
    gte_SetTransMatrix(viewMatrix);
    for (i = 0; i < count; i++) {
        gte_ldv0(&vertices[i].local);
        gte_rtps();
        gte_stsxy(&vertices[i].sxy);
        gte_stsz(&vertices[i].sz);
    }

    packets = part->packets;
    if (g_FieldPrimitiveBufferIndex) {
        packets += part->packetBufferSize;
    }
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), data += 6) {
        POLY_GT4* poly = (POLY_GT4*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        FieldKawaiClipVertex* d = &vertices[data[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        *(u32*)&poly->x3 = sxy3;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz && !d->local.vz)) {
            setaddr(poly, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], poly);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), data += 5) {
        POLY_GT3* poly = (POLY_GT3*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz)) {
            setaddr(poly, 0);
        } else {
            KAWAI_LOAD_SZ3(a->sz, b->sz, c->sz);
            gte_avsz3();
            KAWAI_READ_OTZ(otz);
            addPrim(&ot[otz], poly);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), data += 3) {
        POLY_FT4* poly = (POLY_FT4*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        FieldKawaiClipVertex* d = &vertices[data[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        *(u32*)&poly->x3 = sxy3;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz && !d->local.vz)) {
            setaddr(poly, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], poly);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), data += 3) {
        POLY_FT3* poly = (POLY_FT3*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz)) {
            setaddr(poly, 0);
        } else {
            KAWAI_LOAD_SZ3(a->sz, b->sz, c->sz);
            gte_avsz3();
            KAWAI_READ_OTZ(otz);
            addPrim(&ot[otz], poly);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), data += 2) {
        POLY_F3* poly = (POLY_F3*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz)) {
            setaddr(poly, 0);
        } else {
            KAWAI_LOAD_SZ3(a->sz, b->sz, c->sz);
            gte_avsz3();
            KAWAI_READ_OTZ(otz);
            addPrim(&ot[otz], poly);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), data += 2) {
        POLY_F4* poly = (POLY_F4*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        FieldKawaiClipVertex* d = &vertices[data[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        *(u32*)&poly->x3 = sxy3;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz)) {
            setaddr(poly, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], poly);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), data += 4) {
        POLY_G3* poly = (POLY_G3*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz)) {
            setaddr(poly, 0);
        } else {
            KAWAI_LOAD_SZ3(a->sz, b->sz, c->sz);
            gte_avsz3();
            KAWAI_READ_OTZ(otz);
            addPrim(&ot[otz], poly);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), data += 5) {
        POLY_G4* poly = (POLY_G4*)packets;
        FieldKawaiClipVertex* a = &vertices[data[0] & 0xFF];
        FieldKawaiClipVertex* b = &vertices[(data[0] & 0xFF00) >> 8];
        FieldKawaiClipVertex* c = &vertices[(data[0] >> 16) & 0xFF];
        FieldKawaiClipVertex* d = &vertices[data[0] >> 24];
        u32 sxy0 = a->sxy;
        u32 sxy1 = b->sxy;
        u32 sxy2 = c->sxy;
        u32 sxy3 = d->sxy;
        KAWAI_LOAD_SXY3(sxy0, sxy1, sxy2);
        gte_nclip();
        *(u32*)&poly->x0 = sxy0;
        *(u32*)&poly->x1 = sxy1;
        *(u32*)&poly->x2 = sxy2;
        *(u32*)&poly->x3 = sxy3;
        gte_readMAC0(clip);
        if (clip <= 0 || (!a->local.vz && !b->local.vz && !c->local.vz)) {
            setaddr(poly, 0);
        } else {
            addPrim(&ot[(a->sz + b->sz + c->sz + d->sz) >> 4], poly);
        }
    }
}

s32 KawaiDirectionalColorGradient(FieldModelEntry* model, u8* params) {
    FieldModelPart* parts;
    SVECTOR axis;
    u32 count;
    u32 i;
    FieldKawaiGradient* gradient = (FieldKawaiGradient*)g_FieldKawaiParams.slots[params[1]];
    u8 unused[48]; // Unknown locals; preserve the original stack frame.

    switch (params[0]) {
    case 0:
        gradient->values[0] = ((params[3] << 8) | params[2]);
        gradient->values[1] = ((params[5] << 8) | params[4]);
        gradient->values[2] = ((params[7] << 8) | params[6]);
        gradient->values[3] = ((params[9] << 8) | params[8]);
        gradient->values[4] = ((params[11] << 8) | params[10]);
        gradient->values[5] = ((params[13] << 8) | params[12]);
        gradient->values[6] = ((params[15] << 8) | params[14]);
        gradient->values[7] = ((params[17] << 8) | params[16]);
        gradient->flags = params[18];
        // The original reads the flags back as a halfword here.
        if ((*(u16*)&gradient->flags & 0x18) == 0x18) {
            gradient->values[3] = -gradient->values[3];
            gradient->values[7] = -gradient->values[7];
        }
        return 1;
    case 1:
        count = model->partCount;
        KAWAI_GRADIENT_VALUES[0] = gradient->values[0];
        KAWAI_GRADIENT_VALUES[1] = gradient->values[1];
        KAWAI_GRADIENT_VALUES[2] = gradient->values[2];
        KAWAI_GRADIENT_VALUES[3] = gradient->values[3];
        KAWAI_GRADIENT_VALUES[4] = gradient->values[4];
        KAWAI_GRADIENT_VALUES[5] = gradient->values[5];
        KAWAI_GRADIENT_VALUES[6] = gradient->values[6];
        KAWAI_GRADIENT_VALUES[7] = gradient->values[7];
        KAWAI_GRADIENT_FLAGS = gradient->flags;
        parts = (FieldModelPart*)(model->modelData + model->partsOffset);
        for (i = 0; i < count; i++) {
            MATRIX* matrix = (MATRIX*)getScratchAddr(0);
            if (KAWAI_GRADIENT_FLAGS & 0x10) {
                gte_SetRotMatrix(model->partMatrices);
                gte_ldclmv(&((MATRIX*)model->partMatrices)[parts[i].boneIndex].m[0][0]);
                gte_rtir();
                gte_stclmv(&matrix->m[0][0]);
                gte_ldclmv(&((MATRIX*)model->partMatrices)[parts[i].boneIndex].m[0][1]);
                gte_rtir();
                gte_stclmv(&matrix->m[0][1]);
                gte_ldclmv(&((MATRIX*)model->partMatrices)[parts[i].boneIndex].m[0][2]);
                gte_rtir();
                gte_stclmv(&matrix->m[0][2]);
                gte_SetTransMatrix(model->partMatrices);
                gte_ldlv0(((MATRIX*)model->partMatrices)[parts[i].boneIndex].t);
                gte_rt();
                gte_stlvl(matrix->t);
            } else {
                u32* src = (u32*)&((MATRIX*)model->partMatrices)[parts[i].boneIndex];
                u32* dst = (u32*)matrix;

                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                dst[4] = src[4];
                dst[5] = src[5];
                dst[6] = src[6];
                dst[7] = src[7];
            }
            switch (KAWAI_GRADIENT_FLAGS & 0xC) {
            case 0:
                axis.vx = matrix->m[0][0];
                axis.vy = matrix->m[0][1];
                axis.vz = matrix->m[0][2];
                matrix->t[0] -= KAWAI_GRADIENT_VALUES[3];
                gte_ldv0(&axis);
                KAWAI_LOAD_TRANSLATION(matrix->t[0], matrix->t[0], matrix->t[0]);
                break;
            case 4:
                if (!(KAWAI_GRADIENT_FLAGS & 0x10)) {
                    matrix->t[1] = matrix->t[1] - KAWAI_GRADIENT_VALUES[3];
                } else {
                    matrix->m[1][0] = -matrix->m[1][0];
                    matrix->m[1][1] = -matrix->m[1][1];
                    matrix->m[1][2] = -matrix->m[1][2];
                    matrix->t[1] = -matrix->t[1] - KAWAI_GRADIENT_VALUES[3];
                }
                axis.vx = matrix->m[1][0];
                axis.vy = matrix->m[1][1];
                axis.vz = matrix->m[1][2];
                gte_ldv0(&axis);
                KAWAI_LOAD_TRANSLATION(matrix->t[1], matrix->t[1], matrix->t[1]);
                break;
            case 8:
                if (!(KAWAI_GRADIENT_FLAGS & 0x10)) {
                    matrix->t[2] = matrix->t[2] - KAWAI_GRADIENT_VALUES[3];
                } else {
                    matrix->m[2][0] = -matrix->m[2][0];
                    matrix->m[2][1] = -matrix->m[2][1];
                    matrix->m[2][2] = -matrix->m[2][2];
                    matrix->t[2] = -matrix->t[2] - KAWAI_GRADIENT_VALUES[3];
                }
                axis.vx = matrix->m[2][0];
                axis.vy = matrix->m[2][1];
                axis.vz = matrix->m[2][2];
                gte_ldv0(&axis);
                KAWAI_LOAD_TRANSLATION(matrix->t[2], matrix->t[2], matrix->t[2]);
                break;
            }
            KawaiGradientColor(&parts[i]);
        }
        return 0;
    }
    return 1;
}

// Each vertex's place along the gradient axis, kept in the scratchpad by KawaiGradientColor.
typedef struct {
    /* 0x00 */ s32 behind; // the vertex lies behind the gradient start (MAC1 < 0)
    /* 0x04 */ s32 level;  // the depth along the axis, scaled to 0x1000 over the gradient
} FieldKawaiGradientVertex;

#define KAWAI_GRADIENT_VERTICES ((FieldKawaiGradientVertex*)getScratchAddr(0))

// Words 0 to 3 at v (two short vectors) into the GTE_WORK_LOCAL variables w0 to w3: the gradient
// loop loads the next vertices while the GTE works on the current three.
#define KAWAI_PRELOAD_VERTICES(v, w0, w1, w2, w3)                                                                      \
    ((w0) = ((u32*)(v))[0], (w1) = ((u32*)(v))[1], (w2) = ((u32*)(v))[2], (w3) = ((u32*)(v))[3])

// Shades each polygon of a part by the place of its vertices along the gradient axis that
// KawaiDirectionalColorGradient loaded: the rotation matrix holds three vertices, V0 the axis.
void KawaiGradientColor(FieldModelPart* part) {
    FieldKawaiGradientVertex* depths;
    SVECTOR* vertices;
    u8* packets;
    u32* polygons;
    u32 counts;
    u32 count;
    u32 next;
    u32 i;
    u32 j;
    u32 k;
    u32 red;
    u32 vertex;
    u32 indices;
    u32 color;
    s32 mac;
    s32 sum;
    s16 level;
    s16 base;
    s16 range;
    s32 nearR;
    s32 nearG;
    s32 nearB;
    s16 r;
    s16 g;
    s16 b;
    u8 code;
    GTE_WORK_LOCAL(u32, w0, 12); // fixed GTE work register
    GTE_WORK_LOCAL(u32, w1, 13);
    GTE_WORK_LOCAL(u32, w2, 14);
    GTE_WORK_LOCAL(u32, w3, 15);

    depths = KAWAI_GRADIENT_VERTICES;
    count = part->vertexCount;
    base = KAWAI_GRADIENT_VALUES[3];
    range = KAWAI_GRADIENT_VALUES[7] - base;
    KAWAI_PRELOAD_VERTICES(part->data + 4, w0, w1, w2, w3);
    vertices = (SVECTOR*)(part->data + 4);
    for (i = 0; i < count / 3; i++) {
        k = i * 3;
        GTE_WORK_LDRT01(w0, w1, w2, w3);
        next = k * sizeof(SVECTOR);
        GTE_WORK_LDRT2((u8*)vertices + next);
        gte_rtv0tr();
        next += 3 * sizeof(SVECTOR);
        KAWAI_PRELOAD_VERTICES((u8*)vertices + next, w0, w1, w2, w3);
        gte_readMAC1(mac);
        depths[k].behind = (u32)mac >> 31;
        depths[k].level = (mac << 12) / range;
        k++;
        gte_readMAC2(mac);
        depths[k].behind = (u32)mac >> 31;
        depths[k].level = (mac << 12) / range;
        k++;
        gte_readMAC3(mac);
        depths[k].behind = (u32)mac >> 31;
        depths[k].level = (mac << 12) / range;
    }
    for (i = i * 3; i < count; i++) {
        gte_ldsvrtrow0(&vertices[i]);
        gte_rtv0tr();
        gte_readMAC1(mac);
        depths[i].behind = (u32)mac >> 31;
        depths[i].level = (mac << 12) / range;
    }

    packets = part->packets;
    polygons = (u32*)(part->data + part->polygonsOffset);
    if (g_FieldPrimitiveBufferIndex) {
        packets += part->packetBufferSize;
    }
    gte_lddp(16);
    nearR = KAWAI_GRADIENT_VALUES[0] << 4;
    nearG = KAWAI_GRADIENT_VALUES[1] << 4;
    nearB = KAWAI_GRADIENT_VALUES[2] << 4;
    gte_SetFarColor((s32)KAWAI_GRADIENT_VALUES[4], (s32)KAWAI_GRADIENT_VALUES[5], (s32)KAWAI_GRADIENT_VALUES[6]);

    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += 6) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            for (j = 0; j < 4; j++) {
                color = polygons[j + 1];
                if ((s16)depths[(indices >> (j * 8)) & 0xFF].behind) {
                    gte_lddp(depths[(indices >> (j * 8)) & 0xFF].level);
                    gte_ldIR1(nearR);
                    gte_ldIR2(nearG);
                    gte_ldIR3(nearB);
                    gte_intpl();
                    gte_stIR1(r);
                    gte_stIR2(g);
                    gte_stIR3(b);
                    gte_lddp(16);
                    gte_ldMAC1((s32)r);
                    gte_ldMAC2((s32)g);
                    gte_ldMAC3((s32)b);
                    GTE_WORK_LDIRRGB(color);
                    gte_gpl0();
                    gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = color;
                }
            }
            setcode(packets, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += 5) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            for (j = 0; j < 3; j++) {
                color = polygons[j + 1];
                if ((s16)depths[(indices >> (j * 8)) & 0xFF].behind) {
                    gte_lddp(depths[(indices >> (j * 8)) & 0xFF].level);
                    gte_ldIR1(nearR);
                    gte_ldIR2(nearG);
                    gte_ldIR3(nearB);
                    gte_intpl();
                    gte_stIR1(r);
                    gte_stIR2(g);
                    gte_stIR3(b);
                    gte_lddp(16);
                    gte_ldMAC1((s32)r);
                    gte_ldMAC2((s32)g);
                    gte_ldMAC3((s32)b);
                    GTE_WORK_LDIRRGB(color);
                    gte_gpl0();
                    gte_strgb(&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    *(u32*)&packets[j * 12 + KAWAI_PACKET_COLOR_OFFSET] = color;
                }
            }
            setcode(packets, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += 3) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            sum = depths[indices & 0xFF].behind + depths[(indices >> 8) & 0xFF].behind +
                  depths[(indices >> 16) & 0xFF].behind + depths[indices >> 24].behind - 2;
            if (sum) {
                s16 r, g, b;
                gte_lddp(((sum - base) << 12) / range);
                gte_ldIR1(nearR);
                gte_ldIR2(nearG);
                gte_ldIR3(nearB);
                gte_intpl();
                gte_stIR1(r);
                gte_stIR2(g);
                gte_stIR3(b);
                gte_lddp(16);
                gte_ldMAC1((s32)r);
                gte_ldMAC2((s32)g);
                gte_ldMAC3((s32)b);
                color = polygons[1];
                GTE_WORK_LDIRRGB(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode(packets, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += 3) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            level = depths[indices & 0xFF].behind + depths[(indices >> 8) & 0xFF].behind +
                    depths[(indices >> 16) & 0xFF].behind - 2;
            if (level) {
                gte_lddp(((level - base) << 12) / range);
                gte_ldIR1(nearR);
                gte_ldIR2(nearG);
                gte_ldIR3(nearB);
                gte_intpl();
                gte_stIR1(r);
                gte_stIR2(g);
                gte_stIR3(b);
                gte_lddp(16);
                gte_ldMAC1((s32)r);
                gte_ldMAC2((s32)g);
                gte_ldMAC3((s32)b);
                color = polygons[1];
                GTE_WORK_LDIRRGB(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode(packets, code);
        }
    }

    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += 2) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            level = depths[indices & 0xFF].behind + depths[(indices >> 8) & 0xFF].behind +
                    depths[(indices >> 16) & 0xFF].behind - 2;
            if (level) {
                gte_lddp(((level - base) << 12) / range);
                gte_ldIR1(nearR);
                gte_ldIR2(nearG);
                gte_ldIR3(nearB);
                gte_intpl();
                gte_stIR1(r);
                gte_stIR2(g);
                gte_stIR3(b);
                gte_lddp(16);
                gte_ldMAC1((s32)r);
                gte_ldMAC2((s32)g);
                gte_ldMAC3((s32)b);
                color = polygons[1];
                GTE_WORK_LDIRRGB(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode(packets, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += 2) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            level = depths[indices & 0xFF].behind + depths[(indices >> 8) & 0xFF].behind +
                    depths[(indices >> 16) & 0xFF].behind + depths[indices >> 24].behind - 2;
            if (level) {
                gte_lddp(((level - base) << 12) / range);
                gte_ldIR1(nearR);
                gte_ldIR2(nearG);
                gte_ldIR3(nearB);
                gte_intpl();
                gte_stIR1(r);
                gte_stIR2(g);
                gte_stIR3(b);
                gte_lddp(16);
                gte_ldMAC1((s32)r);
                gte_ldMAC2((s32)g);
                gte_ldMAC3((s32)b);
                color = polygons[1];
                GTE_WORK_LDIRRGB(color);
                gte_gpl0();
                gte_strgb(&packets[KAWAI_PACKET_COLOR_OFFSET]);
            } else {
                *(u32*)&packets[KAWAI_PACKET_COLOR_OFFSET] = polygons[1];
            }
            setcode(packets, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += 4) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            for (j = 0; j < 3; j++) {
                vertex = indices & 0xFF;
                indices >>= 8;
                if ((s16)depths[vertex].behind) {
                    gte_lddp(depths[vertex].level);
                    gte_ldIR1(nearR);
                    gte_ldIR2(nearG);
                    gte_ldIR3(nearB);
                    gte_intpl();
                    color = polygons[j + 1];
                    red = (color << 4) & 0xFF0;
                    gte_lddp(1);
                    KAWAI_LOAD_COLOR_OFFSETS(red, (color >> 4) & 0xFF0, (color >> 12) & 0xFF0);
                    gte_gpl0();
                    gte_strgb(&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    color = polygons[j + 1];
                    *(u32*)&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET] = color;
                }
            }
            setcode(packets, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += 5) {
        if (*(u32*)packets << 8) {
            indices = polygons[0];
            code = getcode(packets);
            for (j = 0; j < 4; j++) {
                vertex = indices & 0xFF;
                indices >>= 8;
                if ((s16)depths[vertex].behind) {
                    gte_lddp(depths[vertex].level);
                    gte_ldIR1(nearR);
                    gte_ldIR2(nearG);
                    gte_ldIR3(nearB);
                    gte_intpl();
                    color = polygons[j + 1];
                    gte_lddp(1);
                    gte_ldMAC1((color << 4) & 0xFF0);
                    gte_ldMAC2((color >> 4) & 0xFF0);
                    gte_ldMAC3((color >> 12) & 0xFF0);
                    gte_gpl0();
                    gte_strgb(&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET]);
                } else {
                    color = polygons[j + 1];
                    *(u32*)&packets[j * 8 + KAWAI_PACKET_COLOR_OFFSET] = color;
                }
            }
            setcode(packets, code);
        }
    }
}

s32 KawaiAnimatedPointLight(FieldModelEntry* model, u8* params) {
    FieldModelPart* parts;
    FieldModelPart* modelParts;
    MATRIX* partMatrices;
    SVECTOR* position;
    SVECTOR* output;
    MATRIX* matrix;
    u8* lightParams;
    s32 factor;
    s32 intensity;
    s32 i;
    s32 j;
    u8 unused[64]; // Unknown locals; preserve the original stack frame.
    FieldKawaiPointLight* light = (FieldKawaiPointLight*)g_FieldKawaiParams.slots[params[1]];

    switch (params[0]) {
    case 0:
        modelParts = (FieldModelPart*)(model->modelData + model->partsOffset);
        for (j = 0; j < model->partCount; j++) {
            modelParts[j].flags = 0;
        }
        light->angle = 0;
        light->timer = 0;
        light->phase = 0;
        light->color[0] = 0;
        light->color[1] = 0;
        light->color[2] = 0;
        light->speed = 0x10;
        light->duration = 100;
        light->intensity = 0x800;
        light->shiftX = 4;
        light->shiftY = 4;
        light->shiftZ = 5;
        light->zShift = 0;
        light->zOffset = 0;
        if (model->partCount == 1) {
            if (modelParts[0].vertexCount == 0x36 && modelParts[0].polyG4Count == 0x30) {
                light->speed = 0x20;
                light->intensity = 0x400;
                light->duration = 0x10;
                light->shiftZ = 9;
            } else if (modelParts[0].vertexCount == 0x1E && modelParts[0].polyG4Count >= 0x1B) {
                light->intensity = 0x200;
                light->shiftX = 7;
                light->shiftY = 7;
                light->shiftZ = 6;
                light->zOffset = 0x10;
            } else if ((modelParts[0].vertexCount == 0x22 &&
                        (modelParts[0].polyG3Count == 0x3E || modelParts[0].polyG3Count == 0x3F ||
                         modelParts[0].polyG3Count == 0x3B)) ||
                       (modelParts[0].vertexCount == 0x21 && modelParts[0].polyG3Count == 0x36)) {
                light->intensity = 0xE0;
                light->shiftX = 6;
                light->shiftY = 6;
                light->shiftZ = 7;
            } else if (modelParts[0].vertexCount == 0x48 && modelParts[0].polyG3Count == 0x8C) {
                light->speed = 0x20;
            } else if (modelParts[0].vertexCount == 0x28 && modelParts[0].polyG3Count == 0x24) {
                light->speed = 0xC;
                light->intensity = 0x400;
                light->shiftX = 7;
                light->shiftY = 7;
                light->shiftZ = 7;
            }
        } else if (model->partCount == 4) {
            if (modelParts[0].vertexCount == 0x18 && modelParts[1].vertexCount == 0x20) {
                light->speed = 0x18;
                light->intensity = 0x400;
                light->shiftX = 5;
                light->shiftY = 5;
                light->shiftZ = 6;
                light->zOffset = 0x28;
            } else if (modelParts[0].vertexCount == 0x10 && modelParts[1].vertexCount == 0x22) {
                light->speed = 0x10;
                light->intensity = 0x400;
                light->shiftX = 6;
                light->shiftY = 6;
                light->shiftZ = 5;
                light->zOffset = 0x10;
            } else if (modelParts[0].vertexCount == 0x24 && modelParts[1].vertexCount == 0x24) {
                light->speed = 8;
                light->intensity = 0x800;
                light->shiftX = 6;
                light->shiftY = 6;
                light->shiftZ = 5;
                light->zOffset = 0x40;
            }
        } else if (model->partCount == 2 || model->partCount == 3) {
            light->speed = 0x18;
            light->intensity = 0x400;
            light->shiftX = 5;
            light->shiftY = 5;
            light->shiftZ = 5;
            light->zOffset = 0x10;
        }
        return 1;
    case 1:
        lightParams = g_FieldKawaiParams.params;
        if (!model->flags) {
            return 0;
        }
        parts = (FieldModelPart*)(model->modelData + model->partsOffset);
        partMatrices = (MATRIX*)model->partMatrices;
        for (i = 0; i < model->partCount; i++) {
            gte_SetRotMatrix(&partMatrices[parts[i].boneIndex]);
            gte_SetTransMatrix(&partMatrices[parts[i].boneIndex]);
            FieldModelAddToRender(&parts[i]);
        }
        position = (SVECTOR*)getScratchAddr(128);
        output = (SVECTOR*)getScratchAddr(130);
        matrix = (MATRIX*)getScratchAddr(132);
        if ((s16)model->scale > 512) {
            factor = (s16)model->scale / 512;
        } else {
            factor = 1;
        }
        position->vx = (D_800DF120[(u8)light->angle][1] >> light->shiftX) * factor;
        position->vy = (-D_800DF120[(u8)light->angle][0] >> light->shiftY) * factor;
        position->vz =
            ((D_800DF120[(light->angle >> light->zShift) & 0xFF][0] >> light->shiftZ) + light->zOffset) * factor;
        position->vx += model->translationX;
        position->vy += model->translationY;
        position->vz += model->translationZ;
        matrix->m[0][0] = (params[3] << 8) | params[2];
        matrix->m[0][1] = (params[5] << 8) | params[4];
        matrix->m[0][2] = (params[7] << 8) | params[6];
        matrix->m[1][0] = (params[9] << 8) | params[8];
        matrix->m[1][1] = (params[11] << 8) | params[10];
        matrix->m[1][2] = (params[13] << 8) | params[12];
        matrix->m[2][0] = (params[15] << 8) | params[14];
        matrix->m[2][1] = (params[17] << 8) | params[16];
        matrix->m[2][2] = (params[19] << 8) | params[18];
        matrix->t[0] = (params[23] << 24) | ((params[22] << 16) & 0xFF0000) | (params[21] << 8) | params[20];
        matrix->t[1] = (params[27] << 24) | ((params[26] << 16) & 0xFF0000) | (params[25] << 8) | params[24];
        matrix->t[2] = (params[31] << 24) | ((params[30] << 16) & 0xFF0000) | (params[29] << 8) | params[28];
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv0(position);
        gte_rt();
        gte_stsv(output);
        intensity = light->intensity * factor;
        lightParams[0] = output->vx;
        lightParams[1] = output->vx >> 8;
        lightParams[2] = output->vy;
        lightParams[3] = output->vy >> 8;
        lightParams[4] = output->vz;
        lightParams[5] = output->vz >> 8;
        lightParams[6] = intensity;
        lightParams[7] = intensity >> 8;
        lightParams[8] = light->color[0];
        lightParams[9] = light->color[0] >> 8;
        lightParams[10] = light->color[1];
        lightParams[11] = light->color[1] >> 8;
        lightParams[12] = light->color[2];
        lightParams[13] = light->color[2] >> 8;
        lightParams[14] = 0xC0;
        lightParams[15] = 0;
        lightParams[16] = 0xC0;
        lightParams[17] = 0;
        lightParams[18] = 0xC0;
        lightParams[19] = 0;
        for (i = 0; i < model->partCount; i++) {
            parts[i].flags = 1;
        }
        if (model->partCount == 4) {
            if (parts[0].vertexCount == 0x18 && parts[1].vertexCount == 0x20) {
                parts[3].flags = 0;
                parts[0].flags = 0;
            } else if (parts[0].vertexCount == 0x10 && parts[1].vertexCount == 0x22) {
                parts[2].flags = 0;
                parts[0].flags = 0;
            } else if (parts[0].vertexCount == 0x24 && parts[1].vertexCount == 0x24) {
                parts[1].flags = 0;
                parts[0].flags = 0;
            }
        }
        KawaiSetLightingToModelPkts(model, lightParams);
        for (i = 0; i < model->partCount; i++) {
            parts[i].flags = 0;
        }
        switch (light->phase) {
        case 0:
            if (++light->timer >= light->duration) {
                light->color[0] = 0x400;
                light->color[1] = 0x400;
                light->color[2] = 0x400;
                light->angle = 0;
                light->phase = 1;
            }
            break;
        case 1:
            light->angle += light->speed;
            if (light->angle >= 0x120) {
                light->timer = 0;
                light->color[0] = 0;
                light->color[1] = 0;
                light->color[2] = 0;
                light->phase = 2;
            }
            break;
        case 2:
            if (++light->timer >= 10) {
                light->color[0] = 0x400;
                light->color[1] = 0x400;
                light->color[2] = 0x400;
                light->angle = 0;
                light->phase = 3;
            }
            break;
        case 3:
            light->angle += light->speed;
            if (light->angle >= 0x120) {
                light->timer = 0;
                light->color[0] = 0;
                light->color[1] = 0;
                light->color[2] = 0;
                light->phase = 0;
            }
            break;
        }
        return 0;
    }
    return 0;
}
