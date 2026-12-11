//! PSYQ=3.5
#include <game.h>

// Much of the drawing writes its primitives as PS1 words: word n after the
// tag, and a primitive of n words. A PSY-Z tag is two words, so natively word
// n is word n + 1 and a primitive is one word longer; SNOBO_TAG writes the
// PS1 tag word as PSY-Z's two. The PS1 expressions are the same.
#ifdef PLATFORM_PSYZ
#define SNOBO_W(n) ((n) + 1)
#define SNOBO_N(n) ((n) + 1)
#define SNOBO_TAG(p, word) PSYZ_TAG_WORD(p, word)
#else
#define SNOBO_W(n) (n)
#define SNOBO_N(n) (n)
#define SNOBO_TAG(p, word) ((p)[0] = (word))
#endif

extern u8 D_800B84F0[];
s32 func_800AA140(s32 target, s32 angle, s32 step);

// Rotation matrices in the pose buffer have no translation and occupy 20 bytes.
typedef struct {
    s16 m[3][3];
    s16 pad;
} SnoboRotation;

typedef struct {
    MATRIX* unk0;
    MATRIX* unk4;
    MATRIX* unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} SnoboBone;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SnoboPart;

typedef struct {
    /* 0x000 */ SnoboRotation unk0[21];
    /* 0x1A4 */ SVECTOR unk1A4[21];
    /* 0x24C */ SVECTOR unk24C[21];
    /* 0x2F4 */ MATRIX unk2F4;
    /* 0x314 */ MATRIX unk314;
    /* 0x334 */ MATRIX unk334;
    /* 0x354 */ SnoboRotation unk354;
    /* 0x368 */ SnoboRotation unk368;
    /* 0x37C */ VECTOR unk37C;
    /* 0x38C */ SVECTOR unk38C;
    /* 0x394 */ SnoboBone* unk394;
    /* 0x398 */ SnoboPart* unk398;
    /* 0x39C */ u8 unk39C[4];
    /* 0x3A0 */ s16 unk3A0;
} SnoboPoseWork;

extern s16 D_800DF404[];
extern s16 D_800B8480[6];
extern SnoboBone* D_800DF40C[];
extern SnoboPart* D_800DF5A0[];

// One model to draw this frame: its matrix, how much of the matrix to load,
// and the three words that go to the scratchpad.
typedef struct {
    /* 0x00 */ MATRIX unk0;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
} SnoboTmdEntry; // size:0x2C

extern u8 D_800D1DB6;
extern s16 D_800DDFF4[];
extern s16 D_80105384;
extern SnoboTmdEntry D_801053B8[];

typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 rows;
    /* 0x06 */ s16 width;
    /* 0x08 */ s16 shift;
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ u8** text;
} SnoboMenu;

extern SnoboMenu D_800DF61C[];

typedef struct {
    u8 cursor[4];
    u8 best[8];
    u8 total[8];
    u8 balloon[8];
    u8 time[8];
    u8 technique[12];
    u8 score4[8];
    u8 score3[8];
    u8 score2[8];
    u8 score1[8];
    u8 score0[8];
} SnoboMenuText;

typedef struct {
    /* 0x00 */ s32 vx;
    /* 0x04 */ s32 vy;
    /* 0x08 */ s32 vz;
} SnoboPoint; // size:0xC

// Object drawing uses the scratchpad matrix at 0x44 and the player position at 0x29C.
typedef struct {
    /* 0x000 */ u8 unk0[2];
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3[0x15];
    /* 0x018 */ SnoboPoint unk18;
    /* 0x024 */ s16 unk24;
    /* 0x026 */ u8 unk26[0x1E];
    /* 0x044 */ MATRIX unk44;
    /* 0x064 */ u8 unk64[0x20];
    /* 0x084 */ MATRIX unk84;
    /* 0x0A4 */ u8 unkA4[0x1F8];
    /* 0x29C */ VECTOR unk29C;
} SnoboObjectWork;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ u8* unk8;
    /* 0x0C */ u8* unkC;
    /* 0x10 */ u8* unk10;
    /* 0x14 */ u32* unk14;
    /* 0x18 */ s16* unk18;
    /* 0x1C */ SnoboPoint* unk1C;
} SnoboNode; // size:0x20

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ SnoboNode* unk10;
    /* 0x14 */ MATRIX unk14;
    /* 0x34 */ SVECTOR unk34;
    /* 0x3C */ struct SnoboSection* unk3C;
    /* 0x40 */ VECTOR unk40;
    /* 0x50 */ VECTOR unk50;
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
} SnoboUnit;

// The player. Most of its fields past 0x44 are not mapped.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ VECTOR unk24;
    /* 0x34 */ VECTOR unk34;
    /* 0x44 */ VECTOR unk44;
    /* 0x54 */ u8 unk54[8];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ u8 unk62[2];
    /* 0x64 */ s16 unk64;
    /* 0x66 */ s16 unk66;
    /* 0x68 */ s16 unk68;
    /* 0x6A */ u8 unk6A[2];
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ u8 unk6E[2];
    /* 0x70 */ s16 unk70;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ u8 unk7A[0x12];
    /* 0x8C */ s16 unk8C;
    /* 0x8E */ s16 unk8E;
    /* 0x90 */ s16 unk90;
    /* 0x92 */ u8 unk92[6];
    /* 0x98 */ MATRIX unk98;
} SnoboPlayer; // size:0xB8

// The four small structs below hold one known member each. The code reads
// these globals as struct members (the address form and the instruction order
// show it); how far each struct runs is not known yet.
typedef struct {
    /* 0x00 */ s32 unk0;
} SnoboFade;

typedef struct {
    /* 0x00 */ u32 unk0;
} SnoboClock;

typedef struct {
    /* 0x00 */ u32 unk0;
} SnoboRecord;

typedef struct {
    /* 0x00 */ s16 unk0;
} SnoboScore;

// One known member, like the small structs at the top of the file.
typedef struct {
    /* 0x00 */ s16 unk0;
} SnoboHeading;

extern SnoboHeading D_80106A2C;

typedef SnoboNode SnoboCourse;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32* unk8;
    /* 0x0C */ s32 unkC;
} SnoboGhost; // size:0x10

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ VECTOR unkC;
    /* 0x1C */ VECTOR unk1C;
} SnoboDrawEntry; // size:0x2C

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 unk6[6];
    /* 0x0C */ u32 unkC[2];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ SnoboPoint unk18;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u8 unk2A[4];
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ SnoboCourse* unk38;
    /* 0x3C */ struct SnoboSection* unk3C;
    /* 0x40 */ SnoboPoint* unk40;
    /* 0x44 */ VECTOR unk44;
    /* 0x54 */ VECTOR unk54;
    /* 0x64 */ MATRIX unk64;
    /* 0x84 */ MATRIX unk84;
    /* 0xA4 */ s32 unkA4[49];
    /* 0x168 */ s32 unk168[13];
    /* 0x19C */ s32 unk19C[49];
    /* 0x260 */ s32 unk260[2];
    /* 0x268 */ s32 unk268[13];
    /* 0x29C */ s32 unk29C[49];
    /* 0x360 */ s32 unk360[2];
    /* 0x368 */ s32 unk368[13];
    /* 0x39C */ OT_TYPE* unk39C;
    /* 0x3A0 */ u8* unk3A0;
    /* 0x3A4 */ SVECTOR unk3A4;
} SnoboDrawList;

extern u16 D_801053B4;
extern u16 D_801069D4;
extern u16 D_801069BC;
extern s16 D_80105388;

void func_800ACB2C(void);
void func_800B3B14(void);
void func_800B3BB4(void);
void func_800A80C4(void);
void func_800AB494(void);

extern s32 D_800B8260;
extern s32 D_800B8264;
extern s32 D_800B8268;
extern s32 D_800B826C;
extern s32 D_800B8270;
extern s32 D_800B8274;
extern DRAWENV D_800B8278[2];
extern DISPENV D_800B8330[2];
extern s16 D_800B835C[];
extern s32 D_800B837C;
extern SnoboGhost D_800B83A4[];
extern s32 D_800B83F0[];
extern SnoboNode D_800C824C[];
extern SnoboPlayer D_800DDE64;
extern u8 D_800E1944;
extern void (*D_800E194C)(void);
extern s32 D_800E1950;
extern u8 D_800E1954[2][0xD000];
extern OT_TYPE D_800FB954[2][0x1000];
extern s32 D_80103954;
extern s16 D_8010398C;
extern SnoboDrawEntry D_80103994[];
extern u16 D_8010537C;
extern OT_TYPE* D_80105380;
extern u8* D_8010538C;
extern SnoboScore D_80105396;
extern s32 D_8010539C;
extern s32 D_801053A0;
extern s32 D_801053A8;
extern s32 D_801053AC;
extern s32 D_801053B0;
extern SnoboRecord D_801069C0[3];
extern s16 D_801069CC;
extern s16 D_801069D0;
extern s16 D_80106A28;
extern s16 D_80106A30;
extern s16 D_80106A5C;
extern VECTOR D_80106A60;
extern u8 D_80106AF4[3];
extern SnoboCourse* D_80106AF8;
extern SnoboClock D_80106AFC;
extern u8 D_80106B4C;
extern s16 D_80106B50;
extern VECTOR D_80106B54;
extern s16 D_80106B64;
extern s16 D_80106B66;
extern s16 D_80106B68;

void func_800A0654(void);
void func_800A06CC(void);
void func_800A1718(void);
void func_800A1CC4(void);
void func_800A1DBC(void);
void func_800A1E30(void);
void func_800A2EF0(s32 node, s32 index, s32 state);
s32 func_800A4B78(SVECTOR* pos, struct SnoboSection* section, SnoboUnit* unit);
s32 func_800A4E60(SnoboUnit* unit);
s32 func_800A53A0(SnoboUnit* unit);
s32 func_800A5744();
void func_800A7030(s32 level, OT_TYPE* ot);
void func_800A71E0(s32 color, OT_TYPE* ot);
void func_800AA188(SnoboPlayer* player, s32 angle);
void func_800ACF90(void* arg);
void func_800B3B44(s32 point);

extern RECT D_800B83E8;
extern s16 D_80103984;
extern s16 D_801069B8;
extern s32 D_80106A70;

long SetSp(long sp);
void func_800A05FC(void);
void func_800A1EB4(void);
void func_800A1F58(void);
void func_800A1FA0(void);
void func_800A2050(void);
void func_800A20A0(void);
void func_800A2194(void);
void func_800A235C(void);
void func_800A23DC(void);
u8* func_800AD00C(void* tmd, OT_TYPE* ot, u8* prim);

void func_800A0448(void) {
    func_800A1F58();
    func_800A1FA0();
    func_800A2050();
    func_800A20A0();
    D_800E1950 = 0;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    ClearImage(&D_800B83E8, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    D_800E1944 = 1;
    D_80103984 = 1;
    D_800E194C = func_800A05FC;
    switch (Savemap.memory_bank_3[0x7F]) {
    case 2:
        D_801069B8 = 1;
        break;
    case 8:
        D_801069B8 = 2;
        break;
    default:
        D_801069B8 = 0;
        break;
    }
    while (D_800E1944 != 0) {
        func_800A1EB4();
        func_800A235C();
        D_800E194C();
        D_80106A70 = SetSp(0x1F8003FC);
        D_8010538C = func_800AD00C((void*)0x80178000, D_80105380, D_8010538C);
        SetSp(D_80106A70);
        func_800A23DC();
        SystemCdromReadChain();
        D_8010537C++;
    }
    func_800A2194();
    func_800A1CC4();
}

void func_800A05FC(void) {
    func_800A1CC4();
    func_800A1E30();
    func_800A2EF0(0, 0, 0x10);
    func_800A71E0(0, D_80105380);
    D_800E194C = func_800A0654;
}

void func_800A0654(void) {
    u8 level = ((SnoboFade*)&D_80103954)->unk0;

    func_800A71E0((level << 16) | (level << 8) | level, D_80105380);
    ((SnoboFade*)&D_80103954)->unk0 += 4;
    if (((SnoboFade*)&D_80103954)->unk0 >= 0x100) {
        ((SnoboFade*)&D_80103954)->unk0 = 0;
        D_800E194C = func_800A06CC;
    }
}

// The camera angles and its distance from the player.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} SnoboCamera;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ SVECTOR unk10;
    /* 0x18 */ u8 unk18[8];
    /* 0x20 */ VECTOR unk20;
    /* 0x30 */ u8 unk30[0x10];
    /* 0x40 */ MATRIX unk40;
    /* 0x60 */ MATRIX unk60;
} SnoboView;

extern SnoboCamera D_800B8384;
extern SnoboCamera D_800B8394;
extern SVECTOR D_80103974;

void func_800A0910(void);
void func_800A2560(void);
void func_800A2664(void);
void func_800A32C8(s32 back, s32 count);
void func_800A4870(VECTOR* pos, VECTOR* next);
void func_800A66D0(SnoboView* view);
void func_800A6E18(void);
void func_800A7108(s32 level, OT_TYPE* ot);
void func_800A80E8(s32 slot);
void func_800A8100(SVECTOR* position, SnoboView* view, s32 update, s32 draw);

void func_800A06CC(void) {
    s32 frame;

    if (D_801053B0 & 0x800) {
        func_800A80E8(0);
        D_80103954 = 0xFF;
    }
    frame = ++((SnoboFade*)&D_80103954)->unk0;
    if (frame < 0x80) {
        func_800A7108(0x100 - frame * 2, D_80105380);
    }
    if (frame < 0x100) {
        D_800B8384.unk0 = ((frame * 0x60) >> 8) - 0x20;
        D_800B8384.unk2 = 0x1000 - ((frame * 0x800) >> 8);
        D_800B8384.unk4 = 0;
        D_800B8384.unk8 = 0;
        D_800B8384.unkA = ((frame * 0x40) >> 8) + 0x40;
        D_800B8384.unkC = ((frame * 0xE0) >> 8) + 0x60;
    } else {
        D_800B8384 = D_800B8394;
    }
    func_800A4870(&D_800DDE64.unk24, &D_800DDE64.unk24);
    func_800A2560();
    func_800A66D0((SnoboView*)0x1F800000);
    func_800A32C8(1, 2);
    D_80103974.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    D_80103974.vy = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy;
    D_80103974.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
    func_800A8100(&D_80103974, (void*)0x1F800000, 1, 1);
    func_800A6E18();
    func_800A2664();
    if ((u8)D_800DDE64.unkC != 0x10 && ((SnoboFade*)&D_80103954)->unk0 > 0x100) {
        D_800E194C = func_800A0910;
        ((SnoboFade*)&D_80103954)->unk0 = 0;
    }
}

// The scratchpad at 0x1F800000. The text panels keep the number of rows that
// show, the colour of the current row and the frame that func_800AC580 draws
// behind the text. The object handlers get it as their second argument and
// turn a vector with the matrix.
typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ u8 unk8[0x3C];
    /* 0x044 */ MATRIX unk44;
    /* 0x064 */ u8 unk64[0x1C];
    /* 0x080 */ s16 unk80;
    /* 0x082 */ s16 unk82;
    /* 0x084 */ s16 unk84;
    /* 0x086 */ s16 unk86;
    /* 0x088 */ u8 unk88[0x31C];
    /* 0x3A4 */ SVECTOR unk3A4;
} SnoboScratch;

void func_800AC580(SnoboScratch* panel, s32 height, OT_TYPE* ot);

extern s32 D_800B8380;
extern SVECTOR D_800E18F4;
extern u8 D_800E1948;
extern s32 D_80103960;
// While this is set, most of the object functions make no object.
extern s16 D_801053A4;
// Set when a course point has picked the course.
extern u8 D_80105398;
extern s16 D_801069F8;
extern MATRIX D_801069FC;

void func_800A0C44(void);
void func_800A0FC0(void);
void func_800A19C4(void);
void func_800A2490(void);
void func_800A25B0(void);
void func_800A2740(void);
void func_800A29BC(void);
void func_800A2AE8(void);
void func_800A738C(s32 arg0, s32* arg1);
void func_800ACB5C(SnoboPlayer* player);
void func_800ACCBC(SnoboPlayer* player, MATRIX* matrix, SnoboView* view, s32 update);

// One frame of the run: the player, the course, the objects and the sound.
// At the goal it stops the music and goes on to func_800A0FC0.
void func_800A0910(void) {
    s32 better;
    s32* flag;
    u32 record;

    func_800A2490();
    func_800A0C44();
    D_80106B50 = D_80106A5C == 0;
    if (D_80106B50 != 0) {
        func_800A19C4();
    }
    D_800E18F4.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    D_800E18F4.vy = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy;
    D_800E18F4.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
    func_800A32C8(1, D_80106AF8->unk10[D_801069CC] + 1);
    if (D_80106B50 != 0) {
        func_800A25B0();
    }
    D_80106A70 = SetSp(0x1F8003FC);
    func_800A8100(&D_800E18F4, (void*)0x1F800000, D_80106B50, 1);
    SetSp(D_80106A70);
    if (D_80106B50 != 0) {
        if (D_801069F8-- < 0 && D_800DDE64.unk12 < 4) {
            func_800ACB5C(&D_800DDE64);
            D_801069F8 = 8;
        }
        if (!(D_801053A4 & D_80103984)) {
            func_800ACCBC(&D_800DDE64, &D_801069FC, (SnoboView*)0x1F800000, D_80106B50);
        }
    }
    if (D_801053A4 != 0) {
        func_800A2740();
        func_800A29BC();
        func_800A2AE8();
    }
    better = 0;
    if (D_80106AF8->unkC[D_801069CC] & 0x80) {
        D_80105398 = 0;
        ((SnoboFade*)&D_80103954)->unk0 = 0;
        // The next word is D_80103958. Retail builds its address from this one.
        flag = &D_80103954 + 1;
        if (D_801053A4 != 0) {
            record = D_801069C0[D_80106A28 - 1].unk0;
            if (record != 0) {
                better = D_80106AFC.unk0 < record;
            }
        }
        *flag = better;
        func_800A738C(better, flag);
        D_80103960 = 0x10;
        D_800E1948 = 1;
        D_800E194C = func_800A0FC0;
        g_AkaoCmd.opcode = AKAO_SET_TEMPO_AND_PITCH;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
        g_AkaoCmd.params[0] = D_800B8380 + 0x801F8000;
        AkaoExec();
    }
    func_800A6E18();
    func_800A2664();
}

extern s16 D_80103980;
extern s16 D_800E18FC;
extern s16 D_800B83E4;

void func_800A1544(void);
void func_800A1670(void);
void func_800AB9AC(s32 index, s32 selected);

void func_800A0C44(void) {
    s16 menu;
    s16 last;
    s32 selection;

    if (D_80106A5C == 0) {
        if (D_801053B0 & 0x800) {
            D_80106A5C = 1;
            if (D_801053A4 != 0) {
                D_800E18FC = D_80103980 = 1;
            } else {
                D_800E18FC = D_80103980 = 0;
            }
            g_AkaoCmd.opcode = 0x99;
            AkaoExec();
        }
    } else {
        if (D_801053B0 & 0x1000) {
            selection = (u16)D_800E18FC;
            D_800E18FC = selection - 1;
        }
        if (D_801053B0 & 0x4000) {
            selection = (u16)D_800E18FC;
            D_800E18FC = selection + 1;
        }
        switch (D_80103980) {
        case 0:
            menu = 1;
            last = 2;
            break;
        case 1:
            menu = 2;
            last = 3;
            break;
        case 2:
            if (D_801069C0[0].unk0 > 0x53FFFF) {
                menu = 3;
                last = 2;
            } else {
                menu = 4;
                last = 3;
            }
            break;
        case 3:
            menu = 5;
            last = 1;
            break;
        case 4:
            menu = 6;
            last = 1;
            break;
        }
        if ((s16)D_800E18FC < 0) {
            D_800E18FC = 0;
        }
        if ((s16)D_800E18FC > last) {
            D_800E18FC = last;
        }
        func_800AB9AC(menu, (s16)D_800E18FC);
        switch (D_80103980) {
        case 0:
        case 1:
            if (D_801053B0 & 0x820) {
                if (D_80103980 != 0) {
                    selection = (u16)D_800E18FC;
                    D_800E18FC = selection - 1;
                }
                switch ((s16)D_800E18FC) {
                case -1:
                    D_80103980 = 4;
                    D_800E18FC = 0;
                    break;
                case 0:
                    D_80106A5C = 0;
                    break;
                case 1:
                    D_800E194C = func_800A1544;
                    D_80106A5C = 0;
                    break;
                case 2:
                    D_800E194C = func_800A1670;
                    D_80106A5C = 0;
                    break;
                }
            }
            break;
        case 2:
            D_800B83E4 = D_800E18FC;
            if (D_801053B0 & 0x820) {
                D_80106A5C = 0;
            }
            break;
        case 3:
            D_80103984 = D_800E18FC;
            if (D_801053B0 & 0x820) {
                D_80106A5C = 0;
            }
            break;
        case 4:
            if (D_801053B0 & 0x820) {
                if ((s16)D_800E18FC != 0) {
                    D_80103980 = 3;
                    D_800E18FC = D_80103984;
                } else {
                    D_80103980 = 2;
                    D_800E18FC = D_800B83E4;
                }
            }
            break;
        }
        if (D_80106A5C == 0) {
            g_AkaoCmd.opcode = 0x98;
            AkaoExec();
        }
    }
}

// The camera's rotation angles, then the player's place seen from the course.
typedef struct {
    /* 0x00 */ SVECTOR unk0;
    /* 0x08 */ SVECTOR unk8;
} SnoboCameraWork;

extern SnoboCameraWork D_80103D04;

extern s32 D_80103958;
extern s32 D_80103964;
extern s32 D_80103968;

void func_800A10B4(void);
void func_800A1194(void);
void func_800A1280(void);
void func_800A13C8(void);
void func_800A1874(void);
void func_800A21FC(void);
s32 func_800A2294(void);
void func_800A7258(void);
s32 func_800A7758(void);
void func_800ABC54(s32 frame);
void func_800ABF3C(SnoboScratch* panel, s32 time, OT_TYPE* ot);

void func_800A0FC0(void) {
    switch ((u8)D_800DDE64.unkC) {
    case 1:
    case 2:
    case 17:
    case 18:
    case 22:
        D_800DDE64.unkC = 0x1C;
        break;
    case 19:
    case 20:
    case 21:
    case 25:
        D_800DDE64.unkC = 0;
        break;
    }
    if (D_80103958 != 0) {
        func_800ABC54(D_80103960++);
    }
    D_801053B0 = 0;
    D_801053A0 = 0;
    func_800A1718();
    D_80103954++;
    if ((u8)D_800DDE64.unkC == 0) {
        D_80103D04.unk0.pad = 0;
        func_800A7258();
        D_800E194C = func_800A10B4;
    }
}

void func_800A10B4(void) {
    void (*next)(void);

    if (D_80103958 != 0) {
        func_800ABC54(D_80103960++);
    }
    D_801053B0 = 0;
    D_801053A0 = 0;
    func_800A1874();
    if (D_80103954++ >= 0xF1) {
        D_80103954 = 0;
        if (D_801053A4 != 0) {
            D_80103964 = func_800A2294();
        } else {
            func_800A21FC();
        }
        next = func_800A1194;
        if (D_801053A4 != 0) {
            next = func_800A1280;
        }
        D_800E194C = next;
    }
}

extern SnoboFade D_8010395C;

void func_800A1194(void) {
    func_800ABF3C((void*)0x1F800000, ((SnoboFade*)&D_80103954)->unk0, D_80105380 + 1);
    D_801053B0 = 0;
    D_801053A0 = 0;
    func_800A1874();
    if (((SnoboFade*)&D_80103954)->unk0++ >= 0x50) {
        // NOLINTBEGIN(readability-avoid-nested-conditional-operator): only the nested ternary matches
        D_800DDE64.unkC =
            D_80105396.unk0 < 100
                ? (D_80105396.unk0 < 70 ? (D_80105396.unk0 < 50 ? (D_80105396.unk0 >= 30 ? 0x1D : 0x1F) : 0) : 0x1E)
                : 0x1B;
        // NOLINTEND(readability-avoid-nested-conditional-operator)
        D_8010395C.unk0 = 0;
        D_80103968 = func_800A7758();
        D_800E194C = func_800A13C8;
    }
}

extern s16 D_80105392;

void func_800A1C4C(s32 slot, s32 soundId, s32 balance);
void func_800AC1C8(s32 course, s32 row, s32 time);

void func_800A1280(void) {
    s32 value;

    func_800AC1C8(D_80106A28 - 1, D_80103964, D_80103954);
    if (D_80103958 != 0 && D_80103954 == 0) {
        func_800A1C4C(4, 0x1B9, 0x7F);
    }
    D_801053B0 = 0;
    D_801053A0 = 0;
    func_800A1874();
    if (++((SnoboFade*)&D_80103954)->unk0 >= 0x25) {
        if (D_80103958 == 0) {
            s16 score = D_80105392;

            if (score < 30) {
                if (score >= 15) {
                    value = 0x1D;
                } else {
                    value = 0x1F;
                }
            } else {
                value = 0;
            }
        } else {
            value = 0x1E;
        }
        g_AkaoCmd.opcode = 0xA7;
        D_800DDE64.unkC = value;
        g_AkaoCmd.params[0] = 0x12C;
        g_AkaoCmd.params[1] = 0;
        AkaoExec();
        D_8010395C.unk0 = 0;
        D_80103968 = func_800A7758();
        D_800E194C = func_800A13C8;
    }
}

extern SnoboFade D_8010396C;
extern s32 D_80103970;

void func_800ABE64(s32 index);

void func_800A13C8(void) {
    void (*next)(void);

    if (D_8010395C.unk0 != 0) {
        if (D_801053B0 & 0x1000) {
            D_8010395C.unk0 = 0;
        }
    } else if (D_801053B0 & 0x4000) {
        D_8010395C.unk0 = 1;
    }
    func_800AB9AC(0, D_8010395C.unk0);
    func_800ABE64(D_80103968);
    if (D_801053A4 != 0) {
        func_800AC1C8(D_80106A28 - 1, D_80103964, D_80103954);
    } else {
        func_800ABF3C((void*)0x1F800000, D_80103954, D_80105380 + 1);
    }
    D_8010396C.unk0 = D_801053A0;
    D_80103970 = D_801053B0;
    D_801053B0 = 0;
    D_801053A0 = 0;
    func_800A1874();
    D_801053B0 = D_80103970;
    D_801053A0 = D_8010396C.unk0;
    if (D_801053B0 & 0x860) {
        D_80103954 = 0;
        next = func_800A1544;
        if (D_8010395C.unk0 != 0) {
            next = func_800A1670;
        }
        D_800E194C = next;
    }
}

void func_800A294C(void);
void func_800A7804(void);

void func_800A1544(void) {
    if (((SnoboFade*)&D_80103954)->unk0 == 0) {
        func_800A1DBC();
    }
    ((SnoboFade*)&D_80103954)->unk0 += 8;
    if (((SnoboFade*)&D_80103954)->unk0 < 0x100) {
        func_800A7108(((SnoboFade*)&D_80103954)->unk0, D_80105380);
        D_801053B0 = 0;
        D_801053A0 = 0;
        D_80106B50 = 0;
        func_800A1718();
    } else {
        if (D_800E1948 != 0 && D_801053A4 != 0 && D_800B83A4[0].unk2 < 0x1BB0 &&
            D_80106AFC.unk0 < D_800B83A4[D_80106A28].unkC) {
            func_800A294C();
        }
        func_800A71E0(0xFFFFFF, D_80105380);
        D_800E194C = func_800A7804;
    }
}

void func_800A1670(void) {
    if (((SnoboFade*)&D_80103954)->unk0 == 0) {
        func_800A1DBC();
    }
    ((SnoboFade*)&D_80103954)->unk0 += 8;
    if (((SnoboFade*)&D_80103954)->unk0 < 0x100) {
        func_800A7030(((SnoboFade*)&D_80103954)->unk0, D_80105380);
        D_801053B0 = 0;
        D_801053A0 = 0;
        D_80106B50 = 0;
        func_800A1718();
    } else {
        func_800A71E0(0, D_80105380);
        D_800E1944 = 0;
    }
}

extern SVECTOR D_800E1904;
extern SVECTOR D_800E1910;

void func_800A6854(SnoboView* view);

void func_800A1718(void) {
    func_800A2490();
    if (D_80106B50 != 0) {
        func_800A19C4();
    }
    D_800E1904.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    D_800E1904.vy = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy;
    D_800E1904.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
    func_800A32C8(1, D_80106AF8->unk10[D_801069CC] + 1);
    if (D_80106B50 != 0) {
        func_800A25B0();
    }
    D_80106A70 = SetSp(0x1F8003FC);
    func_800A8100(&D_800E1904, (void*)0x1F800000, D_80106B50, 1);
    SetSp(D_80106A70);
    func_800A6E18();
    func_800A2664();
    if (D_801053A4 != 0) {
        func_800A29BC();
        func_800A2AE8();
    }
}

void func_800A1874(void) {
    if (D_80106B50 != 0) {
        func_800A19C4();
    }
    D_800E1910.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    D_800E1910.vy = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy;
    D_800E1910.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
    func_800A6854((SnoboView*)0x1F800000);
    func_800A32C8(1, D_80106AF8->unk10[D_801069CC] + 1);
    if (D_80106B50 != 0) {
        func_800A25B0();
    }
    D_80106A70 = SetSp(0x1F8003FC);
    func_800A8100(&D_800E1910, (void*)0x1F800000, D_80106B50, 1);
    SetSp(D_80106A70);
    func_800A6E18();
    func_800A2664();
    if (D_801053A4 != 0) {
        func_800A2AE8();
    }
}

// One section of the course: 49 points, the words that go with them, and the
// triangles as three point numbers each.
typedef struct SnoboSection {
    /* 0x000 */ s16 unk0;
    /* 0x002 */ u8 unk2[2];
    /* 0x004 */ s16 unk4;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ SVECTOR unk8[49];
    /* 0x190 */ s32 unk190[7];
    /* 0x1AC */ s32 unk1AC[42];
    /* 0x254 */ u8 unk254[72][4];
} SnoboSection; // size:0x374

extern SnoboSection D_800B85D8[];
extern SVECTOR D_800E1918[3];
extern SVECTOR* D_800E1930;
extern s16 D_80106B04;
extern SVECTOR D_80106B44;

void func_800A2794(s32 arg0);
s32 func_800A58F0(SVECTOR* p, SVECTOR* a, SVECTOR* b, SVECTOR* c);
void func_800A5A9C(SVECTOR* dir, SVECTOR* rot);
void func_800A5AF8(s32 node, s32 index, SVECTOR* out, SnoboView* view);
void func_800A9E40(SnoboPlayer* player, SnoboView* view);
void func_800AA048(SnoboPlayer* player);

// Puts the player on the triangle D_801069D0 of the section D_801069CC: its
// direction, its three corners in D_800E1918 and its height. The row that
// D_800E1930 points to is the last row of the section before, or the first
// row of this one.
void func_800A19C4(void) {
    SnoboSection* section;
    SVECTOR* row;
    s32 corner;
    s32 i;

    func_800A5AF8(D_801069CC, D_801069D0, (SVECTOR*)&D_800DDE64.unk6C, (SnoboView*)0x1F800000);
    func_800A9E40(&D_800DDE64, (SnoboView*)0x1F800000);
    func_800A4870(&D_800DDE64.unk24, &D_80106B54);
    D_80106A30 = D_801069CC + D_800B835C[D_80106B04];
    section = &D_800B85D8[D_80106AF8->unk8[D_801069CC]];
    func_800A2560();
    func_800A2794(0);
    if (D_801069CC > 0) {
        row = D_800B85D8[D_80106AF8->unk8[D_801069CC - 1]].unk8;
        D_800E1930 = row + 42;
    } else {
        D_800E1930 = section->unk8;
    }
    for (i = 0; i < 3; i++) {
        corner = section->unk254[D_801069D0][i];
        D_800E1918[i] = section->unk8[corner];
        if (corner < 7) {
            D_800E1918[i].vy = D_800E1930[corner].vy - D_800E1930->vy;
        }
    }
    D_800DDE64.unk18 =
        (func_800A58F0(&D_80106B44, &D_800E1918[0], &D_800E1918[1], &D_800E1918[2]) + D_80106AF8->unk1C[D_801069CC].vy)
        << 12;
    func_800AA048(&D_800DDE64);
    if (D_800DDE64.unk12 >= 9) {
        D_800DDE64.unk60 = 0;
        D_800DDE64.unk5C = 0;
    } else {
        func_800A5A9C((SVECTOR*)&D_800DDE64.unk6C, (SVECTOR*)&D_800DDE64.unk5C);
    }
}

void func_800A1C4C(s32 slot, s32 soundId, s32 balance) {
    if (balance != 0) {
        g_AkaoCmd.opcode = slot + 0x9F;
        g_AkaoCmd.params[0] = balance;
        AkaoExec();
    }
    g_AkaoCmd.opcode = slot + 0x27;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
}

extern s32 D_800B8378;

void func_800A1CC4(void) {
    s32 volume = 0x7F;

    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = D_800B8378 + 0x801F8000;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOLUME_SET;
    g_AkaoCmd.params[0] = volume;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_TEMPO_AND_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_PLAY_FOUR_SOUNDS;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0;
    g_AkaoCmd.params[2] = 0;
    g_AkaoCmd.params[3] = 0;
    g_AkaoCmd.params[4] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = volume;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
}

void func_800A1DBC(void) {
    g_AkaoCmd.opcode = AKAO_SLIDE_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = 0x1E;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 0x1E;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
}

void func_800A1E30(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = D_800B837C + 0x801F8000;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_BETWEEN_TARGETS;
    g_AkaoCmd.params[0] = 0x12C;
    g_AkaoCmd.params[1] = 0;
    g_AkaoCmd.params[2] = 0x7F;
    AkaoExec();
}

void func_800A1EB4(void) {
    s32 repeat;

    D_801053A8 = D_801053A0;
    D_801053A0 = InputReadPadsRaw(0);
    D_801053B0 = (D_801053A8 ^ D_801053A0) & D_801053A0;
    if (D_801053A8 != D_801053A0) {
        D_8010539C = 0;
    }
    repeat = D_801053A0;
    if (D_8010539C != 0 && D_8010539C < 0x10) {
        repeat = 0;
    }
    D_801053AC = repeat;
    D_8010539C++;
}

void func_800A1F58(void) {
    SysCdromStartLoadLzs(D_800B8260, D_800B8264, (u_long*)0x801F8000, NULL);
    while (SystemCdromReadChain()) {
    }
}

void func_800A1FA0(void) {
    TIM_IMAGE tim;
    s32 i;

    SysCdromStartLoadLzs(D_800B8268, D_800B826C, (u_long*)0x80120000, NULL);
    while (SystemCdromReadChain()) {
    }
    for (i = 0; i < 0x12; i++) {
        OpenTIM((u_long*)(D_800B83F0[i] + 0x80120000));
        ReadTIM(&tim);
        LoadImage(tim.prect, tim.paddr);
        LoadImage(tim.crect, tim.caddr);
    }
    DrawSync(0);
}

void func_800A2050(void) {
    SysCdromStartLoadLzs(D_800B8270, D_800B8274, (u_long*)0x80178000, NULL);
    while (SystemCdromReadChain()) {
    }
    func_800ACF90((void*)0x80178000);
}

// A record time as the save file holds it, one byte at a time.
typedef union {
    SnoboRecord record;
    struct {
        u32 b0 : 8;
        u32 b1 : 8;
        u32 b2 : 8;
        u32 b3 : 8;
    } bytes;
} SnoboTime;

// The five best times of each course.
extern SnoboRecord D_80106B08[3][5];

void func_800A20A0(void) {
    u8* src = &Savemap.memory_bank_3[0x70];
    SnoboTime time;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        time.bytes.b0 = src[i * 4];
        time.bytes.b1 = src[i * 4 + 1];
        time.bytes.b2 = src[i * 4 + 2];
        time.bytes.b3 = src[i * 4 + 3];
        D_801069C0[i] = time.record;
        D_80106AF4[i] = src[i + 12];
    }
    for (i = 0; i < 3; i++) {
        D_80106B08[i][0] = D_801069C0[i];
        for (j = 1; j < 5; j++) {
            D_80106B08[i][j].unk0 = 0;
        }
    }
}

void func_800A2194(void) {
    u8* dst = &Savemap.memory_bank_3[0x70];
    SnoboRecord record;
    s32 i;

    for (i = 0; i < 3; i++) {
        record = D_801069C0[i];
        dst[i * 4] = record.unk0;
        dst[i * 4 + 1] = record.unk0 >> 8;
        dst[i * 4 + 2] = record.unk0 >> 16;
        dst[i * 4 + 3] = record.unk0 >> 24;
        dst[i + 12] = D_80106AF4[i];
    }
}

void func_800A21FC(void) {
    s32 course = D_80106A28 - 1;

    if (D_801069C0[course].unk0 == 0 || D_80106AFC.unk0 < D_801069C0[course].unk0) {
        D_801069C0[course].unk0 = D_80106AFC.unk0;
    }
    if (D_80106AF4[course] < D_80105396.unk0) {
        D_80106AF4[course] = D_80105396.unk0;
    }
}

s32 func_800A2294(void) {
    SnoboRecord* row = D_80106B08[D_80106A28 - 1];
    u32 time = D_80106AFC.unk0;
    s32 pos;
    s32 i;

    for (pos = 0; pos < 5; pos++) {
        if (row[pos].unk0 == 0 || time < row[pos].unk0) {
            break;
        }
    }
    if (pos < 5) {
        for (i = 3; i >= pos; i--) {
            row[i + 1] = row[i];
        }
        row[pos].unk0 = time;
        if (pos == 0) {
            D_801069C0[D_80106A28 - 1].unk0 = time;
        }
    }
    return pos;
}

void func_800A235C(void) {
    D_800E1950 ^= 1;
    D_80105380 = D_800FB954[D_800E1950];
    ClearOTagR(D_80105380, 0x1000);
    D_8010538C = D_800E1954[D_800E1950];
}

void func_800A23DC(void) {
    DrawSync(0);
    VSync(D_80106A5C ? 2 : 0);
    PutDrawEnv(&D_800B8278[D_800E1950]);
    PutDispEnv(&D_800B8330[D_800E1950]);
    DrawOTag(&D_800FB954[D_800E1950][0xFFF]);
    D_8010398C = 0;
}

void func_800A2490(void) {
    D_80106B54 = D_800DDE64.unk24;
    D_80106B64 = D_801069CC;
    D_80106B66 = D_80106A30;
    D_80106B68 = D_801069D0;
}

void func_800A24F8(void) {
    D_800DDE64.unk24 = D_80106B54;
    D_801069CC = D_80106B64;
    D_80106A30 = D_80106B66;
    D_801069D0 = D_80106B68;
}

void func_800A2560(void) {
    SnoboPoint* point = &D_80106AF8->unk1C[D_801069CC];

    D_80106A60.vx = point->vx;
    D_80106A60.vy = point->vy;
    D_80106A60.vz = point->vz;
}

void func_800A25B0(void) {
    s32 diff;
    s32 step;

    diff = D_800DDE64.unk60 - D_800DDE64.unk68;
    if (diff != 0) {
        step = (diff < 0 ? -diff : diff) >> 3;
        if (step == 0) {
            step = 1;
        }
        if (diff < 0) {
            step = -step;
        }
        D_800DDE64.unk68 = D_800DDE64.unk68 + step;
    }
    diff = D_800DDE64.unk5C - D_800DDE64.unk64;
    if (diff != 0) {
        step = (diff < 0 ? -diff : diff) >> 2;
        if (step == 0) {
            step = 1;
        }
        if (diff < 0) {
            step = -step;
        }
        D_800DDE64.unk64 = D_800DDE64.unk64 + step;
    }
}

extern SnoboClock D_8010397C;
extern u16 D_80106B6C;

SnoboClock* func_800AB4DC(SnoboClock* result, SnoboClock time, u16 step);
void func_800AB700(u32 time, s16 x, s16 y);
void func_800AB8D8(u16 value, s16 x, s16 y);
u16 func_800ACA34(u16 value);

void func_800A2664(void) {
    SnoboClock result;

    if (D_80106B50 != 0) {
        if (D_80105398 != 0) {
            D_8010397C = D_80106AFC;
            func_800AB4DC(&result, D_80106AFC, 0x167);
            D_80106AFC = result;
        }
        if (D_8010537C & 1) {
            D_80106B6C = func_800ACA34(D_800DDE64.unk14 * 150 / 2048);
        }
    }
    func_800AB700(D_80106AFC.unk0, -0x98, -0x60);
    func_800AB8D8(D_80106B6C, 0x32, -0x60);
}

void func_800A2740(void) {
    if (!(D_8010537C & 0xF)) {
        g_AkaoCmd.opcode = AKAO_SET_TEMPO;
        g_AkaoCmd.params[0] = D_800DDE64.unk14 >> 5;
        AkaoExec();
    }
}

typedef struct {
    /* 0x00 */ s16 sin;
    /* 0x02 */ s16 cos;
} SnoboSinCos;

extern SnoboSinCos LIBGTE_CSTBL_rcossin_tbl[];

extern MATRIX D_801069D8;
extern MATRIX D_80106A34;
s16 func_800A59E0(SVECTOR* pos, SnoboSection* section);
void func_800A5C54(SVECTOR* pos, SnoboSection* section, SnoboView* view);
void func_800A5F00(SnoboView* view);
void func_800A627C(SnoboView* view, s32 mode);

// Builds a rotation about the vertical axis. The words are written through a
// plain pointer: the original stores do not alias like MATRIX fields.
static inline void SnoboSetYawMatrix(MATRIX* matrix, s32 heading) {
    u16* entry = (u16*)&LIBGTE_CSTBL_rcossin_tbl[heading & 0xFFF];
    u16 sine = entry[0];
    u16 cosine = entry[1];
    s16* m = (s16*)matrix;

    m[0] = cosine;
    m[1] = 0;
    m[2] = sine;
    m[3] = 0;
    m[4] = 0x1000;
    m[5] = 0;
    m[6] = -sine;
    m[7] = 0;
    m[8] = cosine;
}

void func_800A2794(s32 arg0) {
    SnoboSection* section = &D_800B85D8[D_80106AF8->unk8[D_801069CC]];
    SVECTOR* position = &D_80106B44;
    u16 heading = func_800A59E0(position, section) & 0xFFF;

    D_801053B4 = heading;
    SnoboSetYawMatrix(&D_801069D8, heading);
    heading = D_80106AF8->unk18[D_801069CC];
    D_80106A2C.unk0 = heading;
    SnoboSetYawMatrix(&D_80106A34, heading);
    func_800A5C54(position, section, (SnoboView*)0x1F800000);
    if (arg0 != 0) {
        func_800A627C((SnoboView*)0x1F800000, arg0);
    } else {
        func_800A5F00((SnoboView*)0x1F800000);
    }
}

void func_800A294C(void) {
    SnoboGhost* ghost = &D_800B83A4[D_80106A28];
    s32* dst = ghost->unk8;
    s32* src;
    s32 i;

    ghost->unk0 = 1;
    ghost->unk4 = D_800B83A4[0].unk2;
    ghost->unkC = D_80106AFC.unk0;
    src = D_800B83A4[0].unk8;
    for (i = 0x67FF; i != -1; i--) {
        *dst++ = *src++;
    }
}

void func_800A29BC(void) {
    u8* dst;
    s32 value;

    if (D_80106A28 != 0 && D_80106B50 != 0 && (value = D_800B83A4[0].unk2) < 0x1BB0) {
        dst = (u8*)D_800B83A4[0].unk8 + value * 15;
        D_800B83A4[0].unk2 = value + 1;
        value = D_800DDE64.unk24.vx;
        dst[0] = value >> 24;
        dst[1] = value >> 16;
        dst[2] = value >> 8;
        value = D_800DDE64.unk24.vy;
        dst[3] = value >> 24;
        dst[4] = value >> 16;
        dst[5] = value >> 8;
        value = D_800DDE64.unk24.vz;
        dst[6] = value >> 24;
        dst[7] = value >> 16;
        dst[8] = value >> 8;
        value = D_800DDE64.unk64;
        dst[9] = value >> 8;
        dst[10] = value;
        value = D_800DDE64.unk76;
        dst[11] = value >> 8;
        dst[12] = value;
        value = D_800DDE64.unk68;
        dst[13] = value >> 8;
        dst[14] = value;
    }
}

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} SnoboGhostModel;

extern SnoboGhostModel D_800B8438[2];
extern u16 D_800B8440[4];

void func_800A2AE8(void) {
    SnoboView* view;
    SnoboGhost* ghost;
    SnoboSinCos* angle;
    u8* frame;
    s32 value;
    u16 sin;
    u16 cos;
    SVECTOR rotation; // not used; retail keeps 8 bytes of stack for it

    if (D_80106A28 == 0) {
        return;
    }
    ghost = &D_800B83A4[D_80106A28];
    if (ghost->unk0 == 0) {
        return;
    }
    view = (SnoboView*)0x1F800000;
    value = ghost->unk2;
    if (D_80106B50 != 0 && value + 1 < ghost->unk4) {
        ghost->unk2 = ++value;
    }
    if (value < 0 || D_800B83E4 == 0) {
        return;
    }
    frame = (u8*)ghost->unk8 + value * 15;
    view->unk10.vx = (frame[9] << 8) | frame[10];
    view->unk10.vy = 0;
    view->unk10.vz = (frame[13] << 8) | frame[14];
    RotMatrixYXZ(&view->unk10, &view->unk40);
    angle = &LIBGTE_CSTBL_rcossin_tbl[((frame[11] << 8) | frame[12]) & 0xFFF];
    sin = angle->sin;
    cos = angle->cos;
    view->unk60.m[0][0] = cos;
    view->unk60.m[0][1] = 0;
    view->unk60.m[0][2] = sin;
    view->unk60.m[1][0] = 0;
    view->unk60.m[1][1] = 0x1000;
    view->unk60.m[1][2] = 0;
    view->unk60.m[2][0] = -sin;
    view->unk60.m[2][1] = 0;
    view->unk60.m[2][2] = cos;
    MulMatrix0(&view->unk40, &view->unk60, &view->unk40);
    value = (frame[0] << 24) | (frame[1] << 16) | (frame[2] << 8);
    view->unk40.t[0] = (value >> 12) - D_80106A60.vx;
    value = (frame[3] << 24) | (frame[4] << 16) | (frame[5] << 8);
    view->unk40.t[1] = (value >> 12) - D_80106A60.vy;
    value = (frame[6] << 24) | (frame[7] << 16) | (frame[8] << 8);
    view->unk40.t[2] = (value >> 12) - D_80106A60.vz;
    CompMatrix(&D_801069FC, &view->unk40, &view->unk40);
    if (D_800B83E4 < 3) {
        SnoboTmdEntry* first;
        SnoboTmdEntry* second;
        s32 mode = D_800B83E4;
        first = &D_801053B8[D_80105384++];
        first->unk0 = view->unk40;
        first->unk20 = 0;
        first->unk22 = D_800B8438[mode - 1].unk0;
        first->unk24 = 3;
        first->unk28 = 0;
        second = &D_801053B8[D_80105384++];
        second->unk20 = 2;
        second->unk22 = D_800B8438[mode - 1].unk2;
        second->unk24 = 3;
        second->unk28 = 0;
    } else {
        SnoboTmdEntry* first;
        SnoboTmdEntry* second;
        first = &D_801053B8[D_80105384++];
        first->unk0 = view->unk40;
        first->unk20 = 0;
        first->unk22 = 0x118;
        first->unk24 = 3;
        first->unk28 = 0;
        second = &D_801053B8[D_80105384++];
        second->unk20 = 2;
        second->unk22 = D_800B8440[(D_8010537C & 6) / 2];
        second->unk24 = 3;
        second->unk28 = 0;
    }
}

void func_800A2EF0(s32 node, s32 index, s32 state) {
    SVECTOR pos;
    MATRIX matrix;
    SnoboSection* section;
    SnoboCourse* course;
    SnoboSinCos* angle;
    u16 sin;
    u16 cos;
    s32 sectionId;
    s32 heading;
    s32 x;
    s32 y;
    s32 z;

    D_80106AFC.unk0 = 0;
    D_8010397C.unk0 = 0;
    D_801053A4 = 0;
    D_80105398 = 0;
    D_80106B6C = 0;
    D_80106A5C = 0;
    D_801069F8 = 0;
    D_801069D4 = 0;
    D_801069BC = 0;
    D_80105388 = 0;
    D_80106A28 = 0;
    D_80106B04 = node;
    D_80106AF8 = &D_800C824C[node];
    D_801069CC = index;
    sectionId = D_80106AF8->unk8[index];
    D_800B8384 = D_800B8394;
    D_80103D04.unk0.vx = 0;
    D_80103D04.unk0.vy = 0x800;
    D_80103D04.unk0.vz = 0;
    section = &D_800B85D8[sectionId];
    heading = D_80106AF8->unk18[index];
    angle = &LIBGTE_CSTBL_rcossin_tbl[heading & 0xFFF];
    sin = angle->sin;
    cos = angle->cos;
    matrix.m[0][0] = cos;
    matrix.m[0][1] = 0;
    matrix.m[0][2] = sin;
    matrix.m[1][0] = 0;
    matrix.m[1][1] = 0x1000;
    matrix.m[1][2] = 0;
    matrix.m[2][0] = -sin;
    matrix.m[2][1] = 0;
    matrix.m[2][2] = cos;
    pos.vx = (section->unk8[0].pad + section->unk8[2].pad) >> 1;
    pos.vy = (section->unk8[3].vy + section->unk8[45].vy) >> 1;
    pos.vz = (section->unk8[3].pad + section->unk8[5].pad) >> 1;
    ApplyMatrixSV(&matrix, &pos, &pos);
    course = D_80106AF8;
    D_80106A60.vx = course->unk1C[index].vx;
    x = (pos.vx + D_80106A60.vx) << 12;
    D_80106A60.vy = course->unk1C[index].vy;
    y = (pos.vy + D_80106A60.vy) << 12;
    D_80106A60.vz = course->unk1C[index].vz;
    z = (pos.vz + D_80106A60.vz) << 12;
    D_800DDE64.unk24.vx = x;
    D_800DDE64.unk24.vy = y;
    D_800DDE64.unk24.vz = z;
    D_800DDE64.unk34.vx = 0;
    D_800DDE64.unk34.vy = 0;
    D_800DDE64.unk34.vz = 0;
    D_800DDE64.unk74 = 0;
    D_800DDE64.unk76 = course->unk18[index];
    D_800DDE64.unk78 = 0;
    D_800DDE64.unk64 = 0;
    D_800DDE64.unk5C = 0;
    D_800DDE64.unk66 = 0;
    D_800DDE64.unk5E = 0;
    D_800DDE64.unk68 = 0;
    D_800DDE64.unk60 = 0;
    D_800DDE64.unkC = state;
    D_800DDE64.unk14 = 0;
    pos.vx = D_800DDE64.unk24.vx >> 12;
    pos.vy = D_800DDE64.unk24.vy >> 12;
    pos.vz = D_800DDE64.unk24.vz >> 12;
    D_801069D0 = ((s32 (*)(SVECTOR*, SnoboSection*))func_800A4B78)(&pos, section);
    func_800ACB2C();
    func_800B3B14();
    func_800B3BB4();
    func_800A80C4();
    func_800AB494();
    D_800B83A4[1].unk2 = -1;
    D_800B83A4[2].unk2 = -1;
    D_800B83A4[3].unk2 = -1;
    D_800B83A4[0].unk2 = 0;
    D_800B83A4[0].unk4 = 0;
    D_801053B4 = 0;
    D_80106A2C.unk0 = 0;
    D_800E1948 = 0;
    D_80103954 = 0;
    D_800C824C[2].unk2 = D_80106AF4[0] < 70;
    D_800C824C[4].unk2 = D_80106AF4[1] < 70;
}

void func_800A370C(SnoboDrawList* list);
void func_800A4180(SnoboDrawList* list);
void func_800A3AE4(SnoboDrawList* list);
void func_800A3674(SnoboDrawList* list);
s32 func_800A39AC(SnoboDrawList* list, s32* arg1, s32* arg2, s32* arg3);
void func_800A4494(SnoboDrawList* list);
void func_800A47D0(SnoboDrawList* list);
void func_800B3BEC(SnoboObjectWork* list);

void func_800A32C8(s32 back, s32 count) {
    SnoboDrawList* list = (SnoboDrawList*)0x1F800000;
    s16 point;
    s16 course;
    s16 previous;
    u16 next;

    list->unk28 = 0;
    list->unk0 = D_801053A4 & D_80103984;
    list->unk84 = D_801069FC;
    list->unk2E = count;
    list->unk36 = 0;
    list->unk32 = D_80106B04;
    list->unk34 = D_801069CC;
    list->unk39C = D_80105380;
    list->unk3A0 = D_8010538C;
    list->unk18.vx = D_80106A60.vx;
    list->unk18.vy = D_80106A60.vy;
    list->unk18.vz = D_80106A60.vz;
    point = D_801069CC - back;
    course = D_80106B04;
    if (point < 0) {
        previous = D_80106AF8->unk3;
        if (previous == 0xFF) {
            point = 0;
        } else {
            point += D_800C824C[previous].unk0;
            if (point < 0) {
                point = 0;
            }
            course = previous;
        }
    }
    list->unk24 = point;
    list->unk26 = course;
    list->unk38 = &D_800C824C[course];
    list->unk40 = &list->unk38->unk1C[list->unk24];
    func_800A370C(list);
    func_800A4180(list);
loop:
    func_800A3AE4(list);
    func_800A3674(list);
    list->unk3 = 0;
    while (list->unk2E-- > 0) {
        if (list->unk3C->unk0 == 3) {
            list->unk26 = list->unk38->unk4;
            list->unk28 = list->unk38->unk5;
            list->unk38 = &D_800C824C[list->unk26];
            list->unk24 = 0;
            list->unk40 = list->unk38->unk1C;
            list->unk2E--;
            list->unk30 = list->unk2E;
            list->unk2 = 1;
        } else {
            list->unk24++;
            if (list->unk24 >= list->unk38->unk0) {
                break;
            }
            list->unk2 = 0;
            list->unk40++;
        }
        func_800A370C(list);
        if (list->unk2) {
            func_800A39AC(list, list->unk268, list->unk368, list->unk168);
        } else {
            func_800A39AC(list, &list->unk19C[42], &list->unk29C[42], &list->unkA4[42]);
        }
        func_800A3AE4(list);
        func_800A3674(list);
    }
    next = list->unk28;
    if (next != 0) {
        list->unk26 = next;
        list->unk28 = 0;
        list->unk38 = &D_800C824C[list->unk26];
        list->unk24 = 0;
        list->unk40 = list->unk38->unk1C;
        list->unk2E = list->unk30;
        func_800A370C(list);
        // The scratchpad base has no low bits set; the original ORs the offsets in.
        if (func_800A39AC(list, (s32*)((u32)list | 0x280), (s32*)((u32)list | 0x380), (s32*)((u32)list | 0x180)) == 0) {
            goto loop;
        }
    }
    D_8010538C = list->unk3A0;
    func_800A4494(list);
    func_800A47D0(list);
    func_800B3BEC((SnoboObjectWork*)list);
}

void func_800A3674(SnoboDrawList* list) {
    SnoboDrawEntry* entry = &D_80103994[list->unk36];

    entry->unk0 = list->unk26;
    entry->unk2 = list->unk24;
    entry->unk8 = (s32)list->unk3C;
    entry->unkC = list->unk44;
    entry->unk1C = list->unk54;
    list->unk36++;
}

#include <psxsdk/inline_o.h>

// Builds the matrix of one patch of the course for drawing: a turn by the
// patch's angle and a move to the patch, both seen through the matrix at unk84.
void func_800A370C(SnoboDrawList* list) {
    SnoboSinCos* entry;
    MATRIX* view;
    MATRIX* turn;
    s32 angle;
    s16 sin;
    s16 cos;

    angle = list->unk38->unk18[list->unk24];
    entry = &LIBGTE_CSTBL_rcossin_tbl[angle & 0xFFF];
    sin = entry->sin;
    cos = entry->cos;
    list->unk64.m[1][1] = 0x1000;
    list->unk64.m[0][1] = 0;
    list->unk64.m[1][0] = 0;
    list->unk64.m[1][2] = 0;
    list->unk64.m[2][1] = 0;
    list->unk64.m[0][2] = sin;
    list->unk64.m[0][0] = cos;
    list->unk64.m[2][0] = -sin;
    list->unk64.m[2][2] = cos;
    list->unk64.t[0] = list->unk40->vx - list->unk18.vx;
    list->unk64.t[1] = list->unk40->vy - list->unk18.vy;
    list->unk64.t[2] = list->unk40->vz - list->unk18.vz;
    view = &list->unk84;
    turn = &list->unk64;
    gte_SetRotMatrix(view);
    gte_ldclmv(turn);
    gte_rtir();
    gte_stclmv(&list->unk44);
    gte_ldclmv((char*)turn + 2);
    gte_rtir();
    gte_stclmv((char*)&list->unk44 + 2);
    gte_ldclmv((char*)turn + 4);
    gte_rtir();
    gte_stclmv((char*)&list->unk44 + 4);
    gte_SetTransMatrix(view);
    gte_ldlv0((char*)turn + 20);
    gte_rt();
    gte_stlvl((char*)&list->unk44 + 20);
    gte_SetRotMatrix(&list->unk44);
    gte_SetTransMatrix(&list->unk44);
    list->unk3C = &D_800B85D8[list->unk38->unk8[list->unk24]];
}

void func_800A4338(SnoboDrawList* list);

// Transforms the points of one patch of the course: the first seven screen
// points, depths and words come from the caller (the edge shared with the
// patch before), the other 42 from the patch.
s32 func_800A39AC(SnoboDrawList* list, s32* arg1, s32* arg2, s32* arg3) {
    s32* sxy = list->unk19C;
    s32* sz = list->unk29C;
    s32* dst = list->unkA4;
    SVECTOR* v;
    s32* src;
    s32 i;

    for (i = 6; i != -1; i--) {
        *sxy++ = *arg1++;
        *sz++ = *arg2++;
        *dst++ = *arg3++;
    }
    v = &list->unk3C->unk8[7];
    i = 0x2A;
    while (i > 0) {
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_stsz3c(sz);
        i -= 3;
        v += 3;
        sxy += 3;
        sz += 3;
    }
    src = list->unk3C->unk1AC;
    for (i = 41; i != -1; i--) {
        *dst++ = *src++;
    }
    if (list->unk3C->unk0 == 3) {
        func_800A4338(list);
    }
    return 0;
}

extern u32 D_800B8448[][2];

void func_800A3AE4(SnoboDrawList* list) {
    u32* triangle;
    POLY_G3* g3;
    POLY_G4* g4;
    POLY_F3* f3;
    s32 i;
    u32 indices;
    s32 count;
    s32 quad;
    s32 column;

    if (!list->unk0) {
        if ((u32)list->unk29C[45] < 0x1000) {
            s32 b;
            s32 c;
            s32 depth;
            triangle = (u32*)list->unk3C->unk254;
            g3 = (POLY_G3*)list->unk3A0;
            for (count = 71; count != -1; count--) {
                indices = *triangle++;
                b = indices >> 8;
                c = indices >> 16;
                indices &= 0xFF;
                b &= 0xFF;
                c &= 0xFF;
                gte_ldsxy3(list->unk19C[indices], list->unk19C[b], list->unk19C[c]);
                gte_nclip();
                gte_stopz(&list->unk14);
                if (list->unk14 >= 0) {
                    depth = list->unk29C[indices];
                    if ((u32)depth < (u32)list->unk29C[b]) {
                        depth = list->unk29C[b];
                    }
                    if ((u32)depth < (u32)list->unk29C[c]) {
                        depth = list->unk29C[c];
                    }
                    depth >>= 2;
                    if ((u32)(depth - 1) < 0xFFF) {
                        g3->tag = 0x06000000;
                        PSYZ_TAG_WORD(g3, 0x06000000);
                        *(u32*)&g3->r0 = list->unkA4[indices];
                        *(s32*)&g3->x0 = list->unk19C[indices];
                        *(u32*)&g3->r1 = list->unkA4[b];
                        *(s32*)&g3->x1 = list->unk19C[b];
                        *(u32*)&g3->r2 = list->unkA4[c];
                        *(s32*)&g3->x2 = list->unk19C[c];
                        addPrim(&list->unk39C[depth], g3);
                        g3++;
                    }
                }
            }
            list->unk3A0 = (u8*)g3;
        } else {
            s32 a;
            s32 b;
            s32 c;
            s32 d;
            s32 depth;
            g4 = (POLY_G4*)list->unk3A0;
            quad = 0;
            column = 0;
            while (quad < 41) {
                a = quad;
                b = quad + 1;
                c = quad + 7;
                d = quad + 8;
                gte_ldsxy3(list->unk19C[a], list->unk19C[b], list->unk19C[c]);
                gte_nclip();
                gte_stopz(&list->unk14);
                if (list->unk14 >= 0) {
                    depth = list->unk29C[a];
                    if ((u32)depth < (u32)list->unk29C[b]) {
                        depth = list->unk29C[b];
                    }
                    if ((u32)depth < (u32)list->unk29C[c]) {
                        depth = list->unk29C[c];
                    }
                    if ((u32)depth < (u32)list->unk29C[d]) {
                        depth = list->unk29C[d];
                    }
                    depth >>= 2;
                    if ((u32)(depth - 1) < 0xFFF) {
                        g4->tag = 0x08000000;
                        PSYZ_TAG_WORD(g4, 0x08000000);
                        *(u32*)&g4->r0 = list->unkA4[a] | 0x08000000;
                        *(s32*)&g4->x0 = list->unk19C[a];
                        *(u32*)&g4->r1 = list->unkA4[b];
                        *(s32*)&g4->x1 = list->unk19C[b];
                        *(u32*)&g4->r2 = list->unkA4[c];
                        *(s32*)&g4->x2 = list->unk19C[c];
                        *(u32*)&g4->r3 = list->unkA4[d];
                        *(s32*)&g4->x3 = list->unk19C[d];
                        addPrim(&list->unk39C[depth], g4);
                        g4++;
                    }
                }
                column++;
                quad++;
                if (column >= 6) {
                    column = 0;
                    quad++;
                }
            }
            list->unk3A0 = (u8*)g4;
        }
    } else {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
        s32 depth;
        list->unk4 = 0;
        list->unkC[0] = D_800B8448[list->unk26][0];
        list->unkC[1] = D_800B8448[list->unk26][1];
        f3 = (POLY_F3*)list->unk3A0;
        for (i = 0; i < 42; i++) {
            if (++list->unk4 >= 7) {
                list->unk4 = 0;
                continue;
            }
            a = i;
            b = i + 1;
            c = i + 7;
            d = i + 8;
            depth = list->unk29C[a];
            if ((u32)depth < (u32)list->unk29C[b]) {
                depth = list->unk29C[b];
            }
            if ((u32)depth < (u32)list->unk29C[c]) {
                depth = list->unk29C[c];
            }
            if ((u32)depth < (u32)list->unk29C[d]) {
                depth = list->unk29C[d];
            }
            depth >>= 2;
            if ((u32)(depth - 1) < 0xFFF) {
                gte_ldsxy3(list->unk19C[a], list->unk19C[b], list->unk19C[c]);
                gte_nclip();
                gte_stopz(&list->unk14);
                if (list->unk14 > 0) {
                    f3->tag = 0x04000000;
                    PSYZ_TAG_WORD(f3, 0x04000000);
                    *(u32*)&f3->r0 = list->unkC[i & 1];
                    *(s32*)&f3->x0 = list->unk19C[a];
                    *(s32*)&f3->x1 = list->unk19C[b];
                    *(s32*)&f3->x2 = list->unk19C[c];
                    addPrim(&list->unk39C[depth], f3);
                    f3++;
                }
                gte_ldsxy3(list->unk19C[b], list->unk19C[d], list->unk19C[c]);
                gte_nclip();
                gte_stopz(&list->unk14);
                if (list->unk14 > 0) {
                    f3->tag = 0x04000000;
                    PSYZ_TAG_WORD(f3, 0x04000000);
                    *(u32*)&f3->r0 = list->unkC[i & 1];
                    *(s32*)&f3->x0 = list->unk19C[b];
                    *(s32*)&f3->x1 = list->unk19C[d];
                    *(s32*)&f3->x2 = list->unk19C[c];
                    addPrim(&list->unk39C[depth], f3);
                    f3++;
                }
            }
        }
        list->unk3A0 = (u8*)f3;
    }
}

// Transforms all 49 points of one patch of the course. The first seven words
// come from the last row of the patch before it.
void func_800A4180(SnoboDrawList* list) {
    s32* sxy = list->unk19C;
    s32* sz = list->unk29C;
    SVECTOR* v = list->unk3C->unk8;
    SnoboNode* node;
    s32* src;
    s32* dst;
    s32 index;
    s32 i;
    s32 j;

    i = 0x31;
    while (i > 0) {
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_stsz3c(sz);
        i -= 3;
        v += 3;
        sxy += 3;
        sz += 3;
    }
    index = list->unk24 - 1;
    if (index < 0) {
        if (list->unk38->unk3 == 0xFF) {
            src = list->unk3C->unk190;
        } else {
            node = &D_800C824C[list->unk38->unk3];
            src = &D_800B85D8[node->unk8[node->unk0 - 1]].unk1AC[35];
        }
    } else {
        src = &D_800B85D8[list->unk38->unk8[index]].unk1AC[35];
    }
    dst = list->unkA4;
    for (j = 6; j != -1; j--) {
        *dst++ = *src++;
    }
    src = list->unk3C->unk1AC;
    for (j = 0x29; j != -1; j--) {
        *dst++ = *src++;
    }
    if (list->unk3C->unk0 == 3) {
        func_800A4338(list);
    }
}

// A packed screen position and a packed colour, as the draw list holds them.
typedef struct {
    s32 vx : 16;
    s32 vy : 16;
} SnoboScreenXY;

typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 cd : 8;
} SnoboColor;

// Splits the last six spans of the edge in two: each new point is the mean of
// its two neighbours (screen position, depth and colour).
void func_800A4338(SnoboDrawList* list) {
    SnoboScreenXY xy;
    SnoboColor color;
    s32 xy0;
    s32 xy1;
    s32 z0;
    s32 z1;
    u32 rgb0;
    u32 rgb1;
    s32 i;
    s32 j;

    j = 0;
    for (i = 0x2A; i < 0x30; i++) {
        xy0 = list->unk19C[i];
        xy1 = list->unk19C[i + 1];
        list->unk268[j] = xy0;
        xy.vx = ((s16)xy0 + (s16)xy1) >> 1;
        xy.vy = ((xy0 >> 16) + (xy1 >> 16)) >> 1;
        *(SnoboScreenXY*)&list->unk268[j + 1] = xy;
        z0 = list->unk29C[i];
        z1 = list->unk29C[i + 1];
        list->unk368[j] = z0;
        list->unk368[j + 1] = (u32)(z0 + z1) >> 1;
        rgb0 = list->unkA4[i];
        rgb1 = list->unkA4[i + 1];
        list->unk168[j] = rgb0;
        color.r = ((u8)rgb0 + (u8)rgb1) >> 1;
        color.g = ((u8)(rgb0 >> 8) + (u8)(rgb1 >> 8)) >> 1;
        color.b = ((u8)(rgb0 >> 16) + (u8)(rgb1 >> 16)) >> 1;
        color.cd = rgb0 >> 24;
        *(SnoboColor*)&list->unk168[j + 1] = color;
        j += 2;
    }
    list->unk268[j] = list->unk19C[i];
    list->unk368[j] = list->unk29C[i];
    list->unk168[j] = list->unkA4[i];
}

void func_800A4494(SnoboDrawList* list) {
    SnoboDrawEntry* draw = D_80103994;
    SVECTOR* point;
    u32 models;
    s32 count;

    count = list->unk36;
    while (--count != -1) {
        *(MATRIX*)&list->unk44 = *(MATRIX*)&draw->unkC;
        models = D_800C824C[draw->unk0].unk14[draw->unk2];
        if (models != 0) {
            SnoboTmdEntry* entry;
            s32 model = models & 0xFF;
            models = (u32)models >> 8;
            entry = &D_801053B8[D_80105384++];
            entry->unk0 = *(MATRIX*)&list->unk44;
            entry->unk20 = 0;
            entry->unk22 = model;
            entry->unk24 = 0;
            entry->unk28 = 0;
            while (models != 0) {
                SnoboTmdEntry* extra;
                s32 model = models & 0xFF;
                models = (u32)models >> 8;
                extra = &D_801053B8[D_80105384++];
                extra->unk20 = 2;
                extra->unk22 = model;
                extra->unk24 = 0;
                extra->unk28 = 0;
            }
        } else {
            s32 i;
            list->unk64.t[0] = list->unk54.vy;
            list->unk64.t[1] = list->unk54.vz;
            list->unk64.t[2] = list->unk54.pad;
            for (i = 0; i < 6; i++) {
                SnoboTmdEntry* entry;
                point = &((SnoboSection*)draw->unk8)->unk8[D_800B8480[i]];
                list->unk3A4.vx = point->vx;
                list->unk3A4.vy = point->vy;
                list->unk3A4.vz = point->vz;
                gte_SetRotMatrix(&list->unk44);
                gte_ldv0(&list->unk3A4);
                gte_rtv0();
                gte_stlvnl(&list->unk54.vy);
                list->unk54.vy += list->unk64.t[0];
                list->unk54.vz += list->unk64.t[1];
                list->unk54.pad += list->unk64.t[2];
                entry = &D_801053B8[D_80105384++];
                entry->unk0 = *(MATRIX*)&list->unk44;
                entry->unk20 = 0;
                entry->unk22 = 0xAF;
                entry->unk24 = 2;
                entry->unk28 = 0;
            }
        }
        draw++;
    }
}

void func_800A47D0(SnoboDrawList* list) {
    SnoboDrawEntry* entry = D_80103994;
    s16 count = list->unk36;

    while (--count != -1) {
        func_800B3B44(D_800B835C[entry->unk0] + entry->unk2);
        entry++;
    }
}

extern u8 D_800B848C[];
extern s32 (*D_800B84CC[])(SnoboUnit* unit);

void func_800A4A78(SnoboUnit* unit, s16 index);
void func_800A56B8(void);

// Moves a point from pos to next: fills a SnoboUnit on the scratchpad, places
// it in the section with func_800A4A78 and calls the handler of the cell it
// is in (table D_800B84CC, picked through the bytes at D_800B848C). One
// variable holds the two coordinates and then the handler number.
void func_800A4870(VECTOR* pos, VECTOR* next) {
    SnoboUnit* unit = (SnoboUnit*)0x1F800000;
    SVECTOR* points;
    s32 i;
    s32 j;
    s32 value;

    unit->unk8 = 0;
    unit->unk0 = D_80106B04;
    unit->unk2 = D_801069CC;
    unit->unk10 = D_80106AF8;
    unit->unk40.vx = pos->vx >> 12;
    unit->unk40.vz = pos->vz >> 12;
    unit->unk50.vx = next->vx >> 12;
    unit->unk50.vz = next->vz >> 12;
    func_800A4A78(unit, D_801069CC);
    points = unit->unk3C->unk8;
    value = unit->unk34.vx;
    for (i = 0; i < 3; i++) {
        if (value < points[i].pad) {
            break;
        }
    }
    value = unit->unk34.vz;
    for (j = 0; j < 3; j++) {
        if (points[j + 3].pad < value) {
            break;
        }
    }
    value = D_800B848C[j * 4 + i + (unit->unk3C->unk0 << 4)];
    unit->unk6 = D_800B84CC[value](unit);
    if (unit->unk6 != 0 && ++unit->unk8 < 4) {
        *pos = *next;
        ((void (*)(SnoboUnit*, VECTOR*, VECTOR*))func_800A56B8)(unit, pos, next);
    } else {
        D_80106B44.vx = unit->unk34.vx;
        D_80106B44.vz = unit->unk34.vz;
    }
}

SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1);

void func_800A4A78(SnoboUnit* unit, s16 index) {
    SnoboSinCos* angle;
    SnoboPoint* point;
    u16 sin;
    u16 cos;

    unit->unk3C = &D_800B85D8[unit->unk10->unk8[index]];
    angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[index] & 0xFFF];
    sin = angle->sin;
    cos = angle->cos;
    unit->unk14.m[0][0] = cos;
    unit->unk14.m[0][1] = 0;
    unit->unk14.m[0][2] = sin;
    unit->unk14.m[1][0] = 0;
    unit->unk14.m[1][1] = 0x1000;
    unit->unk14.m[1][2] = 0;
    unit->unk14.m[2][0] = -sin;
    unit->unk14.m[2][1] = 0;
    unit->unk14.m[2][2] = cos;
    point = &unit->unk10->unk1C[index];
    unit->unk34.vx = unit->unk40.vx - point->vx;
    unit->unk34.vz = unit->unk40.vz - point->vz;
    ApplyMatrixSV(&unit->unk14, &unit->unk34, &unit->unk34);
}

// Finds the triangle of a section that a point stands on: a box test on each
// corner, then three winding tests with x and z packed as a screen point.
// Returns the triangle number, or -1.
s32 func_800A4B78(SVECTOR* pos, SnoboSection* section, SnoboUnit* unit) {
    SVECTOR* v;
    s32 limit;
    s32 p;
    s32 a;
    s32 b;
    s32 c;
    s32 i;

    limit = section->unk8[6].pad;
    p = ((u16)pos->vx << 16) | (u16)pos->vz;
    for (i = 71; i != -1; i--) {
        if (limit < abs(section->unk8[section->unk254[i][0]].vx - pos->vx)) {
            continue;
        }
        if (limit < abs(section->unk8[section->unk254[i][0]].vz - pos->vz)) {
            continue;
        }
        if (limit < abs(section->unk8[section->unk254[i][1]].vx - pos->vx)) {
            continue;
        }
        if (limit < abs(section->unk8[section->unk254[i][1]].vz - pos->vz)) {
            continue;
        }
        if (limit < abs(section->unk8[section->unk254[i][2]].vx - pos->vx)) {
            continue;
        }
        if (limit < abs(section->unk8[section->unk254[i][2]].vz - pos->vz)) {
            continue;
        }
        *(s32*)&unit->unk60 = *(s32*)section->unk254[i];
        v = &section->unk8[unit->unk60];
        a = (v->vx << 16) | (u16)v->vz;
        v = &section->unk8[unit->unk62];
        c = (v->vx << 16) | (u16)v->vz;
        gte_ldsxy3(p, c, a);
        gte_nclip();
        gte_stopz(&unit->unkC);
        if (unit->unkC < 0) {
            continue;
        }
        v = &section->unk8[unit->unk61];
        b = (v->vx << 16) | (u16)v->vz;
        gte_ldsxy3(p, a, b);
        gte_nclip();
        gte_stopz(&unit->unkC);
        if (unit->unkC < 0) {
            continue;
        }
        gte_ldsxy3(p, b, c);
        gte_nclip();
        gte_stopz(&unit->unkC);
        if (unit->unkC >= 0) {
            break;
        }
    }
    return i;
}

s32 func_800A4DF8(SnoboUnit* unit) {
    unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return 1;
    }
    D_801069D0 = unit->unk4;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A4E60(SnoboUnit* unit) {
    SnoboSinCos* angle;
    SnoboPoint* point;
    u16 sin;
    u16 cos;
    s32 index;

    index = ++unit->unk2;
    if (index >= unit->unk10->unk0) {
        return 2;
    }
    unit->unk3C = &D_800B85D8[unit->unk10->unk8[index]];
    angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[index] & 0xFFF];
    sin = angle->sin;
    cos = angle->cos;
    unit->unk14.m[0][0] = cos;
    unit->unk14.m[0][1] = 0;
    unit->unk14.m[0][2] = sin;
    unit->unk14.m[1][0] = 0;
    unit->unk14.m[1][1] = 0x1000;
    unit->unk14.m[1][2] = 0;
    unit->unk14.m[2][0] = -sin;
    unit->unk14.m[2][1] = 0;
    unit->unk14.m[2][2] = cos;
    point = &unit->unk10->unk1C[index];
    unit->unk34.vx = unit->unk40.vx - point->vx;
    unit->unk34.vz = unit->unk40.vz - point->vz;
    ApplyMatrixSV(&unit->unk14, &unit->unk34, &unit->unk34);
    if (unit->unk34.vz > 0) {
        unit->unk34.vz = 0;
    }
    unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return 1;
    }
    D_801069CC = unit->unk2;
    D_801069D0 = unit->unk4;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A4FF8(SnoboUnit* unit) {
    SnoboSinCos* angle;
    SnoboPoint* point;
    u16 sin;
    u16 cos;
    s32 index;

    --unit->unk2;
    index = unit->unk2;
    if (index < 0) {
        s32 index;
        SnoboSinCos* angle;
        SnoboPoint* point;
        u16 sin;
        u16 cos;

        if (unit->unk10->unk3 == 0xFF) {
            return 1;
        }
        unit->unk0 = unit->unk10->unk3;
        unit->unk10 = &D_800C824C[unit->unk0];
        unit->unk2 = unit->unk10->unk0 - 1;
        index = unit->unk2;
        unit->unk3C = &D_800B85D8[unit->unk10->unk8[index]];
        angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[index] & 0xFFF];
        sin = angle->sin;
        cos = angle->cos;
        unit->unk14.m[0][0] = cos;
        unit->unk14.m[0][1] = 0;
        unit->unk14.m[0][2] = sin;
        unit->unk14.m[1][0] = 0;
        unit->unk14.m[1][1] = 0x1000;
        unit->unk14.m[1][2] = 0;
        unit->unk14.m[2][0] = -sin;
        unit->unk14.m[2][1] = 0;
        unit->unk14.m[2][2] = cos;
        point = &unit->unk10->unk1C[index];
        unit->unk34.vx = unit->unk40.vx - point->vx;
        unit->unk34.vz = unit->unk40.vz - point->vz;
        ApplyMatrixSV(&unit->unk14, &unit->unk34, &unit->unk34);
        unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
        if (unit->unk4 < 0) {
            return 1;
        }
        D_80106B04 = unit->unk0;
        D_80106AF8 = unit->unk10;
    } else {
        unit->unk3C = &D_800B85D8[unit->unk10->unk8[index]];
        angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[index] & 0xFFF];
        sin = angle->sin;
        cos = angle->cos;
        unit->unk14.m[0][0] = cos;
        unit->unk14.m[0][1] = 0;
        unit->unk14.m[0][2] = sin;
        unit->unk14.m[1][0] = 0;
        unit->unk14.m[1][1] = 0x1000;
        unit->unk14.m[1][2] = 0;
        unit->unk14.m[2][0] = -sin;
        unit->unk14.m[2][1] = 0;
        unit->unk14.m[2][2] = cos;
        point = &unit->unk10->unk1C[index];
        unit->unk34.vx = unit->unk40.vx - point->vx;
        unit->unk34.vz = unit->unk40.vz - point->vz;
        ApplyMatrixSV(&unit->unk14, &unit->unk34, &unit->unk34);
        unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
        if (unit->unk4 < 0) {
            return 1;
        }
    }
    D_801069CC = unit->unk2;
    D_801069D0 = unit->unk4;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A52E4(SnoboUnit* unit) {
    unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return func_800A4E60(unit);
    }
    D_801069D0 = unit->unk4;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A5350(SnoboUnit* unit) {
    if (D_800C824C[unit->unk10->unk4].unk2 != 0) {
        return 3;
    }
    unit->unk0 = unit->unk10->unk4;
    return func_800A53A0(unit);
}

s32 func_800A53A0(SnoboUnit* unit) {
    SnoboSinCos* angle;
    SnoboPoint* point;
    u16 sin;
    u16 cos;

    unit->unk10 = &D_800C824C[unit->unk0];
    unit->unk2 = 0;
    unit->unk3C = &D_800B85D8[unit->unk10->unk8[0]];
    angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[0] & 0xFFF];
    sin = angle->sin;
    cos = angle->cos;
    unit->unk14.m[0][0] = cos;
    unit->unk14.m[0][1] = 0;
    unit->unk14.m[0][2] = sin;
    unit->unk14.m[1][0] = 0;
    unit->unk14.m[1][1] = 0x1000;
    unit->unk14.m[1][2] = 0;
    unit->unk14.m[2][0] = -sin;
    unit->unk14.m[2][1] = 0;
    unit->unk14.m[2][2] = cos;
    point = unit->unk10->unk1C;
    unit->unk34.vx = unit->unk40.vx - point->vx;
    unit->unk34.vz = unit->unk40.vz - point->vz;
    ApplyMatrixSV(&unit->unk14, &unit->unk34, &unit->unk34);
    unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return 1;
    }
    D_80106B04 = unit->unk0;
    D_801069CC = unit->unk2;
    D_801069D0 = unit->unk4;
    D_80106AF8 = unit->unk10;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A5520(SnoboUnit* unit) {
    if (D_800C824C[unit->unk10->unk5].unk2 != 0) {
        return 4;
    }
    unit->unk0 = unit->unk10->unk5;
    return func_800A53A0(unit);
}

s32 func_800A5570(SnoboUnit* unit) {
    unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        if (D_800C824C[unit->unk10->unk4].unk2 != 0) {
            return 3;
        }
        unit->unk0 = unit->unk10->unk4;
        return func_800A53A0(unit);
    }
    D_801069D0 = unit->unk4;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A5610(SnoboUnit* unit) {
    unit->unk4 = func_800A4B78(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        if (D_800C824C[unit->unk10->unk5].unk2 != 0) {
            return 4;
        }
        unit->unk0 = unit->unk10->unk5;
        return func_800A53A0(unit);
    }
    D_801069D0 = unit->unk4;
    D_80106B4C = unit->unk63;
    return 0;
}

s32 func_800A56B0(void) { return 1; }

void func_800A56B8(void) {
    s32 angle;

    if ((u8)D_800DDE64.unkC == 2 || D_800DDE64.unk14 < 0x80) {
        D_800DDE64.unk34.vx = 0;
        D_800DDE64.unk34.vz = 0;
    } else {
#ifdef PLATFORM_PSYZ
        // the unit func_800A4870 left in the PS1's a0: the one on the scratchpad
        angle = func_800A5744((SnoboUnit*)0x1F800000);
#else
        angle = func_800A5744();
#endif
        if (angle > 0x800) {
            angle = 0x1000 - angle;
        }
        func_800AA188(&D_800DDE64, angle);
    }
}

// func_800A56B8 calls this with no argument: the unit is what the caller's
// caller left in the first argument register.
s32 func_800A5744(SnoboUnit* unit) {
    SnoboSinCos* entry;
    s32 angle;
    s32 target;
    s16 segment;
    u16 sin;
    u16 cos;

    unit->unk10 = D_80106AF8;
    unit->unk2 = D_801069CC;
    unit->unk3C = &D_800B85D8[unit->unk10->unk8[unit->unk2]];
    target = ratan2(D_800DDE64.unk34.vx, D_800DDE64.unk34.vz) & 0xFFF;
    if (unit->unk6 == 1) {
        segment = D_801069D0 / 6;
        angle = unit->unk3C->unk8[segment + 8].pad + unit->unk10->unk18[unit->unk2] + 0x800;
    } else if (unit->unk6 > 0) {
        if (unit->unk6 < 5) {
            angle = (s16)D_801053B4 + 0x400;
        }
    }
    angle = (0x800 - (target - (angle & 0x7FF))) * 2 & 0xFFF;
    entry = &LIBGTE_CSTBL_rcossin_tbl[angle];
    sin = entry->sin;
    cos = entry->cos;
    unit->unk14.m[0][0] = cos;
    unit->unk14.m[0][1] = 0;
    unit->unk14.m[0][2] = sin;
    unit->unk14.m[1][0] = 0;
    unit->unk14.m[1][1] = 0x1000;
    unit->unk14.m[1][2] = 0;
    unit->unk14.m[2][0] = -sin;
    unit->unk14.m[2][1] = 0;
    unit->unk14.m[2][2] = cos;
    ApplyMatrixLV(&unit->unk14, &D_800DDE64.unk34, &D_800DDE64.unk34);
    return angle;
}

s32 func_800A58F0(SVECTOR* p, SVECTOR* a, SVECTOR* b, SVECTOR* c) {
    s32 x;
    s32 den;
    s32 z;

    x = ((a->vy - b->vy) * (a->vz - c->vz) - (a->vy - c->vy) * (a->vz - b->vz)) * (a->vx - p->vx);
    den = (a->vz - b->vz) * (a->vx - c->vx) - (a->vz - c->vz) * (a->vx - b->vx);
    z = ((a->vx - b->vx) * (a->vy - c->vy) - (a->vx - c->vx) * (a->vy - b->vy)) * (a->vz - p->vz);
    if (den != 0) {
        den = (x + z) / den;
    }
    return den + a->vy;
}

extern u16 D_80106B00;

s16 func_800A59E0(SVECTOR* pos, SnoboSection* section) {
    s32 width = section->unk4;

    if (width > 0) {
        D_80106B00 = -ratan2(pos->vz, width + pos->vx);
    } else if (width < 0) {
        D_80106B00 = ratan2(pos->vz, section->unk8[6].vx - pos->vx - width);
    } else {
        D_80106B00 = 0;
    }
    return D_80106AF8->unk18[D_801069CC] + D_80106B00;
}

void func_800A5A9C(SVECTOR* dir, SVECTOR* rot) {
    rot->vx = ratan2(-dir->vz, dir->vy);
    rot->vy = 0;
    rot->vz = ratan2(dir->vx, dir->vy);
}

extern MATRIX D_80106A34;

void func_800A5AF8(s32 node, s32 index, SVECTOR* out, SnoboView* view) {
    s32 section;
    u8* tri;
    SVECTOR* verts;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;
    s32 x1;
    s32 y1;
    s32 z1;
    s32 x2;
    s32 y2;
    s32 z2;

    if (index >= 0) {
        section = D_80106AF8->unk8[node];
        tri = D_800B85D8[section].unk254[index];
        verts = D_800B85D8[section].unk8;
        a = &verts[tri[0]];
        b = &verts[tri[1]];
        c = &verts[tri[2]];
        x1 = b->vx - a->vx;
        y1 = b->vy - a->vy;
        z1 = b->vz - a->vz;
        x2 = c->vx - b->vx;
        y2 = c->vy - b->vy;
        z2 = c->vz - b->vz;
        view->unk10.vx = (z1 * y2 - y1 * z2) >> 3;
        view->unk10.vy = (z1 * x2 - x1 * z2) >> 3;
        view->unk10.vz = (y1 * x2 - x1 * y2) >> 3;
        ApplyMatrixSV(&D_80106A34, &view->unk10, out);
    }
}

void func_800A5C54(SVECTOR* pos, SnoboSection* section, SnoboView* view) {
    s32 node = D_801069CC;
    SnoboCourse* course = D_80106AF8;
    s32 radius = section->unk4;
    s32 height = course->unk1C[node].vy;
    SVECTOR* points = D_800B85D8[course->unk8[node]].unk8;
    s32 nearHeight = ((height + (height + points[6].vy)) >> 1) - D_80106A60.vy;
    s32 farEdge = height + points[48].vy;
    s32 farHeight;
    s32 angle;
    s32 result;
    u16 sin;
    u16 cos;
    SnoboSinCos* entry;

    farHeight = ((height + points[42].vy + farEdge) >> 1) - D_80106A60.vy;
    if (radius != 0) {
        MATRIX* matrix = &view->unk40;
        angle = (s16)D_80106B00;
        view->unk10.vy = 0;
        view->unk10.vz = 0;
        entry = &LIBGTE_CSTBL_rcossin_tbl[angle & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[0][0] = cos;
        view->unk40.m[2][2] = cos;
        view->unk40.m[2][0] = -sin;
        if (radius > 0) {
            view->unk10.vx = radius + section->unk8[3].vx;
            ApplyMatrixSV(matrix, &view->unk10, &view->unk10);
            view->unk10.vx -= radius;
        } else {
            radius = section->unk8[3].vx - radius;
            view->unk10.vx = -radius;
            ApplyMatrixSV(matrix, &view->unk10, &view->unk10);
            view->unk10.vx += radius + section->unk8[3].vx;
        }
        nearHeight +=
            ((farHeight - nearHeight) * ((s16)D_80106B00 < 0 ? -(s16)D_80106B00 : (s16)D_80106B00)) / section->unk6;
    } else {
        view->unk10.vx = section->unk8[3].vx;
        view->unk10.vz = pos->vz;
        nearHeight += ((farHeight - nearHeight) * pos->vz) / section->unk8[5].pad;
    }
    result = nearHeight;
    farHeight = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy + 0x40;
    if (farHeight < result) {
        result = farHeight;
    }
    D_80103D04.unk8.vy = result;
    D_80103D04.unk8.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    D_80103D04.unk8.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
}

void func_800A5F00(SnoboView* view) {
    s32 angle;
    s32 difference;
    s16 speed;
    s32 speedBits;
    s32 current;
    SnoboCameraWork* camera;

    if (D_801069CC < 0) {
        return;
    }
    camera = &D_80103D04;
    switch (D_800B84F0[(u8)D_800DDE64.unkC]) {
    case 1:
        if (D_800DDE64.unk14 > 0x80) {
            angle = ratan2(-D_800DDE64.unk34.vx, -D_800DDE64.unk34.vz) & 0xFFF;
        } else {
        case 2:
            angle = (s16)D_801053B4;
        }
        difference = (angle - (s16)D_801053B4) & 0xFFF;
        if (difference > 0x400 && difference < 0xC00) {
            angle = (angle + 0x800) & 0xFFF;
        }
        difference = (angle - (s16)D_801053B4) & 0xFFF;
        if (difference > 0x200 && difference < 0x800) {
            angle = (s16)D_801053B4 + 0x200;
        } else if (difference > 0x800 && difference < 0xE00) {
            angle = (s16)D_801053B4 - 0x200;
        }
        speed = D_800DDE64.unk14;
        speed >>= 4;
        speedBits = (u32)speed << 16;
        // Identical arms preserve the signed-short speed conversion.
        if (difference != 0) {
            angle = (0x800 - angle) & 0xFFF;
        } else {
            angle = (0x800 - angle) & 0xFFF;
        }
        difference = speedBits >> 16;
        if (difference < 4) {
            difference = 4;
        }
        camera->unk0.vy = func_800AA140(angle, camera->unk0.vy, difference);
        break;
    }
    if (D_80106AF8->unkC[D_801069CC] & 8) {
        angle = 0x20;
    } else if (D_800DDE64.unk12 > 8) {
        angle = 0x80;
    } else {
        angle = *(s16*)D_800B85D8[D_80106AF8->unk8[D_801069CC]].unk2 * 3;
    }
    angle += 0x40;
    current = camera->unk0.vx;
    angle -= current;
    if (angle != 0) {
        if (angle > 0) {
            current += 4;
        } else {
            current -= 4;
        }
        camera->unk0.vx = current;
    }
    camera->unk0.vz = 0;
    RotMatrix(&D_80103D04.unk0, &D_801069FC);
    ApplyMatrixSV(&D_801069FC, &D_80103D04.unk8, &view->unk10);
    D_801069FC.t[0] = -view->unk10.vx;
    D_801069FC.t[1] = 0x80 - view->unk10.vy;
    D_801069FC.t[2] = 0x140 - view->unk10.vz;
    view->unk10.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    view->unk10.vy = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy;
    view->unk10.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    SetRotMatrix(&D_801069FC);
    SetTransMatrix(&D_801069FC);
    gte_ldv0(&view->unk10);
    gte_rtps();
    gte_stsxy(view);
    angle = ((DVECTOR*)&view->unk0)->vy;
    if (angle < 0) {
        angle = -angle;
    } else if (angle > 0x40) {
        angle = (0x40 - angle) * 2;
    } else {
        angle = 0;
    }
    D_801069FC.t[1] += angle;
}

static inline void SnoboUpdateCameraHeading(SnoboCameraWork* work) {
    s32 heading;
    s32 difference;
    s16 step;

    switch (D_800B84F0[(u8)D_800DDE64.unkC]) {
    case 1:
        if (D_800DDE64.unk14 > 0x80) {
            heading = ratan2(-D_800DDE64.unk34.vx, -D_800DDE64.unk34.vz) & 0xFFF;
        } else {
            heading = D_801053B4;
        }
        break;
    case 2:
        heading = D_801053B4;
        break;
    default:
        return;
    }
    if (((heading - D_801053B4) & 0xFFF) > 0x400 && ((heading - D_801053B4) & 0xFFF) < 0xC00) {
        heading = (heading + 0x800) & 0xFFF;
    }
    difference = (heading - D_801053B4) & 0xFFF;
    if (difference > 0x200 && difference < 0x800) {
        heading = D_801053B4 + 0x200;
    } else if (difference > 0x800 && difference < 0xE00) {
        heading = D_801053B4 - 0x200;
    }
    step = D_800DDE64.unk14 >> 4;
    if (step < 4) {
        step = 4;
    }
    work->unk0.vy = func_800AA140((0x800 - heading) & 0xFFF, work->unk0.vy, step);
}

void func_800A627C(SnoboView* view, s32 mode) {
    s16 screenY;
    s32 courseHeading;
    s16 pitch;
    MATRIX* matrix;
    SVECTOR* point;
    SnoboCameraWork* work;
    SnoboCamera* camera;

    if (D_801069CC < 0) {
        return;
    }
    work = &D_80103D04;
    camera = &D_800B8384;
    if (mode == 1) {
        courseHeading = D_801053B4;
        D_80103D04.unk0.vy = func_800AA140(((u16)D_800B8384.unk2 - courseHeading) & 0xFFF, D_80103D04.unk0.vy, 0x40);
    } else {
        SnoboUpdateCameraHeading(work);
    }
    if (D_80106AF8->unkC[D_801069CC] & 8) {
        pitch = 0x20;
    } else if (D_800DDE64.unk12 > 8) {
        pitch = 0x80;
    } else {
        pitch = *(s16*)D_800B85D8[D_80106AF8->unk8[D_801069CC]].unk2 * 3;
    }
    pitch += camera->unk0;
    if (mode == 1 && (D_801053A0 & 1)) {
        work->unk0.vx = pitch;
    } else {
        pitch -= work->unk0.vx;
        if (pitch != 0) {
            work->unk0.vx += pitch > 0 ? 4 : -4;
        }
    }
    work->unk0.vz = camera->unk4;
    matrix = &view->unk40;
    RotMatrix(&D_80103D04.unk0, matrix);
    point = &view->unk10;
    ApplyMatrixSV(matrix, &D_80103D04.unk8, point);
    view->unk40.t[0] = camera->unk8 - view->unk10.vx;
    view->unk40.t[1] = camera->unkA - view->unk10.vy;
    view->unk40.t[2] = camera->unkC - view->unk10.vz;
    view->unk10.vx = (D_800DDE64.unk24.vx >> 12) - (u16)D_80106A60.vx;
    view->unk10.vy = (D_800DDE64.unk24.vy >> 12) - (u16)D_80106A60.vy;
    view->unk10.vz = (D_800DDE64.unk24.vz >> 12) - (u16)D_80106A60.vz;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    gte_ldv0(point);
    gte_rtps();
    gte_stsxy(view);
    screenY = view->unk0 >> 16;
    if (screenY < 0) {
        pitch = -screenY;
    } else if (screenY > 0x40) {
        pitch = 0x40 - screenY;
        pitch <<= 1;
    } else {
        pitch = 0;
    }
    view->unk40.t[1] += pitch;
    D_801069FC = view->unk40;
}

SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1);
void func_800A66D0(SnoboView* view);

void func_800A66D0(SnoboView* view) {
    u16 heading = *(u16*)&D_80106A2C.unk0;

    D_80103D04.unk8.vx = (D_800DDE64.unk24.vx >> 12) - D_80106A60.vx;
    D_80103D04.unk8.vy = (D_800DDE64.unk24.vy >> 12) - D_80106A60.vy;
    D_80103D04.unk8.vz = (D_800DDE64.unk24.vz >> 12) - D_80106A60.vz;
    D_80103D04.unk0.vx = D_800B8384.unk0;
    heading = D_800B8384.unk2 - heading;
    D_80103D04.unk0.vy = heading & 0xFFF;
    D_80103D04.unk0.vz = D_800B8384.unk4;
    RotMatrix(&D_80103D04.unk0, &view->unk40);
    ApplyMatrixSV(&view->unk40, &D_80103D04.unk8, &view->unk10);
    view->unk40.t[0] = D_800B8384.unk8 - view->unk10.vx;
    view->unk40.t[1] = D_800B8384.unkA - view->unk10.vy;
    view->unk40.t[2] = D_800B8384.unkC - view->unk10.vz;
    D_801069FC = view->unk40;
}

void func_800A6854(SnoboView* view) {
    s16 speed = D_800B8384.unk6;

    if (speed < 0x40) {
        speed++;
        D_800B8384.unk6 = speed;
    }
    D_800B8384.unk2 -= speed >> 4;
    if (D_800B8384.unkA > 0x30) {
        D_800B8384.unkA--;
    }
    if (D_800B8384.unkC > 0x100) {
        D_800B8384.unkC--;
    }
    func_800A66D0(view);
}

extern SVECTOR D_800B8510[6];
extern CVECTOR D_800B8540[3];

// Draws three lines, each between two points of D_800B8510, seen through the
// given matrix.
void func_800A68FC(MATRIX* matrix) {
    SVECTOR point;
    s32 otz;
    LINE_F2* line;
    SVECTOR* src;
    s32 i;

    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    line = (LINE_F2*)D_8010538C;
    src = D_800B8510;
    for (i = 0; i < 3; i++, line++) {
        setLineF2(line);
        line->r0 = D_800B8540[i].r;
        line->g0 = D_800B8540[i].g;
        line->b0 = D_800B8540[i].b;
        point.vx = src->vx;
        point.vy = src->vy;
        point.vz = src->vz;
        src++;
        gte_ldv0(&point);
        gte_rtps();
        gte_stsxy(&line->x0);
        gte_stszotz(&otz);
        point.vx = src->vx;
        point.vy = src->vy;
        point.vz = src->vz;
        src++;
        gte_ldv0(&point);
        gte_rtps();
        gte_stsxy(&line->x1);
        gte_stszotz(&otz);
        addPrim(D_80105380, line);
    }
    D_8010538C = (u8*)line;
}

// Sets the matrix of the player's section and draws one shaded triangle
// through it. It keeps the section number in the first word of the scratchpad.
void func_800A6AD4(SnoboView* work, SVECTOR* corners) {
    SnoboSinCos* entry;
    SnoboPoint* point;
    MATRIX* turn;
    u_long* prim;
    s32 angle;
    s16 sin;
    s16 cos;

    work->unk0 = D_801069CC;
    angle = D_80106AF8->unk18[D_801069CC];
    entry = &LIBGTE_CSTBL_rcossin_tbl[angle & 0xFFF];
    sin = entry->sin;
    cos = entry->cos;
    work->unk40.m[1][1] = 0x1000;
    work->unk40.m[0][1] = 0;
    work->unk40.m[1][0] = 0;
    work->unk40.m[1][2] = 0;
    work->unk40.m[2][1] = 0;
    work->unk40.m[0][2] = sin;
    work->unk40.m[2][0] = -sin;
    work->unk40.m[0][0] = cos;
    work->unk40.m[2][2] = cos;
    point = &D_80106AF8->unk1C[work->unk0];
    work->unk40.t[0] = point->vx - D_80106A60.vx;
    work->unk40.t[1] = point->vy - D_80106A60.vy;
    work->unk40.t[2] = point->vz - D_80106A60.vz;
    turn = &work->unk40;
    gte_SetRotMatrix(&D_801069FC);
    gte_ldclmv(turn);
    gte_rtir();
    gte_stclmv(turn);
    gte_ldclmv((char*)turn + 2);
    gte_rtir();
    gte_stclmv((char*)turn + 2);
    gte_ldclmv((char*)turn + 4);
    gte_rtir();
    gte_stclmv((char*)turn + 4);
    gte_SetTransMatrix(&D_801069FC);
    gte_ldlv0((char*)turn + 20);
    gte_rt();
    gte_stlvl((char*)turn + 20);
    gte_SetRotMatrix(turn);
    gte_SetTransMatrix(turn);
    prim = (u_long*)D_8010538C;
    SNOBO_TAG(prim, 0x06000000);
    prim[SNOBO_W(1)] = 0x30F08080;
    prim[SNOBO_W(3)] = 0x80F080;
    prim[SNOBO_W(5)] = 0x8080F0;
    gte_ldv3(&corners[0], &corners[1], &corners[2]);
    gte_rtpt();
    gte_stsxy3(&prim[SNOBO_W(2)], &prim[SNOBO_W(4)], &prim[SNOBO_W(6)]);
    AddPrim(D_80105380 + 1, prim);
    D_8010538C = (u8*)(prim + SNOBO_N(7));
}

// One band of the sky: where it starts below the horizon, its height, and
// the colour words of its upper and lower edge.
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ u_long unk4;
    /* 0x8 */ u_long unk8;
} SnoboSkyBand; // size:0xC

extern SnoboSkyBand D_800B854C[];

// Draws the background: one flat tile indoors, or three shaded bands that
// follow the camera pitch, with a tile above them when the first band is low.
void func_800A6E18(void) {
    u_long* prim = (u_long*)D_8010538C;
    OT_TYPE* ot = D_80105380 + 0xFFF;
    SnoboSkyBand* band;
    s32 top;
    s32 y;
    s32 bottom;
    s32 i;

    if (D_80106AF8->unkC[D_801069CC] & 2) {
        SNOBO_TAG(prim, 0x03000000);
        prim[SNOBO_W(1)] = 0x60F0A050;
        prim[SNOBO_W(2)] = 0xFF88FF60;
        prim[SNOBO_W(3)] = 0x00F00140;
        addPrim(ot, prim);
        D_8010538C = (u8*)(prim + SNOBO_N(4));
        return;
    }
    band = D_800B854C;
    top = -(D_80103D04.unk0.vx >> 2) + 0x20;
    for (i = 2; i != -1; i--) {
        SNOBO_TAG(prim, 0x08000000);
        prim[SNOBO_W(1)] = prim[SNOBO_W(3)] = band->unk4;
        prim[SNOBO_W(5)] = prim[SNOBO_W(7)] = band->unk8;
        y = top + band->unk0;
        prim[SNOBO_W(2)] = (y << 16) | 0xFF60;
        prim[SNOBO_W(4)] = (y << 16) | 0xA0;
        bottom = y + band->unk2;
        prim[SNOBO_W(6)] = (bottom << 16) | 0xFF60;
        prim[SNOBO_W(8)] = (bottom << 16) | 0xA0;
        addPrim(ot, prim);
        prim += SNOBO_N(9);
        band++;
    }
    if (y >= -0x77) {
        SNOBO_TAG(prim, 0x03000000);
        prim[SNOBO_W(1)] = 0x60D75C0F;
        prim[SNOBO_W(2)] = 0xFF88FF60;
        prim[SNOBO_W(3)] = (-(y + 0x78) << 16) | 0x140;
        addPrim(ot, prim);
        prim += SNOBO_N(4);
    }
    D_8010538C = (u8*)prim;
}

void func_800A7030(s32 level, OT_TYPE* ot) {
    u_long* prim = (u_long*)D_8010538C;

    level |= (level << 16) | (level << 8);
    SNOBO_TAG(prim, 0x03000000);
    prim[SNOBO_W(1)] = level | 0x62000000;
    prim[SNOBO_W(2)] = 0xFF88FF60;
    prim[SNOBO_W(3)] = 0x00F00140;
    AddPrim(ot, prim);
    prim += SNOBO_N(4);
    SetDrawMode((DR_MODE*)prim, 1, 0, getTPage(0, 2, 0, 0), NULL);
    AddPrim(ot, prim);
    D_8010538C = (u8*)(prim + SNOBO_N(3));
}

void func_800A7108(s32 level, OT_TYPE* ot) {
    u_long* prim = (u_long*)D_8010538C;

    level |= (level << 16) | (level << 8);
    SNOBO_TAG(prim, 0x03000000);
    prim[SNOBO_W(1)] = level | 0x62000000;
    prim[SNOBO_W(2)] = 0xFF88FF60;
    prim[SNOBO_W(3)] = 0x00F00140;
    AddPrim(ot, prim);
    prim += SNOBO_N(4);
    SetDrawMode((DR_MODE*)prim, 1, 0, getTPage(0, 1, 0, 0), NULL);
    AddPrim(ot, prim);
    D_8010538C = (u8*)(prim + SNOBO_N(3));
}

void func_800A71E0(s32 color, OT_TYPE* ot) {
    u_long* prim = (u_long*)D_8010538C;

    SNOBO_TAG(prim, 0x03000000);
    prim[SNOBO_W(1)] = (color & 0xFFFFFF) | 0x61000000;
    prim[SNOBO_W(2)] = 0xFF88FF60;
    prim[SNOBO_W(3)] = 0x00F00140;
    AddPrim(ot, prim);
    D_8010538C = (u8*)(prim + SNOBO_N(4));
}

extern s16 D_800B856E[];
extern s16 D_80105390;
extern s16 D_80105392;
extern s16 D_80105394;

void func_800A7258(void) {
    s16 falls = (s16)D_801069D4 / 3;
    u32 time;
    s32 seconds;
    s32 value;
    s32 bonus;

    value = 30 - falls;
    if (value < 0) {
        value = 0;
    }
    D_80105390 = value;
    time = D_80106AFC.unk0;
    seconds = ((time >> 16) & 0xF) + ((time >> 20) & 0xF) * 10 + ((time >> 24) & 0xF) * 60 + (time >> 28) * 3600;
    value = (seconds - D_800B856E[D_80106A28]) >> 1;
    value = 30 - value;
    if (value > 30) {
        value = 30;
    } else if (value < 0) {
        value = 0;
    }
    D_80105392 = value;
    bonus = (s16)D_801069BC;
    if (bonus > 0x28) {
        bonus = 0x28;
    }
    D_80105394 = bonus;
    D_80105396.unk0 = D_80105390 + value + bonus;
}

void func_800A738C(s32 arg0, s32* arg1) {
    SnoboUnit* unit = (SnoboUnit*)0x1F800000;
    MATRIX* matrix = &unit->unk14;
    SnoboClock result;

    unit->unk0 = D_80106B04;
    unit->unk2 = D_801069CC;
    unit->unk10 = D_80106AF8;
    unit->unk40.vx = D_80106B54.vx >> 12;
    unit->unk40.vz = D_80106B54.vz >> 12;
    unit->unk3C = &D_800B85D8[unit->unk10->unk8[unit->unk2]];
    {
        SnoboSinCos* angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[unit->unk2] & 0xFFF];
        u16 sin = angle->sin;
        u16 cos = angle->cos;
        SnoboPoint* point;
        matrix->m[0][0] = cos;
        unit->unk14.m[0][1] = 0;
        unit->unk14.m[0][2] = sin;
        unit->unk14.m[1][0] = 0;
        unit->unk14.m[1][1] = 0x1000;
        unit->unk14.m[1][2] = 0;
        unit->unk14.m[2][0] = -sin;
        unit->unk14.m[2][1] = 0;
        unit->unk14.m[2][2] = cos;
        point = &unit->unk10->unk1C[unit->unk2];
        unit->unk34.vx = unit->unk40.vx - point->vx;
        unit->unk34.vz = unit->unk40.vz - point->vz;
        ApplyMatrixSV(matrix, &unit->unk34, &unit->unk34);
    }
    unit->unk64 = unit->unk34.vz;
    unit->unk40.vx = D_800DDE64.unk24.vx >> 12;
    unit->unk40.vz = D_800DDE64.unk24.vz >> 12;
    unit->unk3C = &D_800B85D8[unit->unk10->unk8[unit->unk2]];
    {
        SnoboSinCos* angle = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[unit->unk2] & 0xFFF];
        u16 sin = angle->sin;
        u16 cos = angle->cos;
        SnoboPoint* point;
        matrix->m[0][0] = cos;
        unit->unk14.m[0][1] = 0;
        unit->unk14.m[0][2] = sin;
        unit->unk14.m[1][0] = 0;
        unit->unk14.m[1][1] = 0x1000;
        unit->unk14.m[1][2] = 0;
        unit->unk14.m[2][0] = -sin;
        unit->unk14.m[2][1] = 0;
        unit->unk14.m[2][2] = cos;
        point = &unit->unk10->unk1C[unit->unk2];
        unit->unk34.vx = unit->unk40.vx - point->vx;
        unit->unk34.vz = unit->unk40.vz - point->vz;
        ApplyMatrixSV(matrix, &unit->unk34, &unit->unk34);
    }
    unit->unk68 = unit->unk34.vz;
    unit->unk6C = abs(unit->unk64 - unit->unk68);
    if (unit->unk6C != 0) {
        unit->unk64 = func_800ACA34(unit->unk64 * 167 / unit->unk6C);
        func_800AB4DC(&result, D_8010397C, unit->unk64);
        D_80106AFC = result;
    }
    D_80106AFC.unk0 &= ~0xF;
}

// Eight words for each course.
extern u32 D_800B8558[];

s32 func_800A7758(void) {
    u32 value;
    u32* limit;
    s32 i;

    if (D_801053A4 == 0) {
        value = D_80105396.unk0;
        if (value >= 100) {
            return 8;
        }
        if (value >= 70) {
            return 9;
        }
        if (value >= 30) {
            return 10;
        }
        return 11;
    }
    limit = &D_800B8558[D_80106A28 * 8];
    value = D_80106AFC.unk0;
    i = 0;
    while (value >= *limit) {
        limit++;
        i++;
    }
    return i;
}

void func_800A7804(void) {
    func_800A1CC4();
    func_800A1E30();
    func_800A2EF0(0, 0, 0x10);
    func_800A71E0(0xFFFFFF, D_80105380);
    D_800E194C = func_800A06CC;
}

typedef struct {
    /* 0x00 */ s16 vx;
    /* 0x02 */ s16 vy;
    /* 0x04 */ s16 vz;
} SnoboAngles; // size:0x6

// unk2 is the number of words that func_800A7E88 copies.
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32* unk4;
    /* 0x08 */ SnoboAngles* unk8;
    /* 0x0C */ u8 (*unkC)[4];
    /* 0x10 */ s32* unk10;
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ s16* unk18;
    /* 0x1C */ s16* unk1C;
    /* 0x20 */ s16* unk20;
    /* 0x24 */ s16* unk24;
    /* 0x28 */ s16* unk28;
    /* 0x2C */ s16* unk2C;
    /* 0x30 */ s16* unk30;
    /* 0x34 */ s16* unk34;
} SnoboKeys;

extern SnoboKeys* D_80103E5C;

// The handlers in the table at D_800DDF1C take a pointer to the current
// script command. D_80103E40 is the position in the script.
extern s16 D_800D1D8E;
extern s16 D_800D1D90;
extern s16 D_80103E2C;
extern s16 D_80103E30;
extern u16 D_80103E40;
extern u8 D_80103E44[4];
extern u8 D_80103E48[4];
extern u8 D_80103E4C[4];
extern u8 D_80103E50;
extern u8 D_80103E54;

extern s32 (*D_800DDF1C[])(u8* script);

void func_800A7D48(s32 frames, s32 curve);
void func_800A7860(void);
void func_800A7ECC(void);

// Runs the script of the player's state until a handler returns non-zero.
void func_800A7860(void) {
    u8* script;
    s32 i;

    // Dead if/else preserves the scan loop layout.
    if (D_800D1D8E != 0) {
        i = D_80103E50 * 3;
        i += D_80103E54;
    } else {
        i = D_80103E54 * 5;
        i -= D_80103E50;
    }
    for (i = 0; i < 4; i++) {
        if (D_80103E44[i] != 0 && D_80103E48[i] != 0) {
            D_80103E40 = D_80103E4C[i];
            D_80103E48[i] = 0;
            D_80103E44[i] = 0;
            D_800D1D8E = 0;
            break;
        }
    }
    if (D_800D1D8E == 0) {
        while (1) {
            script = D_80103E5C->unkC[(u8)D_800DDE64.unkC * 64 + (s16)D_80103E40];
            if (*script >= 0xE) {
                break;
            }
            if (D_800DDF1C[*script](script) != 0) {
                break;
            }
        }
    }
    func_800A7ECC();
}

s32 func_800A7984(u8* script) { return 1; }

s32 func_800A798C(u8* script) {
    D_800D1D90 = script[1];
    func_800A7D48(script[2], script[3]);
    D_80103E40++;
    return 1;
}

extern u8 D_80103E34[4];
extern u8 D_80103E38[4];
extern s16 D_80103E3C;

s32 func_800A79E0(u8* script) {
    if (D_80103E3C >= 3) {
        return 1;
    }
    D_80103E34[++D_80103E3C] = D_80103E40 + 1;
    D_80103E38[D_80103E3C] = script[1];
    D_80103E40++;
    return 0;
}

s32 func_800A7A70(u8* script) {
    if (D_80103E3C <= 0) {
        return 1;
    }
    if (D_80103E38[D_80103E3C] != 0) {
        D_80103E38[D_80103E3C]--;
        D_80103E40 = D_80103E34[D_80103E3C];
    } else {
        D_80103E3C--;
        D_80103E40++;
    }
    return 0;
}

s32 func_800A7AFC(u8* script) {
    D_80103E40 = script[1];
    return 0;
}

s32 func_800A7B10(u8* script) {
    D_80103E44[script[1]] = 1;
    D_80103E48[script[1]] = 0;
    D_80103E4C[script[1]] = script[2];
    D_80103E40++;
    return 0;
}

s32 func_800A7B68(u8* script) { return 1; }

s32 func_800A7B70(u8* script) {
    D_800DDE64.unkC = script[1];
    return 1;
}

s32 func_800A7B84(u8* script) {
    D_800DDE64.unk34.vy = -script[1] << 9;
    D_800DDE64.unk34.pad = 0x1000;
    D_800DDE64.unk12 = 1;
    D_80103E40++;
    return 0;
}

extern u16 D_800DDF54[];

s32 func_800A7BCC(u8* script) {
    u16 pad = D_801053A0;

    if (script[2] != 0) {
        pad = ~pad;
    }
    if (pad & D_800DDF54[script[1]]) {
        D_80103E40++;
        return 0;
    }
    return 1;
}

s32 func_800A7C34(u8* script) {
    if (D_80103E50) {
        D_80103E40 = script[D_80103E50];
    } else {
        D_80103E40++;
    }
    return 0;
}

s32 func_800A7C78(u8* script) {
    D_80103E44[script[1]] = 0;
    D_80103E40++;
    return 0;
}

s32 func_800A7CA8(u8* script) {
    D_80103E54 = script[1];
    D_80103E40++;
    return 0;
}

extern u16 D_800DDF64[];

s32 func_800A7CD0(u8* script) {
    g_AkaoCmd.opcode = script[1] + 0x27;
    g_AkaoCmd.params[0] = script[3];
    g_AkaoCmd.params[1] = D_800DDF64[script[2]];
    AkaoExec();
    D_80103E40++;
    return 0;
}

extern s32 (*D_800D1D94[])(s32 t);
extern SVECTOR D_80103D14;
extern SVECTOR D_80103D1C;
extern s16 D_80103D24[];
extern s16 D_80103DA4[];
extern s32 (*D_80103E24)(s32 t);
extern s16 D_80103E28;
extern SVECTOR D_80106A54;
extern s16 D_80106A74[];

void func_800A7E88(s32* dst, s32* src);

void func_800A7D48(s32 frames, s32 curve) {
    SnoboAngles* angles;
    s32* src;
    s32* dst;
    s32 i;

    func_800A7E88((s32*)D_80103D24, (s32*)D_80106A74);
    src = &D_80103E5C->unk4[D_800D1D90 * D_80103E5C->unk2];
    dst = (s32*)D_80103DA4;
    for (i = D_80103E5C->unk2 - 1; i != -1; i--) {
        *dst++ = *src++;
    }
    D_80103D14 = D_80106A54;
    angles = &D_80103E5C->unk8[D_800D1D90];
    D_80103D1C.vx = angles->vx;
    D_80103D1C.vy = angles->vy;
    D_80103D1C.vz = angles->vz;
    D_80103E28 = frames;
    D_800D1D8E = frames;
    D_80103E24 = D_800D1D94[curve];
}

void func_800A7E88(s32* dst, s32* src) {
    s32 count = D_80103E5C->unk2;

    while (--count != -1) {
        *dst++ = *src++;
    }
}

void func_800A7ECC(void) {
    s16* from;
    s16* to;
    s16* dst;
    s32 count;
    s32 t;

    if (D_800D1D8E != 0) {
        D_800D1D8E--;
        t = D_80103E24(((D_80103E28 - D_800D1D8E) << 12) / D_80103E28);
        if (t < 0) {
            t = 0;
        } else if (t > 0x1000) {
            t = 0x1000;
        }
        from = D_80103D24;
        to = D_80103DA4;
        dst = D_80106A74;
        count = D_80103E5C->unk0;
        while (--count != -1) {
            *dst++ = *from + (((*to - *from) * t) >> 12);
            from++;
            to++;
        }
        from = &D_80103D14.vx;
        to = &D_80103D1C.vx;
        dst = &D_80106A54.vx;
        count = 3;
        while (--count != -1) {
            *dst++ = *from + (((*to - *from) * t) >> 12);
            from++;
            to++;
        }
    }
}

s32 func_800A8038(s32 t) { return t; }

s32 func_800A8040(s32 t) { return (rsin((t >> 2) * 2 - 0x400) + 0x1000) >> 1; }

s32 func_800A8070(s32 t) { return 0x1000 - rsin((t >> 2) + 0x400); }

s32 func_800A809C(s32 t) { return -rsin((t >> 2) + 0x800); }

void func_800A80C4(void) {
    D_800D1D8E = 0;
    D_80103E2C = 0;
    D_80103E30 = 0x7F;
}

void func_800A80E8(s32 slot) { D_80103E48[slot] = 1; }

extern SnoboKeys D_800DDDBC[3];
extern void (*D_800DDF74[])(SnoboPlayer* player, s32 enter, SnoboView* view);
// The rotation part only: the byte after it is D_800D1DB6.
extern s16 D_800D1DA4[3][3];

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2);
void func_800A832C(SnoboView* view);
void func_800AA2D4(SnoboPlayer* player);
void func_800AA440(MATRIX* model, MATRIX* view);

void func_800A8100(SVECTOR* position, SnoboView* view, s32 update, s32 draw) {
    s32 enter;
    s32 i;
    s16* state;
    SnoboSinCos* entry;
    s16 sin;
    s16 cos;

    D_80103E5C = &D_800DDDBC[D_801069B8];
    if (update) {
        if (!(D_800DDE64.unkC & 0x8000)) {
            D_80103E40 = 0;
            D_80103E3C = 0;
            D_80103E50 = 0;
            D_80103E54 = 0;
            D_800D1D8E = 0;
            D_800DDE64.unk0 = 0;
            for (i = 0; i < 4; i++) {
                D_80103E44[i] = 0;
                D_80103E48[i] = 0;
            }
            enter = 1;
            state = &D_800DDE64.unkC;
            D_800DDE64.unkE = 0;
            *state |= 0x8000;
        } else {
            enter = 0;
        }
        D_800DDF74[(u8)D_800DDE64.unkC](&D_800DDE64, enter, view);
        D_800DDE64.unkE++;
        func_800AA2D4(&D_800DDE64);
    }
    RotMatrixYXZ((SVECTOR*)&D_800DDE64.unk64, &view->unk40);
    entry = &LIBGTE_CSTBL_rcossin_tbl[D_800DDE64.unk76 & 0xFFF];
    sin = entry->sin;
    cos = entry->cos;
    view->unk60.m[0][1] = 0;
    view->unk60.m[1][0] = 0;
    view->unk60.m[1][1] = 0x1000;
    view->unk60.m[1][2] = 0;
    view->unk60.m[2][1] = 0;
    view->unk60.m[0][2] = sin;
    view->unk60.m[0][0] = cos;
    view->unk60.m[2][0] = -sin;
    view->unk60.m[2][2] = cos;
    MulMatrix0(&view->unk40, &view->unk60, &view->unk40);
    MulMatrix0(&view->unk40, (MATRIX*)D_800D1DA4, &D_800DDE64.unk98);
    D_800DDE64.unk98.t[0] = position->vx;
    D_800DDE64.unk98.t[1] = position->vy;
    D_800DDE64.unk98.t[2] = position->vz;
    func_800AA440(&D_800DDE64.unk98, &D_801069FC);
    if (draw) {
        func_800A832C(view);
    }
}

void func_800A832C(SnoboView* view) {
    SnoboTmdEntry* model;
    SnoboSinCos* entry;
    MATRIX* turn;
    s16 height;
    u16 sin;
    u16 cos;

    height = (D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12;
    if (D_800D1DB6) {
        if (height <= 0) {
            D_800D1DB6 = 0;
        }
    } else if (D_800DDFF4[(u8)D_800DDE64.unkC] != 0 && D_800DDFF4[(u8)D_800DDE64.unkC] < height) {
        D_800D1DB6 = 1;
    }
    if (D_800D1DB6) {
        RotMatrixYXZ((SVECTOR*)&D_800DDE64.unk5C, &view->unk40);
        entry = &LIBGTE_CSTBL_rcossin_tbl[D_800DDE64.unk76 & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][0] = cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][0] = -sin;
        view->unk40.m[2][1] = 0;
        view->unk40.m[2][2] = cos;
        view->unk40.t[0] = D_800DDE64.unk98.t[0];
        view->unk40.t[1] = (D_800DDE64.unk18 >> 12) - D_80106A60.vy;
        view->unk40.t[2] = D_800DDE64.unk98.t[2];
        turn = &view->unk40;
        gte_SetRotMatrix(&D_801069FC);
        gte_ldclmv(turn);
        gte_rtir();
        gte_stclmv(turn);
        gte_ldclmv((char*)turn + 2);
        gte_rtir();
        gte_stclmv((char*)turn + 2);
        gte_ldclmv((char*)turn + 4);
        gte_rtir();
        gte_stclmv((char*)turn + 4);
        gte_SetTransMatrix(&D_801069FC);
        gte_ldlv0((char*)turn + 20);
        gte_rt();
        gte_stlvl((char*)turn + 20);
        model = &D_801053B8[D_80105384++];
        model->unk0 = view->unk40;
        model->unk20 = 0;
        model->unk22 = 0xAD;
        model->unk24 = 3;
        model->unk28 = 2;
    }
}

void func_800A8684(SnoboPlayer* player, s32 enter) {
    if (enter) {
        D_800DDE64.unk90 = 0;
        D_800DDE64.unk8E = 0;
        D_800DDE64.unk8C = 0;
    }
    func_800A7860();
}

s32 func_800A8DEC(SnoboPlayer* player);
void func_800A9DE4(SnoboPlayer* player);

void func_800A86C0(SnoboPlayer* player) {
    player->unk66 = 0;
    player->unk72 = 0;
    D_80103E50 = player->unk14 < 0x100;
    func_800A7860();
    if ((D_801053B0 & 0x40) && player->unk12 < 8) {
        player->unkC = func_800A8DEC(player);
    } else if (D_801053A0 & 0x8000) {
        if (player->unk14 > 0x20) {
            player->unkC = 0x11;
        } else {
            player->unk76 -= 0x20;
        }
    } else if (D_801053A0 & 0x2000) {
        if (player->unk14 > 0x20) {
            player->unkC = 0x12;
        } else {
            player->unk76 += 0x20;
        }
    } else if ((D_801053A0 & 0x4080) && player->unk14 > 0x100) {
        player->unkC = 0x16;
    } else if (player->unk14 < 0x100 && (D_801053A0 & 0x1000)) {
        player->unkC = 2;
    }
    func_800A9DE4(player);
}

void func_800A8E7C(SnoboPlayer* player, s32 turn, SnoboView* view);
s32 func_800A8FD0(SnoboPlayer* player);
void func_800A9D20(s16* from, s16* to, s16* fromTail, s16* toTail, s32 t);

void func_800A8804(SnoboPlayer* player, s32 enter, SnoboView* view) {
    s32 target;
    s32 step;
    s32 turn;
    s32* src;
    s32* dst;
    s32 i;

    if (enter) {
        player->unk10 = 0;
        player->unkA = 0;
        player->unk72 = 0;
        src = D_80103E5C->unk10;
        dst = (s32*)D_80103D24;
        i = D_80103E5C->unk2;
        while (--i != -1) {
            *dst++ = *src++;
        }
        D_80103D14 = D_80106A54;
    }
    if (D_801053A0 & 0x8000) {
        target = (D_801053A0 & 0xC) ? 0x80 : 0x20;
    } else {
        target = 0;
    }
    step = (D_801053A0 & 0xC) ? 2 : 1;
    if (target == 0) {
        step *= 2;
    }
    turn = player->unk10;
    if (turn < target) {
        player->unk10 += step;
        if (player->unk10 > target) {
            player->unk10 = target;
        }
    } else if (turn > target) {
        player->unk10 -= step;
        if (player->unk10 < 0) {
            player->unk10 = 0;
        }
    }
    target = player->unk10;
    if (target > 0x20) {
        player->unk66 = (0x20 - target) << 3;
        target = 0x20;
    } else {
        player->unk66 = 0;
    }
    func_800A9D20(D_80103D24, D_80103E5C->unk20, &D_80103D14.vx, D_80103E5C->unk24, target << 7);
    if (player->unk10 > 0x20) {
        player->unkA += player->unk10 >> 5;
    } else if (player->unkA != 0) {
        player->unkA--;
    }
    func_800A8E7C(player, -player->unk10, view);
    func_800A9DE4(player);
    if (func_800A8FD0(player)) {
        player->unkC = 0x17;
    } else if ((D_801053B0 & 0x40) && player->unk12 < 8) {
        player->unkC = func_800A8DEC(player);
    } else if (player->unk10 == 0) {
        player->unkC = (D_801053A0 & 0x2000) ? 0x12 : 1;
    } else if ((D_801053A0 & 0x4080) && player->unk14 > 0x100) {
        player->unkC = 0x16;
    } else if (player->unk14 < 0x100 && (D_801053A0 & 0x1000)) {
        player->unkC = 2;
    }
}

void func_800A8AFC(SnoboPlayer* player, s32 enter, SnoboView* view) {
    s32 target;
    s32 step;
    s32 turn;
    s32* src;
    s32* dst;
    s32 i;

    if (enter) {
        player->unk10 = 0;
        player->unkA = 0;
        player->unk72 = 0;
        src = D_80103E5C->unk10;
        dst = (s32*)D_80103D24;
        i = D_80103E5C->unk2;
        while (--i != -1) {
            *dst++ = *src++;
        }
        D_80103D14 = D_80106A54;
    }
    if (D_801053A0 & 0x2000) {
        target = (D_801053A0 & 0xC) ? 0x80 : 0x20;
    } else {
        target = 0;
    }
    step = (D_801053A0 & 0xC) ? 2 : 1;
    if (target == 0) {
        step *= 2;
    }
    turn = player->unk10;
    if (turn < target) {
        player->unk10 += step;
        if (player->unk10 > target) {
            player->unk10 = target;
        }
    } else if (turn > target) {
        player->unk10 -= step;
        if (player->unk10 < 0) {
            player->unk10 = 0;
        }
    }
    target = player->unk10;
    if (target > 0x20) {
        player->unk66 = (target - 0x20) << 3;
        target = 0x20;
    } else {
        player->unk66 = 0;
    }
    func_800A9D20(D_80103D24, D_80103E5C->unk28, &D_80103D14.vx, D_80103E5C->unk2C, target << 7);
    if (player->unk10 > 0x20) {
        player->unkA += player->unk10 >> 5;
    } else if (player->unkA != 0) {
        player->unkA--;
    }
    func_800A8E7C(player, player->unk10, view);
    func_800A9DE4(player);
    if (func_800A8FD0(player)) {
        player->unkC = 0x18;
    } else if ((D_801053B0 & 0x40) && player->unk12 < 8) {
        player->unkC = func_800A8DEC(player);
    } else if (player->unk10 == 0) {
        player->unkC = (D_801053A0 & 0x8000) ? 0x11 : 1;
    } else if ((D_801053A0 & 0x4080) && player->unk14 > 0x100) {
        player->unkC = 0x16;
    } else if (player->unk14 < 0x100 && (D_801053A0 & 0x1000)) {
        player->unkC = 2;
    }
}

s32 func_800A8DEC(SnoboPlayer* player) {
    if (player->unk14 > 0x400 && ((D_80106B4C & 8) || (D_80106AF8->unkC[D_801069CC] & 1))) {
        return 6;
    }
    if (D_801053A0 & 0x8000) {
        return 5;
    }
    if (D_801053A0 & 0x2000) {
        return 4;
    }
    return 3;
}

void func_800A8E7C(SnoboPlayer* player, s32 turn, SnoboView* view) {
    SnoboSinCos* entry;
    s32 speed;
    s16 sin;
    s16 cos;

    if (player->unk12 < 0x19) {
        speed = (player->unk14 * player->unk14) >> 15;
        turn = (turn * (0x180 - speed)) / 0x180;
        if (player->unk12 > 8) {
            turn = (turn * (0x18 - player->unk12)) >> 4;
        }
        entry = &LIBGTE_CSTBL_rcossin_tbl[(turn >> 2) & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][0] = cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][0] = -sin;
        view->unk40.m[2][1] = 0;
        view->unk40.m[2][2] = cos;
        ApplyMatrixLV(&view->unk40, &player->unk34, &view->unk20);
        speed = (0x4000 - ((speed * (turn < 0 ? -turn : turn)) >> 4)) >> 2;
        player->unk34.vx = (speed * view->unk20.vx) >> 12;
        player->unk34.vz = (speed * view->unk20.vz) >> 12;
    }
}

s32 func_800A8FD0(SnoboPlayer* player) {
    if (player->unk12 != 0) {
        return 0;
    }
    return (0x8C - ((player->unk14 * player->unk14) >> 16)) < player->unk10;
}

void func_800A9014(SnoboPlayer* player) {
    player->unk66 = 0;
    func_800A7860();
    func_800A9DE4(player);
}

void func_800A9048(SnoboPlayer* player) {
    player->unk66 = 0;
    func_800A7860();
    func_800A9DE4(player);
}

int rand(void);

void func_800A907C(SnoboPlayer* player, s32 enter, SnoboView* view) {
    SnoboSinCos* entry;
    s32 turn;
    s32 lean;
    s16 angle;
    s16 sin;
    s16 cos;

    if (enter) {
        player->unk4 = (u8)player->unkC == 8 ? -0x18 : 0x18;
        player->unk66 = 0;
        player->unk72 = 0;
        player->unk34.vx /= 3;
        player->unk34.vz /= 3;
        D_801069D4++;
    }
    if (D_801053A0 & 0x8000) {
        turn = -((rand() & 0xF) + 4);
    } else if (D_801053A0 & 0x2000) {
        turn = (rand() & 0xF) + 4;
    } else {
        turn = 0;
    }
    angle = turn + player->unk4;
    entry = &LIBGTE_CSTBL_rcossin_tbl[angle & 0xFFF];
    sin = entry->sin;
    cos = entry->cos;
    view->unk40.m[0][0] = cos;
    view->unk40.m[0][1] = 0;
    view->unk40.m[0][2] = sin;
    view->unk40.m[1][0] = 0;
    view->unk40.m[1][1] = 0x1000;
    view->unk40.m[1][2] = 0;
    view->unk40.m[2][0] = -sin;
    view->unk40.m[2][1] = 0;
    view->unk40.m[2][2] = cos;
    ApplyMatrixLV(&view->unk40, &player->unk34, &player->unk34);
    lean = player->unk4;
    if (lean != 0) {
        if (lean > 0) {
            lean -= 2;
        } else {
            lean += 2;
        }
        player->unk4 = lean;
    }
    func_800A7860();
    func_800A9DE4(player);
}

void func_800A9200(SnoboPlayer* player, s32 enter, SnoboView* view) {
    s16 turn;

    if (enter) {
        player->unk72 = 1;
    }
    if (D_80103E54 != 0) {
        SnoboSinCos* entry;
        s16 sin;
        s16 cos;

        view->unk20.vx = 0;
        view->unk20.vy = 0;
        view->unk20.vz = -0x3000;
        entry = &LIBGTE_CSTBL_rcossin_tbl[player->unk76 & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][0] = cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][0] = -sin;
        view->unk40.m[2][1] = 0;
        view->unk40.m[2][2] = cos;
        ApplyMatrixLV(&view->unk40, &view->unk20, &view->unk20);
        player->unk34.vx += view->unk20.vx;
        player->unk34.vz += view->unk20.vz;
        D_80103E54--;
    }
    turn = 0x20 - (player->unk14 >> 4);
    if (D_801053A0 & 0x8000) {
        turn = -turn;
    } else {
        s16 mask = -((u32)(D_801053A0 & 0x2000) != 0);
        turn &= mask;
    }
    if (turn != 0) {
        SnoboSinCos* entry;
        s16 sin;
        s16 cos;

        player->unk76 = turn + player->unk76;
        entry = &LIBGTE_CSTBL_rcossin_tbl[turn & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][0] = cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][0] = -sin;
        view->unk40.m[2][1] = 0;
        view->unk40.m[2][2] = cos;
        ApplyMatrixLV(&view->unk40, &player->unk34, &player->unk34);
    }
    D_80103E50 = player->unk14 >= 0x100 || !(D_801053A0 & 0x1000);
    func_800A7860();
    if ((u8)player->unkC != 2) {
        player->unk72 = 0;
    }
}

extern u8 D_80103E58;

s32 func_800AA140(s32 target, s32 angle, s32 step);

void func_800A93EC(SnoboPlayer* player, s32 enter) {
    if (enter) {
        player->unk34.vx = 0;
        player->unk34.vz = 0;
        D_80103E50 = D_80103E58;
        player->unk0 |= 1;
    }
    func_800A7860();
    if (D_80103E54 != 0) {
        player->unk76 = func_800AA140((s16)D_801053B4, player->unk76, 0x10);
    }
}

void func_800A946C(SnoboPlayer* player, s32 enter) {
    if (enter) {
        player->unk34.vz = 0;
        player->unk34.vx = 0;
        player->unk0 |= 1;
    }
    D_80103E50 = ((u32)D_801053A0 >> 12) & 1;
    func_800A7860();
}

void func_800A9D20(s16* from, s16* to, s16* fromTail, s16* toTail, s32 t);

void func_800A94C0(SnoboPlayer* player, s32 enter) {
    s32 lean;
    s32 target;

    if (enter) {
        player->unk4 = 0;
        player->unk10 = 0;
        player->unk72 = 4;
    }
    lean = player->unk10;
    target = 0;
    if (D_801053A0 & 0x4080) {
        target = (player->unk4 == 0) * 0x20;
    }
    if (lean < target) {
        lean += 2;
    } else if (target < lean) {
        lean -= 2;
        if (lean < 0) {
            lean = 0;
        }
    }
    player->unk10 = lean;
    func_800A9D20(
        D_80103E5C->unk18, D_80103E5C->unk30, D_80103E5C->unk1C, D_80103E5C->unk34, -rsin(lean * 0x20 + 0x800));
    if (player->unk12 == 0) {
        player->unk34.vx -= player->unk34.vx >> 5;
        player->unk34.vz -= player->unk34.vz >> 5;
        func_800A9DE4(player);
    }
    if (player->unk10 == 0) {
        player->unkC = 1;
        player->unk72 = 0;
    }
}

void func_800A9900(SnoboPlayer* player, SnoboView* view);

void func_800A95D0(SnoboPlayer* player, s32 enter, SnoboView* view) {
    SnoboSinCos* entry;
    s32 turn;
    s32 speed;
    s16 sin;
    s16 cos;

    if (enter) {
        player->unk4 = -0x80;
        player->unk6 = 0;
        player->unk8 = 0x40;
        player->unk66 = 0;
        player->unk72 = 0;
        D_801069D4++;
    }
    turn = -player->unk10;
    if (player->unk12 < 0x19) {
        speed = (player->unk14 * player->unk14) >> 15;
        turn = (turn * (0x180 - speed)) / 0x180;
        if (player->unk12 > 8) {
            turn = (turn * (0x18 - player->unk12)) >> 4;
        }
        entry = &LIBGTE_CSTBL_rcossin_tbl[(turn >> 2) & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][0] = cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][0] = -sin;
        view->unk40.m[2][1] = 0;
        view->unk40.m[2][2] = cos;
        ApplyMatrixLV(&view->unk40, &player->unk34, &view->unk20);
        speed = (0x4000 - ((speed * (turn < 0 ? -turn : turn)) >> 4)) >> 2;
        player->unk34.vx = (speed * view->unk20.vx) >> 12;
        player->unk34.vz = (speed * view->unk20.vz) >> 12;
    }
    func_800A9900(player, view);
}

void func_800A9768(SnoboPlayer* player, s32 enter, SnoboView* view) {
    SnoboSinCos* entry;
    s32 turn;
    s32 speed;
    s16 sin;
    s16 cos;

    if (enter) {
        player->unk4 = 0x80;
        player->unk6 = 0;
        player->unk8 = 0x40;
        player->unk66 = 0;
        player->unk72 = 0;
        D_801069D4++;
    }
    turn = -player->unk10;
    if (player->unk12 < 0x19) {
        speed = (player->unk14 * player->unk14) >> 15;
        turn = (turn * (0x180 - speed)) / 0x180;
        if (player->unk12 > 8) {
            turn = (turn * (0x18 - player->unk12)) >> 4;
        }
        entry = &LIBGTE_CSTBL_rcossin_tbl[(turn >> 2) & 0xFFF];
        sin = entry->sin;
        cos = entry->cos;
        view->unk40.m[0][0] = cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[0][2] = sin;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][0] = -sin;
        view->unk40.m[2][1] = 0;
        view->unk40.m[2][2] = cos;
        ApplyMatrixLV(&view->unk40, &player->unk34, &view->unk20);
        speed = (0x4000 - ((speed * (turn < 0 ? -turn : turn)) >> 4)) >> 2;
        player->unk34.vx = (speed * view->unk20.vx) >> 12;
        player->unk34.vz = (speed * view->unk20.vz) >> 12;
    }
    func_800A9900(player, view);
}

void func_800A9900(SnoboPlayer* player, SnoboView* view) {
    if (player->unk14 < 0x200) {
        player->unk8 = 0;
    }
    if (player->unk8 != 0) {
        if (player->unk4 != player->unk6) {
            player->unk6 += player->unk4 >> 3;
        }
        player->unk8--;
    } else if (player->unk6 != 0) {
        player->unk6 -= player->unk4 >> 1;
    } else {
        D_80103E48[1] = 1;
    }
    player->unk76 += player->unk6;
    func_800A7860();
}

void func_800A9B18(SnoboPlayer* player);

void func_800A99C8(SnoboPlayer* player, s32 enter) {
    if (enter) {
        if ((u8)player->unkC == 0xC) {
            player->unk34.vx = -player->unk34.vx;
            player->unk34.vz = -player->unk34.vz;
        }
        player->unk66 = 0;
        player->unk72 = 0;
        player->unk34.vx >>= 1;
        player->unk34.vz >>= 1;
        D_801069D4 += 2;
        D_80103E58 = player->unk14 > 0x500 ? ((u32)D_8010537C % 3) + 1 : 0;
    }
    if (D_80103E54 != 0) {
        func_800A9B18(player);
    }
    func_800A7860();
    func_800A9DE4(player);
}

void func_800A9AC0(SnoboPlayer* player, s32 enter) {
    if (enter) {
        player->unk66 = 0;
        D_801069D4++;
    }
    func_800A9B18(player);
    func_800A7860();
    func_800A9DE4(player);
}

void func_800A9B18(SnoboPlayer* player) {
    if (player->unk12 < 5) {
        player->unk34.vx -= player->unk34.vx >> 5;
        player->unk34.vz -= player->unk34.vz >> 5;
        if (player->unk14 < 0x180) {
            player->unk72 = 3;
        }
        if ((D_80103E50 == 0 && player->unk14 < 0x100) || player->unkE > 0xF0) {
            player->unk72 = 0;
            D_80103E50 = 1;
        }
    }
}

void func_800A9BB4(SnoboPlayer* player) {
    func_800A7860();
    if (D_80103E54 != 0 && (D_801053A0 & 0x1000)) {
        player->unkC = 2;
    }
}

void func_800A9C0C(SnoboPlayer* player) {
    func_800A7860();
    player->unk0 |= 1;
}

void func_800A9C44(SnoboPlayer* player, s32 enter) {
    s32 diff;

    if (enter) {
        player->unk6 = 0;
    }
    if (D_80103E50 == 0) {
        player->unk34.vx -= player->unk34.vx >> 4;
        player->unk34.vz -= player->unk34.vz >> 4;
        if (player->unk6 < 0x40) {
            player->unk6 += 8;
        }
        player->unk76 -= player->unk6;
        diff = player->unk76 - D_80106A2C.unk0;
        if (diff < 0) {
            diff = -diff;
        }
        if (((diff + 0x800) & 0xFFF) < 0x40) {
            D_80103E50 = 1;
            player->unk34.vz = 0;
            player->unk34.vx = 0;
            player->unk0 |= 1;
        }
    }
    func_800A7860();
}

void func_800A9D20(s16* from, s16* to, s16* fromTail, s16* toTail, s32 t) {
    s16* dst = D_80106A74;
    s32 count = D_80103E5C->unk0;

    while (--count != -1) {
        *dst++ = *from + (((*to - *from) * t) >> 12);
        from++;
        to++;
    }
    from = fromTail;
    to = toTail;
    dst = &D_80106A54.vx;
    count = 3;
    while (--count != -1) {
        *dst++ = *from + (((*to - *from) * t) >> 12);
        from++;
        to++;
    }
}

void func_800A9DE4(SnoboPlayer* player) {
    if (player->unk14 >= 0x80) {
        player->unk76 = func_800AA140(ratan2(player->unk34.vx, player->unk34.vz) + 0x800, player->unk76, 0x10);
    }
}

void func_800A9E40(SnoboPlayer* player, SnoboView* view) {
    s32 value;
    s32 pushX;
    s32 pushZ;
    s32 square;
    s32 x;
    s32 z;

    if (!(player->unk0 & 1)) {
        if (player->unk12 <= 0) {
            value = player->unk6C >> player->unk72;
            pushX = value;
            if ((value ^ player->unk34.vx) >= 0) {
                pushX = value - (value * player->unk14) / 0x800;
            }
            value = player->unk70 >> player->unk72;
            pushZ = value;
            if ((value ^ player->unk34.vz) >= 0) {
                pushZ = value - (value * player->unk14) / 0x800;
            }
            if (D_80105388 != 0) {
                pushX *= 2;
                pushZ *= 2;
            }
            player->unk34.vx = pushX + player->unk34.vx;
            player->unk34.vz = pushZ + player->unk34.vz;
            if (((u8)player->unkC < 3 || (u8)player->unkC > 6) && (D_80106B4C & 8)) {
                player->unk34.pad = 0;
                player->unk34.vy = player->unk14;
            }
        } else {
            value = 0x10 - (player->unk12 >> 2);
            if (value < 6) {
                value = 6;
            }
            player->unk34.vx -= player->unk34.vx >> value;
            player->unk34.vz -= player->unk34.vz >> value;
        }
        view->unk20.vx = player->unk34.vx;
        view->unk20.vy = 0;
        view->unk20.vz = player->unk34.vz;
        VectorNormal(&view->unk20, &player->unk44);
        player->unk24.vx += player->unk34.vx;
        player->unk24.vz += player->unk34.vz;
    }
    x = player->unk34.vx >> 8;
    x *= x;
    z = player->unk34.vz >> 8;
    z *= z;
    square = x + z;
    if (square != 0) {
        player->unk14 = SquareRoot0(square);
    } else {
        player->unk14 = 0;
    }
}

void func_800AA048(SnoboPlayer* player) {
    player->unk34.vy += player->unk34.pad;
    player->unk24.vy += player->unk34.vy;
    if ((D_80106AF8->unkC[D_801069CC] & 0x20) && player->unk12 == 0) {
        player->unk24.vy = player->unk18;
    }
    if (player->unk1C >= 0 && player->unk24.vy > player->unk18) {
        player->unk24.vy = player->unk18;
        player->unk34.pad = player->unk34.vy;
        player->unk34.vy = 0;
        player->unk12 = 0;
        D_80103E48[0] = 1;
        if (player->unk34.pad > 0x1000) {
            player->unk34.pad -= 0x1000;
        } else {
            player->unk34.pad = 0x1000;
        }
    } else {
        player->unk34.pad = 0x1000;
        player->unk12++;
    }
}

s32 func_800AA140(s32 target, s32 angle, s32 step) {
    s32 diff = (target & 0xFFF) - (angle & 0xFFF);

    if (diff < 0) {
        diff += 0x1000;
    }
    if (diff >= 0x800) {
        diff -= 0x1000;
        step = -step;
        if (diff < step) {
            diff = step;
        }
    } else if (step < diff) {
        diff = step;
    }
    return (angle + diff) & 0xFFF;
}

extern u8 D_800DE034[];

void func_800AA188(SnoboPlayer* player, s32 angle) {
    u16 next;
    s32 index = (u8)player->unkC * 9;

    if (player->unk14 > 0x200) {
        index++;
    }
    if (player->unk14 > 0x500) {
        index++;
    }
    if (angle > 0x200) {
        index += 3;
    }
    if (angle > 0x400) {
        index += 3;
    }
    next = D_800DE034[index];
    switch (next) {
    case 0xFF:
        return;
    case 0xFE:
        func_800A1C4C(3, 0x135, 0);
        player->unk34.vx -= player->unk34.vx >> 2;
        player->unk34.vz -= player->unk34.vz >> 2;
        return;
    case 8:
        if ((s16)(D_801069D0 % 12) > 6) {
            next++;
        }
        break;
    }
    func_800A1C4C(3, 0xEF, 0);
    player->unkC = next;
}

extern s16 D_800DE154[];

void func_800AA2D4(SnoboPlayer* player) {
    s16 sound = 0;
    s16 volume;

    if (player->unk12 < 9) {
        sound = D_800DE154[(u8)player->unkC];
        if (sound == 0xED && (D_80106B4C & 4)) {
            sound = 0x105;
        }
    }
    if (sound != D_80103E2C) {
        D_80103E2C = sound;
        if (sound == 0) {
            g_AkaoCmd.opcode = 0xA4;
            D_80103E30 = 0;
            g_AkaoCmd.params[0] = 1;
            g_AkaoCmd.params[1] = 0;
        } else {
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = sound;
        }
        AkaoExec();
    }
    if (sound != 0) {
        volume = player->unk14 >> 3;
        if (volume > 0x7F) {
            volume = 0x7F;
        }
        if (volume != D_80103E30) {
            g_AkaoCmd.opcode = 0xA0;
            D_80103E30 = volume;
            g_AkaoCmd.params[0] = volume;
            AkaoExec();
        }
    }
}

void func_800AA440(MATRIX* model, MATRIX* view) {
    // Retail reserves local transform storage while using the scratchpad below.
    MATRIX matrix;
    VECTOR translation;
    SnoboPoseWork* work = (SnoboPoseWork*)0x1F800000;
    SVECTOR* partPosition;
    {
        SnoboRotation* rotation = work->unk0;
        s16* first;
        s16* second;
        s16 (*angles)[3] = (s16 (*)[3])D_80106A74;
        SnoboBone* bone;
        s32 i;

        work->unk3A0 = D_800DF404[D_801069B8];
        i = work->unk3A0;
        work->unk394 = D_800DF40C[D_801069B8];
        work->unk398 = D_800DF5A0[D_801069B8];
        bone = work->unk394;
        for (i--; i != -1; rotation++, angles++, i--, bone++) {
            {
                s16 sin;
                s16 cos;
                first = (s16*)&LIBGTE_CSTBL_rcossin_tbl[(*angles)[2] & 0xFFF];
                sin = first[0];
                cos = first[1];
                work->unk354.m[0][2] = 0;
                work->unk354.m[1][2] = 0;
                work->unk354.m[2][0] = 0;
                work->unk354.m[2][1] = 0;
                work->unk354.m[2][2] = 0x1000;
                work->unk354.m[0][0] = cos;
                work->unk354.m[0][1] = -sin;
                work->unk354.m[1][0] = sin;
                work->unk354.m[1][1] = cos;
                first = (s16*)&work->unk354;
                {
                    s16 sin;
                    s16 cos;
                    second = (s16*)&LIBGTE_CSTBL_rcossin_tbl[(*angles)[0] & 0xFFF];
                    sin = second[0];
                    cos = second[1];
                    second = (s16*)&work->unk368;
                    work->unk368.m[0][0] = 0x1000;
                    work->unk368.m[0][1] = 0;
                    work->unk368.m[0][2] = 0;
                    work->unk368.m[1][0] = 0;
                    work->unk368.m[2][0] = 0;
                    work->unk368.m[1][1] = cos;
                    work->unk368.m[1][2] = -sin;
                    work->unk368.m[2][1] = sin;
                    work->unk368.m[2][2] = cos;
                }
            }
            gte_SetRotMatrix(first);
            gte_ldclmv(second);
            gte_rtir();
            gte_stclmv(first);
            gte_ldclmv((char*)&work->unk368 + 2);
            gte_rtir();
            gte_stclmv((char*)&work->unk354 + 2);
            gte_ldclmv((char*)&work->unk368 + 4);
            gte_rtir();
            gte_stclmv((char*)&work->unk354 + 4);
            {
                SnoboSinCos* entry;
                s16 sin;
                s16 cos;
                entry = &LIBGTE_CSTBL_rcossin_tbl[(*angles)[1] & 0xFFF];
                sin = entry->sin;
                cos = entry->cos;
                work->unk368.m[0][1] = 0;
                work->unk368.m[1][0] = 0;
                work->unk368.m[1][1] = 0x1000;
                work->unk368.m[1][2] = 0;
                work->unk368.m[2][1] = 0;
                work->unk368.m[0][2] = sin;
                work->unk368.m[0][0] = cos;
                work->unk368.m[2][0] = -sin;
                work->unk368.m[2][2] = cos;
            }
            gte_SetRotMatrix(first);
            gte_ldclmv(second);
            gte_rtir();
            gte_stclmv(first);
            gte_ldclmv((char*)&work->unk368 + 2);
            gte_rtir();
            gte_stclmv((char*)&work->unk354 + 2);
            gte_ldclmv((char*)&work->unk368 + 4);
            gte_rtir();
            gte_stclmv((char*)&work->unk354 + 4);
            gte_SetRotMatrix(bone->unk4);
            gte_ldclmv(first);
            gte_rtir();
            gte_stclmv(first);
            gte_ldclmv((char*)&work->unk354 + 2);
            gte_rtir();
            gte_stclmv((char*)&work->unk354 + 2);
            gte_ldclmv((char*)&work->unk354 + 4);
            gte_rtir();
            gte_stclmv((char*)&work->unk354 + 4);
            gte_SetRotMatrix(first);
            gte_ldclmv(bone->unk8);
            gte_rtir();
            gte_stclmv(rotation);
            gte_ldclmv((char*)bone->unk8 + 2);
            gte_rtir();
            gte_stclmv((char*)rotation + 2);
            gte_ldclmv((char*)bone->unk8 + 4);
            gte_rtir();
            gte_stclmv((char*)rotation + 4);
        }
    }
    {
        SnoboBone* bone;
        SnoboRotation* rotation;
        SVECTOR* position;
        s32 parent;
        s32 i;

        bone = work->unk394;
        rotation = work->unk0;
        position = work->unk1A4;
        work->unk38C.vy = 0;
        work->unk38C.vx = 0;
        work->unk2F4.t[2] = 0;
        work->unk2F4.t[1] = 0;
        work->unk2F4.t[0] = 0;
        gte_SetTransMatrix(&work->unk2F4);
        i = work->unk3A0;
        for (i--; i != -1; bone++, rotation++, position++, i--) {
            parent = bone->unkE;
            if (parent >= 0) {
                gte_SetRotMatrix(&work->unk0[parent]);
                gte_ldclmv(rotation);
                gte_rtir();
                gte_stclmv(rotation);
                gte_ldclmv((char*)rotation + 2);
                gte_rtir();
                gte_stclmv((char*)rotation + 2);
                gte_ldclmv((char*)rotation + 4);
                gte_rtir();
                gte_stclmv((char*)rotation + 4);
            }
            if (bone->unk12 == 0) {
                gte_SetRotMatrix(rotation);
                gte_ldclmv(bone->unk0);
                gte_rtir();
                gte_stclmv(&work->unk2F4);
                gte_ldclmv((char*)bone->unk0 + 2);
                gte_rtir();
                gte_stclmv((char*)&work->unk2F4 + 2);
                gte_ldclmv((char*)bone->unk0 + 4);
                gte_rtir();
                gte_stclmv((char*)&work->unk2F4 + 4);
                gte_SetRotMatrix(&work->unk2F4);
                work->unk38C.vz = bone->unk10;
                gte_ldv0(&work->unk38C);
                gte_rt();
                gte_stlvnl(&work->unk37C);
                position->vx = work->unk37C.vx >> 3;
                position->vy = work->unk37C.vy >> 3;
                position->vz = work->unk37C.vz >> 3;
            }
        }
    }
    {
        SnoboBone* bone;
        SVECTOR* position;
        s32 parent;
        s32 i;

        bone = work->unk394;
        position = work->unk1A4;
        i = work->unk3A0;
        for (i--; i != -1; bone++, position++, i--) {
            parent = bone->unkC;
            if (parent >= 0) {
                SVECTOR* parentPosition = &work->unk1A4[parent];
                position->vx += parentPosition->vx;
                position->vy += parentPosition->vy;
                position->vz += parentPosition->vz;
            }
        }
    }
    gte_SetRotMatrix(model);
    gte_ldv0(&D_80106A54);
    gte_rtv0();
    gte_stlvnl(&work->unk37C);
    work->unk37C.vy -= 0x371;
    work->unk354.m[0][0] = model->m[0][0];
    work->unk354.m[1][0] = model->m[1][0];
    work->unk354.m[2][0] = model->m[2][0];
    work->unk354.m[0][1] = -model->m[0][1];
    work->unk354.m[1][1] = -model->m[1][1];
    work->unk354.m[2][1] = -model->m[2][1];
    work->unk354.m[0][2] = -model->m[0][2];
    work->unk354.m[1][2] = -model->m[1][2];
    work->unk354.m[2][2] = -model->m[2][2];
    gte_SetRotMatrix(&work->unk354);
    work->unk2F4.t[0] = (work->unk37C.vx >> 4) + model->t[0];
    work->unk2F4.t[1] = (work->unk37C.vy >> 4) + model->t[1];
    work->unk2F4.t[2] = (work->unk37C.vz >> 4) + model->t[2];
    gte_SetTransMatrix(&work->unk2F4);
    {
        SVECTOR* position;
        SnoboPart* part;

        position = work->unk24C;
        for (part = work->unk398; part->unk0 >= 0; part++, position++) {
            if (part->unk6 >= 0) {
                gte_ldv0(&work->unk1A4[part->unk6]);
                gte_rt();
                gte_stlvnl(&work->unk37C);
                position->vx = work->unk37C.vx;
                position->vy = work->unk37C.vy;
                position->vz = work->unk37C.vz;
            } else {
                position->vx = work->unk2F4.t[0];
                position->vy = work->unk2F4.t[1];
                position->vz = work->unk2F4.t[2];
            }
        }
    }
    partPosition = work->unk24C;
    work->unk2F4 = *view;
    gte_SetRotMatrix(&work->unk2F4);
    gte_ldclmv(model);
    gte_rtir();
    gte_stclmv(&work->unk334);
    gte_ldclmv((char*)model + 2);
    gte_rtir();
    gte_stclmv((char*)&work->unk334 + 2);
    gte_ldclmv((char*)model + 4);
    gte_rtir();
    gte_stclmv((char*)&work->unk334 + 4);
    {
        SnoboPart* part;
        SnoboRotation* rotation;
        SnoboTmdEntry* draw;
        s32 i;
        s32 mode;

        for (part = work->unk398; part->unk0 >= 0; part++, partPosition++) {
            gte_SetRotMatrix(&work->unk2F4);
            gte_SetTransMatrix(&work->unk2F4);
            gte_ldv0(partPosition);
            gte_rt();
            gte_stlvnl(work->unk314.t);
            rotation = &work->unk0[part->unk4];
            work->unk314.m[0][0] = rotation->m[0][0];
            work->unk314.m[0][1] = -rotation->m[0][1];
            work->unk314.m[0][2] = -rotation->m[0][2];
            work->unk314.m[1][0] = -rotation->m[1][0];
            work->unk314.m[1][1] = rotation->m[1][1];
            work->unk314.m[1][2] = rotation->m[1][2];
            work->unk314.m[2][0] = -rotation->m[2][0];
            work->unk314.m[2][1] = rotation->m[2][1];
            work->unk314.m[2][2] = rotation->m[2][2];
            gte_SetRotMatrix(&work->unk334);
            gte_ldclmv(&work->unk314);
            gte_rtir();
            gte_stclmv(&work->unk314);
            gte_ldclmv((char*)&work->unk314 + 2);
            gte_rtir();
            gte_stclmv((char*)&work->unk314 + 2);
            gte_ldclmv((char*)&work->unk314 + 4);
            gte_rtir();
            gte_stclmv((char*)&work->unk314 + 4);
            i = D_80105384++;
            draw = &D_801053B8[i];
            draw->unk0 = work->unk314;
            draw->unk20 = 0;
            draw->unk22 = part->unk0;
            mode = part->unk2;
            draw->unk28 = 0;
            draw->unk24 = mode;
        }
    }
}

extern DR_MODE D_80103E60;

void func_800AB494(void) { SetDrawMode(&D_80103E60, 1, 0, GetTPage(0, 0, 0x180, 0x100), NULL); }

// The clock as eight decimal digits: hundredths, seconds, minutes, hours.
typedef union {
    SnoboClock clock;
    struct {
        u32 d0 : 4;
        u32 d1 : 4;
        u32 d2 : 4;
        u32 d3 : 4;
        u32 d4 : 4;
        u32 d5 : 4;
        u32 d6 : 4;
        u32 d7 : 4;
    } digit;
} SnoboClockDigits;

// Adds a packed decimal step (three digits) to a packed decimal time and
// carries through seconds and minutes. The time stops at 99:99:99.99.
SnoboClock* func_800AB4DC(SnoboClock* result, SnoboClock time, u16 step) {
    SnoboClockDigits t;
    u16 digit;

    t.clock = time;
    digit = t.digit.d0 + (step & 0xF);
    step >>= 4;
    if (digit >= 10) {
        digit -= 10;
        step++;
    }
    t.digit.d0 = digit;
    digit = t.digit.d1 + (step & 0xF);
    step >>= 4;
    if (digit >= 10) {
        digit -= 10;
        step++;
    }
    t.digit.d1 = digit;
    t.digit.d2 += step;
    if (t.digit.d2 >= 10) {
        t.digit.d2 -= 10;
        t.digit.d3++;
        if (t.digit.d3 >= 10) {
            t.digit.d3 -= 10;
            t.digit.d4++;
            if (t.digit.d4 >= 10) {
                t.digit.d4 -= 10;
                t.digit.d5++;
                if (t.digit.d5 >= 6) {
                    t.digit.d5 -= 6;
                    t.digit.d6++;
                    if (t.digit.d6 >= 10) {
                        t.digit.d6 -= 10;
                        t.digit.d7++;
                        if (t.digit.d7 >= 10) {
                            t.clock.unk0 = 0x99999999;
                        }
                    }
                }
            }
        }
    }
    *result = t.clock;
    return result;
}

extern u8 D_800A034C[];
extern u8 D_800A0350[];
extern u8 D_800DF5AC[];
extern u8 D_800DF5B8[];
extern u8 D_800DF5C4[];
extern u8 D_800DF5D0[];

void func_800AB868(u8* dst, u32 value, s32 base);
void func_800AC42C(u8* text, s32 x, s32 y, s32 color);

void func_800AB700(u32 time, s16 x, s16 y) {
    func_800AC42C(D_800A034C, x, y, 0x808080);
    func_800AC42C(D_800A0350, x, y + 0xE, 0x808080);
    x += 0x24;
    if (D_80106A28 != 0) {
        func_800AB868(D_800DF5AC, time, 0x10);
        func_800AC42C(D_800DF5AC, x, y, 0x808080);
    } else {
        func_800AC42C(D_800DF5B8, x, y, 0x808080);
    }
    time = (D_801069C0 - 1)[D_80106A28].unk0;
    if (D_80106A28 != 0 && time != 0) {
        func_800AB868(D_800DF5C4, time, 0x30);
        func_800AC42C(D_800DF5C4, x, y + 0xE, 0x808080);
    } else {
        func_800AC42C(D_800DF5D0, x, y + 0xE, 0x808080);
    }
}

void func_800AB868(u8* dst, u32 value, s32 base) {
    dst[0] = base + (value >> 28);
    dst[1] = base + ((value >> 24) & 0xF);
    dst[3] = base + ((value >> 20) & 0xF);
    dst[4] = base + ((value >> 16) & 0xF);
    dst[6] = base + ((value >> 12) & 0xF);
    dst[7] = base + ((value >> 8) & 0xF);
    dst[8] = base + ((value >> 4) & 0xF);
}

extern u8 D_800DF5DC[];

void func_800AB8D8(u16 value, s16 x, s16 y) {
    s16 i;
    s32 shift;

    for (i = 1, shift = 8; i < 4; i++, shift -= 4) {
        D_800DF5DC[i] = ((value >> shift) & 0xF) + 0x10;
    }
    for (i = 1; i < 3; i++) {
        if (D_800DF5DC[i] != 0x10) {
            break;
        }
        D_800DF5DC[i] = 0x40;
    }
    func_800AC42C(D_800DF5DC, x, y, 0x808080);
}

INCLUDE_RODATA("asm/us/mini/snobo2/nonmatchings/snobo2", D_800A0094);

INCLUDE_RODATA("asm/us/mini/snobo2/nonmatchings/snobo2", D_800A034C);

INCLUDE_RODATA("asm/us/mini/snobo2/nonmatchings/snobo2", D_800A0350);

// The menu tables point into these strings at their original offsets.
const SnoboMenuText D_800A03C0 = {
    ">", "BEST", "TOTAL", "BALLOON", "TIME", "TECHNIQUE", "  4/#", "  3/#", "  2/40", "  1/30", "  0/30"};

void func_800AB9AC(s32 index, s32 selected) {
    s32 frame = (s16)D_8010537C;
    s32 pulse;
    SnoboMenu* menu = &D_800DF61C[index];
    s32 highlight;
    s32 y = menu->y;
    s32 x = menu->x - (menu->width >> 1);
    s32 i;

    pulse = frame << menu->shift;
    pulse &= 0x1F;
    if (pulse > 0x10) {
        pulse = 0x20 - pulse;
    }
    pulse = pulse * 2 + 0x60;
    highlight = pulse | ((pulse << 16) | (pulse << 8));
    for (i = 0; i < menu->rows; y += 12) {
        u8** text = &menu->text[i];
        s32 color = 0x505050;
        if (i == selected) {
            color = highlight;
        }
        func_800AC42C(*text, x, y, color);
        i++;
    }
    func_800AC42C((u8*)D_800A03C0.cursor, x - 9, selected * 12 + menu->y, highlight);
    ((SnoboScratch*)0x1F800000)->unk80 = -(menu->width + 0x20) / 2;
    ((SnoboScratch*)0x1F800000)->unk82 = menu->y - 6;
    ((SnoboScratch*)0x1F800000)->unk84 = menu->width + 0x20;
    ((SnoboScratch*)0x1F800000)->unk86 = menu->rows * 12 + 8;
    func_800AC580((SnoboScratch*)0x1F800000, 0x100, D_80105380 + 1);
}

void func_800ABB50(s32 frame) {
    u_long* prim;
    s32 level = frame & 0xF;

    if (level > 8) {
        level = 0x10 - level;
    }
    level = level * 16 + 0x40;
    frame = level | ((level << 16) | (level << 8));
    prim = (u_long*)D_8010538C;
    SNOBO_TAG(prim, 0x04000000);
    prim[SNOBO_W(1)] = frame | 0x66000000;
    prim[SNOBO_W(2)] = 0xFFC8FFA2;
    prim[SNOBO_W(3)] = 0x79C00000;
    prim[SNOBO_W(4)] = 0x003100BC;
    addPrim(&D_80105380[1], prim);
    prim += SNOBO_N(5);
    SNOBO_TAG(prim, 0x01000000);
    prim[SNOBO_W(1)] = 0xE1000498;
    addPrim(&D_80105380[1], prim);
    D_8010538C = (u8*)(prim + SNOBO_N(2));
}

void func_800ABC54(s32 frame) {
    u_long* prim;
    s32 level = frame & 0xF;

    if (level > 8) {
        level = 0x10 - level;
    }
    level = level * 16 + 0x40;
    frame = level | ((level << 16) | (level << 8));
    prim = (u_long*)D_8010538C;
    SNOBO_TAG(prim, 0x04000000);
    prim[SNOBO_W(1)] = frame | 0x66000000;
    prim[SNOBO_W(2)] = 0xFFCBFF92;
    prim[SNOBO_W(3)] = 0x79C03200;
    prim[SNOBO_W(4)] = 0x004A00E6;
    addPrim(&D_80105380[1], prim);
    prim += SNOBO_N(5);
    SNOBO_TAG(prim, 0x01000000);
    prim[SNOBO_W(1)] = 0xE1000498;
    addPrim(&D_80105380[1], prim);
    D_8010538C = (u8*)(prim + SNOBO_N(2));
}

void func_800ABD5C(s32 frame) {
    u_long* prim;
    s32 level = frame & 0xF;

    if (level > 8) {
        level = 0x10 - level;
    }
    level = level * 16 + 0x40;
    frame = level | ((level << 16) | (level << 8));
    prim = (u_long*)D_8010538C;
    SNOBO_TAG(prim, 0x04000000);
    prim[SNOBO_W(1)] = frame | 0x66000000;
    prim[SNOBO_W(2)] = 0xFFC6FFA6;
    prim[SNOBO_W(3)] = 0x7A408000;
    prim[SNOBO_W(4)] = 0x002400B4;
    addPrim(&D_80105380[1], prim);
    prim += SNOBO_N(5);
    SNOBO_TAG(prim, 0x01000000);
    prim[SNOBO_W(1)] = 0xE1000498;
    addPrim(&D_80105380[1], prim);
    D_8010538C = (u8*)(prim + SNOBO_N(2));
}

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
} SnoboSprite; // size:0x10

extern SnoboSprite D_800DF68C[];

void func_800ABE64(s32 index) {
    u_long* prim = (u_long*)D_8010538C;
    SnoboSprite* sprite;

    SNOBO_TAG(prim, 0x04000000);
    prim[SNOBO_W(1)] = 0x65000000;
    sprite = &D_800DF68C[index];
    prim[SNOBO_W(2)] = sprite->unk0;
    prim[SNOBO_W(3)] = sprite->unk4;
    prim[SNOBO_W(4)] = sprite->unk8;
    addPrim(&D_80105380[2], prim);
    prim += SNOBO_N(5);
    SNOBO_TAG(prim, 0x01000000);
    prim[SNOBO_W(1)] = sprite->unkC;
    addPrim(&D_80105380[2], prim);
    D_8010538C = (u8*)(prim + SNOBO_N(2));
}

void func_800AC580(SnoboScratch* panel, s32 height, OT_TYPE* ot);

// The place names, the point texts that this function fills in, and the row
// heights of the point table.
extern u8* D_800DF74C[];
extern u8* D_800DF760[];
extern s16 D_800DF774[];

// Draws the point table. The fourth row blinks. The points of the first four
// rows are the four words from D_80105390 on; the fifth row is the course's
// own.
const char D_800A0418[6][8] = {"PTS.", "5TH.", "4TH.", "3RD.", "2ND.", "1ST."};

void func_800ABF3C(SnoboScratch* panel, s32 time, OT_TYPE* ot) {
    s32 count;
    s32 digit;
    s32 points;
    s32 level;
    s32 height;
    s32 i;
    u8* str;

    if (time >= 0x10) {
        count = ((time - 0x10) >> 4) + 1;
        panel->unk0 = count;
        if (count > 5) {
            panel->unk0 = 5;
        }
        for (i = 0; i < panel->unk0; i++) {
            str = D_800DF760[i];
            if (i >= 4) {
                points = D_80106AF4[D_80106A28 - 1];
            } else {
                points = (&D_80105390)[i];
            }
            if (points >= 100) {
                *(u32*)str = 0x2F303031;
            } else {
                str[0] = '@';
                digit = points / 10;
                if (digit != 0) {
                    str[1] = digit + '0';
                } else {
                    str[1] = '@';
                }
                digit = points % 10;
                str[2] = digit + '0';
            }
        }
        for (i = 0; i < panel->unk0; i++) {
            if (i == 3) {
                level = (s16)D_8010537C;
                level &= 0x1F;
                if (level > 0x10) {
                    level = 0x20 - level;
                }
                level = level * 2 + 0x60;
                level |= (level << 16) | (level << 8);
                panel->unk4 = level;
            } else {
                panel->unk4 = 0x787878;
            }
            func_800AC42C(D_800DF74C[i], -0x45, D_800DF774[i], panel->unk4);
            func_800AC42C(D_800DF760[i], -7, D_800DF774[i], panel->unk4);
            func_800AC42C((u8*)D_800A0418[0], 0x2C, D_800DF774[i], panel->unk4);
        }
    }
    height = time << 4;
    panel->unk80 = -0x4D;
    panel->unk82 = -0x36;
    panel->unk84 = 0x99;
    panel->unk86 = 0x4C;
    if (height > 0x100) {
        height = 0x100;
    }
    if (height != 0) {
        func_800AC580(panel, height, ot);
    }
}

// The letter in "COURSE A RECORD". The string starts 7 bytes before it, at an
// address that has no symbol.
extern u8 D_800DF787;
// The digits of the time text "00'00\"000", then the text of an empty row.
// Retail writes each digit through its own symbol: an array or a struct here
// makes the compiler keep one base address in a register.
extern u8 D_800DF790;
extern u8 D_800DF791;
extern u8 D_800DF793;
extern u8 D_800DF794;
extern u8 D_800DF796;
extern u8 D_800DF797;
extern u8 D_800DF798;
extern u8 D_800DF79C[];
// The row labels, "1ST." to "5TH.".
extern u8* D_800DF7A8[];

// Draws the record table of one course. The row `row` blinks.
void func_800AC1C8(s32 course, s32 row, s32 time) {
    s32 count = (time - 0x10) >> 2;
    s32 level;
    s32 blink;
    s32 color;
    s32 i;
    SnoboRecord record;
    u8* letter;
    u8* str;

    if (count > 5) {
        count = 5;
    }
    if (count > 0) {
        level = (s16)D_8010537C;
        level &= 0x1F;
        if (level > 0x10) {
            level = 0x20 - level;
        }
        level = level * 2 + 0x60;
        blink = level | ((level << 16) | (level << 8));
        letter = &D_800DF787;
        *letter = course + 'A';
        func_800AC42C(letter - 7, -0x32, -0x3A, 0x787878);
        for (i = 0; i < count; i++) {
            color = 0x787878;
            if (i == row) {
                color = blink;
            }
            func_800AC42C(D_800DF7A8[i], -0x30, i * 0xE - 0x2A, color);
            record = D_80106B08[course][i];
            if (record.unk0 != 0) {
                D_800DF790 = (record.unk0 >> 28) + '0';
                D_800DF791 = ((record.unk0 >> 24) & 0xF) + '0';
                D_800DF793 = ((record.unk0 >> 20) & 0xF) + '0';
                D_800DF794 = ((record.unk0 >> 16) & 0xF) + '0';
                D_800DF796 = ((record.unk0 >> 12) & 0xF) + '0';
                D_800DF797 = ((record.unk0 >> 8) & 0xF) + '0';
                D_800DF798 = ((record.unk0 >> 4) & 0xF) + '0';
                str = &D_800DF790;
            } else {
                str = D_800DF79C;
            }
            func_800AC42C(str, -0x10, i * 0xE - 0x2A, color);
        }
    }
    // The frame height. Retail keeps it in the register of the loop counter.
    i = time << 4;
    ((SnoboScratch*)0x1F800000)->unk80 = -0x3E;
    ((SnoboScratch*)0x1F800000)->unk82 = -0x40;
    ((SnoboScratch*)0x1F800000)->unk84 = 0x7C;
    ((SnoboScratch*)0x1F800000)->unk86 = 0x5C;
    if (i > 0x100) {
        i = 0x100;
    }
    if (i != 0) {
        func_800AC580((SnoboScratch*)0x1F800000, i, D_80105380 + 1);
    }
}

// One character of the small font: two words of a sprite primitive. The low
// byte of the second word is the width.
typedef struct {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ u32 unk4;
} SnoboGlyph; // size:0x8

extern SnoboGlyph D_800DF7C4[];

// Draws a string with one sprite for each character, then a draw mode.
void func_800AC42C(u8* text, s32 x, s32 y, s32 color) {
    u_long* prim = (u_long*)D_8010538C;
    SnoboGlyph* glyph;
    u_long word;
    s32 idx;
    u8 c;

    while ((c = *text++) != 0) {
        if (c == ' ') {
            x += 4;
        } else {
            word = 0x04000000;
            SNOBO_TAG(prim, word);
            idx = c - 0x10;
            glyph = &D_800DF7C4[idx];
            prim[SNOBO_W(1)] = color | 0x64000000;
            word = (y << 16) | (x & 0xFFFF);
            prim[SNOBO_W(2)] = word;
            prim[SNOBO_W(3)] = glyph->unk0;
            prim[SNOBO_W(4)] = glyph->unk4;
            addPrim(D_80105380 + 1, prim);
            x = x + (u8)glyph->unk4 - 1;
            prim += SNOBO_N(5);
        }
    }
    *(DR_MODE*)prim = D_80103E60;
    addPrim(D_80105380 + 1, prim);
    prim += SNOBO_N(3);
    D_8010538C = (u8*)prim;
}

// What func_800AC914 and func_800AC9C8 draw: a colour word, then four screen
// points from 0x88 on.
typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8 unk4[0x84];
    /* 0x88 */ s16 unk88;
    /* 0x8A */ s16 unk8A;
    /* 0x8C */ s16 unk8C;
    /* 0x8E */ s16 unk8E;
    /* 0x90 */ s16 unk90;
    /* 0x92 */ s16 unk92;
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
} SnoboDot;

u_long* func_800AC914(SnoboDot* dot, u_long* prim, OT_TYPE* ot);
u_long* func_800AC9C8(SnoboDot* dot, u_long* prim, OT_TYPE* ot);

// Draws the menu frame and links its lines and tiles into the ordering table.
void func_800AC580(SnoboScratch* panel, s32 height, OT_TYPE* ot) {
    SnoboDot* dot = (SnoboDot*)panel;
    u_long* prim = (u_long*)D_8010538C;
    s32 widthProduct;
    s32 heightProduct;
    s32 scaled;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s16 rightEdge;
    s16 bottomEdge;

    widthProduct = panel->unk84 * height;
    scaled = widthProduct >> 8;
    left = panel->unk80 + (panel->unk84 >> 1) - (widthProduct >> 9);
    right = left + scaled;
    heightProduct = panel->unk86 * height;
    scaled = heightProduct >> 8;
    top = panel->unk82 + (panel->unk86 >> 1) - (heightProduct >> 9);
    bottom = top + scaled;
    panel->unk0 = 0xE0E0E0;
    dot->unk88 = left;
    rightEdge = right - 1;
    dot->unk8C = dot->unk90 = rightEdge;
    dot->unk94 = left - 1;
    dot->unk8A = dot->unk8E = top - 2;
    dot->unk92 = dot->unk96 = top - 1;
    prim = func_800AC914(dot, prim, ot);
    bottomEdge = bottom - 1;
    dot->unk88 = dot->unk8C = right;
    dot->unk90 = dot->unk94 = right + 1;
    dot->unk8A = top - 1;
    dot->unk8E = dot->unk92 = bottomEdge;
    dot->unk96 = top;
    prim = func_800AC914(dot, prim, ot);
    dot->unk88 = right;
    dot->unk8C = dot->unk90 = left;
    dot->unk94 = rightEdge;
    dot->unk8A = dot->unk8E = bottom;
    dot->unk92 = dot->unk96 = bottom + 1;
    prim = func_800AC914(dot, prim, ot);
    dot->unk88 = dot->unk8C = left - 1;
    dot->unk90 = dot->unk94 = left - 2;
    dot->unk8A = bottom;
    dot->unk8E = dot->unk92 = top;
    dot->unk96 = bottomEdge;
    prim = func_800AC914(dot, prim, ot);
    dot->unk88 = left;
    dot->unk8A = top;
    prim = func_800AC9C8(dot, prim, ot);
    dot->unk88 = rightEdge;
    prim = func_800AC9C8(dot, prim, ot);
    dot->unk8A = bottomEdge;
    prim = func_800AC9C8(dot, prim, ot);
    dot->unk88 = left;
    prim = func_800AC9C8(dot, prim, ot);
    panel->unk0 = 0x202020;
    dot->unk88 = dot->unk8C = left;
    dot->unk90 = left + 1;
    dot->unk94 = right - 2;
    dot->unk8E = top + 1;
    dot->unk92 = dot->unk96 = top;
    dot->unk8A = bottom - 2;
    prim = func_800AC914(dot, prim, ot);
    dot->unk88 = left + 2;
    dot->unk8C = rightEdge;
    dot->unk90 = dot->unk94 = right + 2;
    dot->unk8A = dot->unk8E = bottom + 2;
    dot->unk92 = bottomEdge;
    dot->unk96 = top + 2;
    prim = func_800AC914(dot, prim, ot);
    dot->unk88 = left + 1;
    dot->unk8A = top + 1;
    prim = func_800AC9C8(dot, prim, ot);
    SNOBO_TAG(prim, 0x03000000);
    prim[SNOBO_W(1)] = 0x62402020;
    prim[SNOBO_W(2)] = (((s16)top + 1) << 16) | (u16)(left + 1);
    prim[SNOBO_W(3)] = ((bottomEdge - (s16)top) << 16) | (u16)(right - 1 - left);
    addPrim(ot, prim);
    prim += SNOBO_N(4);
    D_8010538C = (u8*)prim;
}

// Writes a line through the four points, links it into the ordering table and
// returns the address after it.
u_long* func_800AC914(SnoboDot* dot, u_long* prim, OT_TYPE* ot) {
    SNOBO_TAG(prim, 0x06000000);
    prim[SNOBO_W(1)] = dot->unk0 | 0x4C000000;
    prim[SNOBO_W(2)] = (dot->unk8A << 16) | (u16)dot->unk88;
    prim[SNOBO_W(3)] = (dot->unk8E << 16) | (u16)dot->unk8C;
    prim[SNOBO_W(4)] = (dot->unk92 << 16) | (u16)dot->unk90;
    prim[SNOBO_W(5)] = (dot->unk96 << 16) | (u16)dot->unk94;
    prim[SNOBO_W(6)] = 0x55555555;
    addPrim(ot, prim);
    return prim + SNOBO_N(7);
}

// Writes a one-pixel tile at (unk88, unk8A), links it into the ordering table
// and returns the address after it.
u_long* func_800AC9C8(SnoboDot* dot, u_long* prim, OT_TYPE* ot) {
    SNOBO_TAG(prim, 0x02000000);
    prim[SNOBO_W(1)] = dot->unk0 | 0x68000000;
    prim[SNOBO_W(2)] = (dot->unk8A << 16) | (u16)dot->unk88;
    addPrim(ot, prim);
    return prim + SNOBO_N(3);
}

// The powers of two as binary-coded decimal: 1, 2, 4, 8, 0x16, 0x32, ...
extern u16 D_800DFA1C[];

u16 func_800ACAA4(u16 a, u16 b);

// Turns a number into four binary-coded decimal digits.
u16 func_800ACA34(u16 value) {
    u16 result = 0;
    u16* table = D_800DFA1C;

    while (value != 0) {
        if (value & 1) {
            result = func_800ACAA4(result, *table);
        }
        value >>= 1;
        table++;
    }
    return result;
}

// Adds two numbers of four binary-coded decimal digits.
u16 func_800ACAA4(u16 a, u16 b) {
    u16 result = 0;
    u16 carry = 0;
    s16 shift;
    u16 digit;

    for (shift = 0; shift < 13; shift += 4) {
        carry += ((a >> shift) & 0xF) + ((b >> shift) & 0xF);
        digit = carry;
        if (digit >= 10) {
            digit -= 10;
            carry = 1;
        } else {
            carry = 0;
        }
        result |= digit << shift;
    }
    return result;
}

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} SnoboSlot; // size:0x20

extern SnoboSlot D_80103E6C[];
extern s16 D_80103F6C;

void func_800ACB2C(void) {
    SnoboSlot* slot;
    s32 i;

    D_80103F6C = 0;
    slot = D_80103E6C;
    for (i = 7; i != -1; i--) {
        slot->unk0 = 0;
        slot++;
    }
}

void func_800ACB5C(SnoboPlayer* player) {
    SnoboSlot* slot;
    s32 idx;
    s32 i;
    s32 x;

    if (player->unk14 >= 0x80) {
        idx = D_80103F6C;
        i = 8;
        while (D_80103E6C[idx].unk0 != 0 && --i != 0) {
            idx = (idx + 1) & 7;
        }
        slot = &D_80103E6C[idx];
        slot->unk0 = 1;
        D_80103F6C = (idx + 1) & 7;
        x = (player->unk34.pad >> 12) + 0x80;
        if (x > 0xF0) {
            x = 0xF0;
        }
        slot->unk14 = x;
        slot->unk16 = 0x10;
        slot->unk18 = 0x10;
        slot->unk1A = (player->unk14 >> 8) + (player->unk34.pad >> 16);
        slot->unk1C = 0x10;
        slot->unk1E = (player->unk14 >> 7) + (player->unk34.pad >> 16);
        slot->unkC = -(player->unk34.vx >> 14);
        slot->unkE = -(player->unk14 >> 7) * 3 / 2;
        slot->unk10 = -(player->unk34.vz >> 14);
        slot->unk4 = 0;
        slot->unk6 = 0;
        slot->unk8 = 0;
        slot->unkA = 8;
    }
}

extern u16 D_800DFA3C;

void func_800ACCBC(SnoboPlayer* player, MATRIX* matrix, SnoboView* view, s32 update) {
    u32* prim;
    u32 brightness;
    s32 x;
    s32 left, top, bottom;
    u32 uv;
    s32 textureV;
    u32 packedV;
    u32 bottomUV;

    if (D_80106AF8->unkC[D_801069CC] & 0x10) {
        return;
    }
    if (update != 0) {
        D_800DFA3C++;
    }
    if (player->unk12 < 3) {
        prim = (u32*)D_8010538C;
        SNOBO_TAG(prim, 0x09000000);
        brightness = (s16)(u16)player->unk14 >> 3;
        if (brightness > 0xF0) {
            brightness = 0xF0;
        }
        prim[SNOBO_W(1)] = (brightness << 16) | 0x2E000000 | (brightness << 8) | brightness;
        view->unk10.vx = (player->unk24.vx >> 12) - (u16)D_80106A60.vx;
        view->unk10.vy = (player->unk24.vy >> 12) - (u16)D_80106A60.vy;
        view->unk10.vz = (player->unk24.vz >> 12) - (u16)D_80106A60.vz;
        ApplyMatrix(matrix, &view->unk10, (VECTOR*)view->unk40.t);
        view->unk40.t[0] += matrix->t[0];
        view->unk40.t[1] += matrix->t[1];
        view->unk40.t[2] += matrix->t[2];
        SetTransMatrix(&view->unk40);
        view->unk10.vz = 0;
        view->unk10.vy = 0;
        view->unk10.vx = 0;
        gte_ldv0(&view->unk10);
        gte_rtps();
        gte_stsxy(&view->unk0);
        gte_stszotz(&view->unk4);
        x = ((SnoboScreenXY*)&view->unk0)->vx;
        textureV = ((SnoboScreenXY*)&view->unk0)->vy;
        left = x - 0x20;
        x += 0x20;
        top = textureV - 0x28;
        bottom = textureV + 0x18;
        textureV = ((D_800DFA3C << 4) & 0x60) + 0x80;
        uv = textureV << 8;
        prim[SNOBO_W(2)] = (top << 16) | (left & 0xFFFF);
        prim[SNOBO_W(4)] = (top << 16) | (x & 0xFFFF);
        prim[SNOBO_W(6)] = (bottom << 16) | (left & 0xFFFF);
        prim[SNOBO_W(8)] = (bottom << 16) | (x & 0xFFFF);
        packedV = uv & 0xFFFF;
        prim[SNOBO_W(3)] = packedV | 0x78C00000;
        uv = packedV | (getTPage(0, 1, 0x140, 0x100) << 16) | 0x1F;
        bottomUV = (textureV + 0x1F) << 8;
        prim[SNOBO_W(5)] = uv;
        prim[SNOBO_W(7)] = bottomUV & 0xFF00;
        prim[SNOBO_W(9)] = (u16)(bottomUV | 0x1F);
        addPrim(D_80105380 + 1, prim);
        D_8010538C = (u8*)(prim + SNOBO_N(10));
    }
}

// The layout of a TMD file: the three tops are offsets from the first object
// until func_800ACF90 turns them into addresses.
typedef struct {
    /* 0x00 */ u32 vert_top;
    /* 0x04 */ u32 n_vert;
    /* 0x08 */ u32 normal_top;
    /* 0x0C */ u32 n_normal;
    /* 0x10 */ u32 primitive_top;
    /* 0x14 */ u32 n_primitive;
    /* 0x18 */ s32 scale;
} SnoboTmdObject; // size:0x1C

typedef struct {
    /* 0x00 */ u32 id;
    /* 0x04 */ s32 flags;
    /* 0x08 */ s32 nobj;
    /* 0x0C */ SnoboTmdObject objs[1];
} SnoboTmd;

void func_800ACF90(void* arg) {
    SnoboTmd* tmd = arg;
    SnoboTmdObject* obj;
    u32 base;
    s32 i;

    if (tmd->flags >= 0) {
        obj = tmd->objs;
        i = tmd->nobj;
        // The address of the first object, in words.
        base = (u32)obj / 4;
        while (--i != -1) {
            obj->vert_top = base * 4 + obj->vert_top;
            obj->normal_top = base * 4 + obj->normal_top;
            obj->primitive_top = base * 4 + obj->primitive_top;
            obj++;
        }
        tmd->flags |= 0x80000000;
    }
}

// The scratchpad while the TMD models are drawn: up to 84 screen points and
// their depths, the result of the winding test or the depth, and the next
// free primitive.
typedef struct {
    /* 0x000 */ SnoboTmd* unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ OT_TYPE* unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14[84];
    /* 0x164 */ s32 unk164[84];
    /* 0x2B4 */ u8 unk2B4[8];
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ u8 unk2C0[0xC];
    /* 0x2CC */ u_long* unk2CC;
} SnoboTmdWork;

extern void (*D_800DFA40[])(SnoboTmdWork* work, void* prims, u32 count);

void func_800AD15C(SnoboTmdWork* work);

// func_800AD00C to func_800AD958 draw the TMD models. The splitter marks some
// of them handwritten, but they are C with the old GTE macros (the `move $12`
// forms of inline_o.h).
u8* func_800AD00C(void* tmd, OT_TYPE* ot, u8* prim) {
    SnoboTmdWork* work = (SnoboTmdWork*)0x1F800000;
    SnoboTmdEntry* entry;
    s32 i;

    gte_SetFarColor(0xFF, 0xFF, 0xFF);
    entry = D_801053B8;
    i = D_80105384;
    work->unk0 = tmd;
    work->unk8 = ot;
    work->unk2CC = (u_long*)prim;
    while (--i != -1) {
        work->unk4 = entry->unk22;
        work->unkC = entry->unk24;
        work->unk10 = entry->unk28;
        switch (entry->unk20) {
        case 0:
            gte_SetRotMatrix(&entry->unk0);
        case 1:
            gte_SetTransMatrix(&entry->unk0);
            break;
        }
        func_800AD15C(work);
        entry++;
    }
    D_80105384 = 0;
    return (u8*)work->unk2CC;
}

// Transforms the points of one object of the model, three at a time, then
// calls the drawing function for the object's kind of primitive.
void func_800AD15C(SnoboTmdWork* work) {
    s32* sxy = work->unk14;
    // The objects follow the 12 bytes of the TMD header.
    SnoboTmdObject* obj = (SnoboTmdObject*)((u8*)work->unk0 + work->unk4 * sizeof(SnoboTmdObject) + 12);
    s32 count = obj->n_vert;
    SVECTOR* v = (SVECTOR*)obj->vert_top;
    s32* sz = work->unk164;

    if (count < 85) {
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        sxy += 3;
        gte_stsz3c(sz);
        count -= 3;
        while (count > 0) {
            v += 3;
            sz += 3;
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
            sxy += 3;
            gte_stsz3c(sz);
            count -= 3;
        }
        D_800DFA40[work->unkC & 0xFFFF](work, (void*)obj->primitive_top, obj->n_primitive);
    }
}

// One Gouraud triangle of a TMD model: three colour words (the first holds
// the GPU code) and three point numbers.
typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
} SnoboTmdG3; // size:0x18

// Draws the Gouraud triangles of a TMD model: a winding test, the average
// depth, then a POLY_G3 for each visible one.
void func_800AD2C8(SnoboTmdWork* work, SnoboTmdG3* src, u32 count) {
    s32* sxy = work->unk14;
    u_long* prim = work->unk2CC;
    s32* sz = work->unk164;
    s32 n0;
    s32 n1;
    s32 n2;

    while (count-- != 0) {
        n0 = src->unk10;
        n1 = src->unk12;
        n2 = src->unk14;
        gte_ldsxy3(sxy[n0], sxy[n1], sxy[n2]);
        gte_nclip();
        gte_stopz(&work->unk2BC);
        if (work->unk2BC > 0) {
            gte_ldsz3(sz[n0], sz[n1], sz[n2]);
            gte_avsz3();
            gte_stotz(&work->unk2BC);
            if (work->unk2BC > 0 && work->unk2BC < 0x1000) {
                SNOBO_TAG(prim, 0x06000000);
                prim[SNOBO_W(2)] = sxy[n0];
                prim[SNOBO_W(4)] = sxy[n1];
                prim[SNOBO_W(6)] = sxy[n2];
                prim[SNOBO_W(1)] = src->unk4;
                prim[SNOBO_W(3)] = src->unk8;
                prim[SNOBO_W(5)] = src->unkC;
                addPrim(&work->unk8[work->unk2BC], prim);
                prim += SNOBO_N(7);
            }
        }
        src++;
    }
    work->unk2CC = prim;
}

// As func_800AD2C8, with the three colours blended toward the far colour by
// the amount in unk10.
void func_800AD4C4(SnoboTmdWork* work, SnoboTmdG3* src, u32 count) {
    s32* sxy = work->unk14;
    u_long* prim = work->unk2CC;
    s32 depth = work->unk10;
    s32* sz = work->unk164;
    s32 n0;
    s32 n1;
    s32 n2;

    while (count-- != 0) {
        n0 = src->unk10;
        n1 = src->unk12;
        n2 = src->unk14;
        gte_ldsxy3(sxy[n0], sxy[n1], sxy[n2]);
        gte_nclip();
        gte_stopz(&work->unk2BC);
        if (work->unk2BC > 0) {
            gte_ldsz3(sz[n0], sz[n1], sz[n2]);
            gte_avsz3();
            gte_stotz(&work->unk2BC);
            if (work->unk2BC > 0 && work->unk2BC < 0x1000) {
                SNOBO_TAG(prim, 0x06000000);
                prim[SNOBO_W(2)] = sxy[n0];
                prim[SNOBO_W(4)] = sxy[n1];
                prim[SNOBO_W(6)] = sxy[n2];
                gte_ldrgb3(&src->unkC, &src->unk8, &src->unk4);
                gte_lddp(depth);
                gte_dpct();
                gte_strgb3(&prim[SNOBO_W(5)], &prim[SNOBO_W(3)], &prim[SNOBO_W(1)]);
                addPrim(&work->unk8[work->unk2BC], prim);
                prim += SNOBO_N(7);
            }
        }
        src++;
    }
    work->unk2CC = prim;
}

// One textured triangle of a TMD model: the texture words, a colour and three
// point numbers.
typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
} SnoboTmdFT3; // size:0x1C

// Draws the textured triangles of a TMD model as POLY_FT3. unk10 holds the
// colour in its high half and a CLUT in its low half; with no CLUT there, the
// one of the first triangle is used for all of them.
void func_800AD714(SnoboTmdWork* work, SnoboTmdFT3* src, u32 count) {
    s32* sxy = work->unk14;
    s32* sz = work->unk164;
    u32 clut = work->unk10 << 16;
    u32 colour = (work->unk10 & 0xFFFF0000) | 0x25000000;
    u_long* prim;
    s32 n0;
    s32 n1;
    s32 n2;

    if (clut == 0) {
        clut = src->unk6 << 16;
    }
    prim = work->unk2CC;
    while (count-- != 0) {
        n0 = src->unk14;
        n1 = src->unk16;
        n2 = src->unk18;
        gte_ldsxy3(sxy[n0], sxy[n1], sxy[n2]);
        gte_nclip();
        gte_stopz(&work->unk2BC);
        if (work->unk2BC > 0) {
            gte_ldsz3(sz[n0], sz[n1], sz[n2]);
            gte_avsz3();
            gte_stotz(&work->unk2BC);
            if (work->unk2BC > 0 && work->unk2BC < 0x1000) {
                SNOBO_TAG(prim, 0x07000000);
                prim[SNOBO_W(1)] = colour;
                prim[SNOBO_W(2)] = sxy[n0];
                prim[SNOBO_W(4)] = sxy[n1];
                prim[SNOBO_W(6)] = sxy[n2];
                prim[SNOBO_W(3)] = src->unk4 | clut;
                prim[SNOBO_W(5)] = src->unk8;
                prim[SNOBO_W(7)] = src->unkC;
                addPrim(&work->unk8[work->unk2BC], prim);
                prim += SNOBO_N(8);
            }
        }
        src++;
    }
    work->unk2CC = prim;
}

// Draws the half-transparent Gouraud triangles of a TMD model: a winding
// test, the average depth, then a POLY_G3 and a draw mode for each visible
// one. The blend rate is in the low two bits of unk10.
void func_800AD958(SnoboTmdWork* work, SnoboTmdG3* src, u32 count) {
    s32* sxy = work->unk14;
    s32* sz = work->unk164;
    u_long* prim = work->unk2CC;
    u32 mode = ((work->unk10 & 3) << 5) | 0xE1000200;
    s32 n0;
    s32 n1;
    s32 n2;

    while (count-- != 0) {
        n0 = src->unk10;
        n1 = src->unk12;
        n2 = src->unk14;
        gte_ldsxy3(sxy[n0], sxy[n1], sxy[n2]);
        gte_nclip();
        gte_stopz(&work->unk2BC);
        if (work->unk2BC > 0) {
            gte_ldsz3(sz[n0], sz[n1], sz[n2]);
            gte_avsz3();
            gte_stotz(&work->unk2BC);
            if (work->unk2BC > 0 && work->unk2BC < 0x1000) {
                SNOBO_TAG(prim, 0x06000000);
                prim[SNOBO_W(2)] = sxy[n0];
                prim[SNOBO_W(4)] = sxy[n1];
                prim[SNOBO_W(6)] = sxy[n2];
                prim[SNOBO_W(1)] = src->unk4 | 0x02000000;
                prim[SNOBO_W(3)] = src->unk8;
                prim[SNOBO_W(5)] = src->unkC;
                addPrim(&work->unk8[work->unk2BC], prim);
                prim += SNOBO_N(7);
                SNOBO_TAG(prim, 0x01000000);
                prim[SNOBO_W(1)] = mode;
                addPrim(&work->unk8[work->unk2BC], prim);
                prim += SNOBO_N(2);
            }
        }
        src++;
    }
    work->unk2CC = prim;
}

// An object on the course. unk28 to unk30 are its position and unk6C to unk74
// its speed; unk38 is its handler. unk3C is another object for some kinds and
// a small number for others.
typedef struct SnoboObject {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ void (*unk38)(struct SnoboObject* obj);
    /* 0x3C */ struct SnoboObject* unk3C;
    /* 0x40 */ struct SnoboObject* unk40;
    /* 0x44 */ struct SnoboObject* unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ MATRIX unk4C;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s16 unk84;
    /* 0x86 */ s16 unk86;
    /* 0x88 */ s16 unk88;
    /* 0x8A */ s16 unk8A;
} SnoboObject;

// What a new object starts from: a copy of a SnoboObject from unk4 to unk48.
// unk24 is the position (unk28 to unk34 of the object).
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4[8];
    /* 0x0C */ u32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 unk16[4];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u8 unk1E[6];
    /* 0x24 */ VECTOR unk24;
    /* 0x34 */ void (*unk34)(SnoboObject* obj);
    /* 0x38 */ s32 unk38;
    /* 0x3C */ u8 unk3C[0xC];
} SnoboObjectInit; // size:0x48

// The 32 objects of the course. A search for a free one starts at D_801050F0.
extern SnoboObject D_80103F70[32];
extern s16 D_801050F0;

// Returns a free object of the 32, or NULL. The search starts after the
// object it returned last.
static inline SnoboObject* SnoboFindFreeObject(void) {
    SnoboObject* obj;
    s32 idx = D_801050F0;
    s32 i;

    for (i = 0x1F; i != -1; i--) {
        obj = &D_80103F70[idx];
        if (obj->unk0 == 0) {
            D_801050F0 = (idx + 1) & 0x1F;
            return obj;
        }
        idx = (idx + 1) & 0x1F;
    }
    return NULL;
}

// Makes a new object from init. Retail inlines this in every caller, and no
// caller tests the result before it writes to the object.
static inline SnoboObject* SnoboSpawnObject(s32 state, u16 node, SnoboObjectInit* init) {
    SnoboObject* obj = SnoboFindFreeObject();

    if (obj != NULL) {
        obj->unk0 = state;
        obj->unk1 = 0;
        obj->unk2 = node;
        *(SnoboObjectInit*)&obj->unk4 = *init;
        obj->unk6C = 0;
        obj->unk70 = 0;
        obj->unk74 = 0;
        obj->unk78 = 0;
        obj->unk84 = 0;
        obj->unk86 = 0;
        obj->unk88 = 0;
        obj->unk8A = 0;
    }
    return obj;
}

// What a course point passes to the function that makes its object. unk2 to
// unk6 are added to the position of the point. The five record types differ
// in length only: a table of two records steps by the size of its type.
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} SnoboSpawnShort; // size:0x8

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
} SnoboSpawn; // size:0xA

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
} SnoboSpawnWide; // size:0xC

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ s16 unkC;
} SnoboSpawnLong; // size:0xE

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ s16 unkC;
    /* 0xE */ s16 unkE;
} SnoboSpawnFull; // size:0x10

void func_800ADBD8(s16 id, SnoboSpawn* spawn);
void func_800ADE94(s16 id, SnoboSpawn* spawn);
void func_800AEAD0(s16 id, SnoboSpawnWide* spawn);
void func_800AF040(s16 id, SnoboSpawnShort* spawn);
void func_800AF868(s16 id, SnoboSpawnWide* spawn);
void func_800AFD7C(s16 id, SnoboSpawn* spawn);
void func_800B1248(s16 id, SnoboSpawnFull* spawn);
void func_800B19D4(s16 id, SnoboSpawn* spawn);
void func_800B1D74(s16 id, SnoboSpawn* spawn);
void func_800B2870(s16 id, SnoboSpawnWide* spawn);
void func_800B29EC(s16 id, SnoboSpawnShort* spawn);
void func_800B2D70(s16 id, SnoboSpawnShort* spawn);
void func_800B33F8(s16 id, SnoboSpawn* spawn);
void func_800B37E8(s16 id, SnoboSpawnLong* spawn);
void func_800B3AB4(void);

// The position of each course point.
extern SnoboPoint D_800C5A8C[];
extern SnoboObjectInit D_800DFA98;

void func_800ADBD8(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFA98.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFA98.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFA98.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFA98.unk24.vz = (spawn->unk6 + point->vz) << 12;
        D_800DFA98.unk24.pad = D_800DFA98.unk24.vy;
        D_800DFA98.unk0 = spawn->unk8 + 0xB2;
        SnoboSpawnObject(1, id, &D_800DFA98);
    }
}

extern s16 D_80105374;

// The height of the slope at depth z, in the units of unk2C.
#define SNOBO_SLOPE(z) (((((z) >> 12) - 45122) * 22629 / 84531 + 68150) << 12)

void func_800ADDFC(SnoboObject* obj);
void func_800B43C8(SnoboObject* obj);

void func_800ADD64(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        D_80105374 = obj->unk2;
        if (obj->unk1 & 2) {
            obj->unk70 = -0x28000;
            obj->unk6C = obj->unk7C;
            obj->unk74 = obj->unk80;
            func_800A1C4C(3, 0xF0, 0);
            obj->unk14 = 0;
            obj->unk38 = func_800ADDFC;
        } else {
            obj->unk38 = func_800B43C8;
        }
    }
}

void func_800ADDFC(SnoboObject* obj) {
    if (obj->unk2C > obj->unk34) {
        obj->unk0 = 0;
        return;
    }
    obj->unk24 = 0;
    obj->unk2 = D_80106A30;
    obj->unk28 += obj->unk6C;
    obj->unk2C += obj->unk70;
    obj->unk30 += obj->unk74;
    obj->unk70 += 0x1000;
    obj->unk1E -= 0x20;
    if (obj->unk70 > 0) {
        obj->unk8A++;
    }
}

extern SnoboObjectInit D_800DFAE0;

void func_800ADE94(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFAE0.unk38 = spawn->unk8;
        D_800DFAE0.unk0 = spawn->unk8 + 0xB2;
        D_800DFAE0.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFAE0.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFAE0.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFAE0.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800DFAE0);
    }
}

void func_800AE0B0(SnoboObject* obj);
void func_800AE138(SnoboObject* obj);

void func_800AE024(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1C4C(3, 0xF0, 0);
            obj->unk38 = func_800AE0B0;
        } else {
            obj->unk38 = func_800B43C8;
        }
    }
    if ((s32)obj->unk3C == 2) {
        func_800AE138(obj);
    }
}

void func_800AE0B0(SnoboObject* obj) {
    obj->unk1E = -rsin(rsin(obj->unk84 << 5) >> 4) >> 3;
    obj->unk24 = 0;
    if (obj->unk84++ >= 0x79 && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

void func_800AE138(SnoboObject* obj) {
    obj->unk22 = rsin(rsin(obj->unk86++ << 5) >> 4) >> 3;
    obj->unk24 = 0;
}

extern SnoboObjectInit D_800DFB28;

void func_800AE18C(s16 id, SnoboSpawnShort* spawn) {
    SnoboObject* obj;
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFB28.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFB28.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFB28.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFB28.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(2, id, &D_800DFB28);
        obj->unk8A = -1;
        obj->unk84 = (spawn->unk0 & 0x800) == 0;
    }
}

void func_800AE3A4(SnoboObject* obj);

void func_800AE324(SnoboObject* obj) {
    s32 speed;

    if (obj->unk30 - D_800DDE64.unk24.vz <= 0x700000) {
        speed = D_800DDE64.unk34.vz >> 1;
        if (speed < 0x8000) {
            speed = 0x8000;
        }
        obj->unk74 = speed;
        if (obj->unk84 != 0) {
            speed = -speed;
        }
        obj->unk14 = 0x40;
        obj->unk6C = speed;
        obj->unk8A = 0;
        obj->unk38 = func_800AE3A4;
    }
}

void func_800AE534(SnoboObject* obj);
void func_800AE9D8(SnoboObject* obj);

void func_800AE3A4(SnoboObject* obj) {
    s32 x;

    if (obj->unk1 != 0) {
        func_800AE534(obj);
        return;
    }
    x = (D_800DDE64.unk24.vz - obj->unk30) >> 12;
    if (x > 0x200) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk2C = SNOBO_SLOPE(obj->unk30);
    x = (u32)obj->unk28 >> 12;
    if (obj->unk84 != 0) {
        if (x < 0xF0364) {
            obj->unk24 = 0;
            obj->unk70 = -0x10000;
            obj->unk20 += 0x80;
            if (x < 0xEFDE6) {
                obj->unk38 = func_800AE9D8;
                obj->unk4 = 0xD3;
                obj->unk6 = 0xD4;
            }
        }
    } else {
        if (x > 0xF0364) {
            obj->unk24 = 0;
            obj->unk70 = -0x10000;
            obj->unk20 -= 0x80;
            if (x > 0xF08E5) {
                obj->unk38 = func_800AE9D8;
                obj->unk4 = 0xD3;
                obj->unk6 = 0xD4;
            }
        }
    }
}

void func_800AE5B0(SnoboObject* obj);

void func_800AE534(SnoboObject* obj) {
    obj->unk14 = 0;
    obj->unk6C = obj->unk7C * 3 / 4;
    obj->unk70 = -0x20000;
    obj->unk74 = obj->unk80 * 3 / 4;
    obj->unk38 = func_800AE5B0;
    func_800A1C4C(3, 0x135, 0);
}

extern SnoboObjectInit D_800DFB70;

void func_800AE8A8(SnoboObject* obj);

// An object in the air. When it lands it bounces on at half speed and leaves
// a second object where it came down.
void func_800AE5B0(SnoboObject* obj) {
    s32 ground;
    s32 y;
    s32 dz;

    if ((D_800DDE64.unk24.vz - obj->unk30) >> 12 > 0x200) {
        obj->unk0 = 0;
        return;
    }
    obj->unk4 = 0xD3;
    obj->unk6 = 0xD4;
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    ground = SNOBO_SLOPE(obj->unk30);
    obj->unk70 += 0x1000;
    y = obj->unk70 + obj->unk2C;
    if (obj->unk70 > 0 && ground - 0x40000 < y) {
        y = ground;
        obj->unk4 = 0xE2;
        obj->unk20 = 0x200;
        obj->unk38 = func_800AE8A8;
        obj->unk70 = -0x20000;
        obj->unk6 = 0;
        obj->unk84 = 0;
        obj->unk6C >>= 1;
        obj->unk74 >>= 1;
        D_800DFB70.unk24.vx = obj->unk28;
        D_800DFB70.unk24.vy = y;
        D_800DFB70.unk24.vz = obj->unk30;
        SnoboSpawnObject(1, ((obj->unk30 >> 12) - 45122) / 1483 + 0x8E, &D_800DFB70);
        dz = obj->unk30 - D_800DDE64.unk24.vz;
        if (dz >> 12 > 0 && dz >> 12 < 0x1000) {
            func_800A1C4C(4, 0x1AB, 0x7F - (dz >> 17));
        }
    }
    obj->unk2C = y;
    if (obj->unk86++ < 0x40) {
        obj->unk24 = 0;
        obj->unk1E -= 0x20;
    }
}

void func_800AE8A8(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk24 = 0;
    obj->unk28 += obj->unk6C;
    obj->unk70 += 0x1000;
    obj->unk2C = obj->unk70 + obj->unk2C;
    obj->unk30 += obj->unk74;
    obj->unk1E -= 0x200;
}

extern s16 D_800DFBB8[];

void func_800AE944(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1C4C(3, 0x135, 0);
        }
        obj->unk84 = 0;
        obj->unk38 = func_800B43C8;
    }
    obj->unk4 = D_800DFBB8[(obj->unk84++ >> 2) & 3];
}

void func_800AE9D8(SnoboObject* obj) {
    s32 ground;
    s32 y;

    if ((D_800DDE64.unk24.vz - obj->unk30) >> 12 > 0x200) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    ground = SNOBO_SLOPE(obj->unk30);
    obj->unk70 += 0x1000;
    y = obj->unk70 + obj->unk2C;
    if (obj->unk70 > 0 && ground - 0x40000 < y) {
        obj->unk0 = 0;
        return;
    }
    obj->unk2C = y;
    obj->unk24 = 0;
    obj->unk1E -= 0x40;
}

extern SnoboObjectInit D_800DFBC0;

void func_800AEAD0(s16 id, SnoboSpawnWide* spawn) {
    SnoboObject* obj;
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFBC0.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFBC0.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFBC0.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFBC0.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(2, id, &D_800DFBC0);
        obj->unk84 = spawn->unk8;
        obj->unk3C = (SnoboObject*)((spawn->unkA << 12) + obj->unk30);
        obj->unk8A = -1;
    }
}

void func_800AECBC(SnoboObject* obj);

void func_800AEC70(SnoboObject* obj) {
    if (obj->unk30 - D_800DDE64.unk24.vz <= 0x200000) {
        obj->unk8A = 0;
        obj->unk74 = D_800DDE64.unk34.vz;
        obj->unk14 = 0x40;
        obj->unk38 = func_800AECBC;
    }
}

void func_800AEEAC(SnoboObject* obj);

void func_800AECBC(SnoboObject* obj) {
    s32 playerZ;
    s32 oldSpeed;
    s32 speed;
    s32 dist;
    s32 objZ;
    s32 z;

    if (obj->unk1 != 0) {
        obj->unk14 = 0;
        obj->unk6C = obj->unk7C * 3 / 4;
        obj->unk70 = -0x20000;
        obj->unk74 = obj->unk80 * 3 / 4;
        obj->unk38 = func_800AE5B0;
        func_800A1C4C(3, 0x135, 0);
        return;
    }
    playerZ = D_800DDE64.unk24.vz;
    oldSpeed = obj->unk74;
    if (playerZ < obj->unk30) {
        z = oldSpeed - 0x400;
    } else {
        z = oldSpeed + 0x800;
    }
    if (z < 0x4000) {
        z = 0x4000;
    }
    speed = z;
    obj->unk74 = speed;
    objZ = obj->unk30;
    z = objZ + speed;
    dist = playerZ - z;
    if (D_800DDE64.unk14 > 0x200) {
        if (dist > 0x80000) {
            z = playerZ - 0x80000;
            if (speed < D_800DDE64.unk34.vz) {
                obj->unk74 = D_800DDE64.unk34.vz;
            }
        } else if (dist < -0x1000000) {
            z = playerZ + 0x1000000;
        }
    }
    obj->unk30 = z;
    obj->unk2C = SNOBO_SLOPE(z);
    obj->unk84 += 0x10;
    obj->unk28 = (rcos(obj->unk84) << 4) + obj->unk28;
    if ((s32)obj->unk3C < z) {
        obj->unk86 = 0;
        obj->unk38 = func_800AEEAC;
    }
}

void func_800AEEAC(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        obj->unk14 = 0;
        obj->unk6C = obj->unk7C * 3 / 4;
        obj->unk70 = -0x20000;
        obj->unk74 = obj->unk80 * 3 / 4;
        obj->unk38 = func_800AE5B0;
        func_800A1C4C(3, 0x135, 0);
        return;
    }
    obj->unk84 += 0x10;
    obj->unk28 = (rcos(obj->unk84) << 3) + obj->unk28;
    obj->unk24 = 0;
    obj->unk30 += obj->unk74;
    obj->unk2C = SNOBO_SLOPE(obj->unk30);
    obj->unk88 += 8;
    obj->unk20 = obj->unk88 + obj->unk20;
    if (obj->unk86++ >= 0x1F) {
        obj->unk70 = -0x20000;
        obj->unk14 = 0;
        obj->unk38 = func_800AE5B0;
    }
}

extern SnoboObjectInit D_800DFC08;

void func_800AF040(s16 id, SnoboSpawnShort* spawn) {
    SnoboObject* obj;
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFC08.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFC08.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFC08.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFC08.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(2, id, &D_800DFC08);
        obj->unk8A = -1;
        obj->unk84 = (spawn->unk0 & 0x800) == 0;
    }
}

void func_800AF258(SnoboObject* obj);

void func_800AF1D8(SnoboObject* obj) {
    s32 speed;

    if (obj->unk30 - D_800DDE64.unk24.vz <= 0x700000) {
        speed = D_800DDE64.unk34.vz >> 1;
        if (speed < 0x8000) {
            speed = 0x8000;
        }
        obj->unk74 = speed;
        if (obj->unk84 != 0) {
            speed = -speed;
        }
        obj->unk14 = 0x40;
        obj->unk6C = speed;
        obj->unk8A = 0;
        obj->unk38 = func_800AF258;
    }
}

void func_800AF3D8(SnoboObject* obj);

void func_800AF258(SnoboObject* obj) {
    s32 x;

    if (obj->unk1 != 0) {
        func_800AF3D8(obj);
        return;
    }
    x = (D_800DDE64.unk24.vz - obj->unk30) >> 12;
    if (x > 0x200) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk2C = SNOBO_SLOPE(obj->unk30);
    x = (u32)obj->unk28 >> 12;
    if (obj->unk84 != 0) {
        if (x < 0xF0364) {
            obj->unk24 = 0;
            obj->unk70 = -0x10000;
            obj->unk20 += 0x80;
            if (x < 0xEFDE6) {
                obj->unk38 = func_800AE9D8;
            }
        }
    } else {
        if (x > 0xF0364) {
            obj->unk24 = 0;
            obj->unk70 = -0x10000;
            obj->unk20 -= 0x80;
            if (x > 0xF08E5) {
                obj->unk38 = func_800AE9D8;
            }
        }
    }
}

extern SnoboObjectInit D_800DFC50;

void func_800AF5EC(SnoboObject* obj);

void func_800AF3D8(SnoboObject* obj) {
    SnoboObject* other;

    D_800DFC50.unk24.vx = obj->unk28;
    D_800DFC50.unk24.vy = obj->unk2C;
    D_800DFC50.unk24.vz = obj->unk30;
    D_800DFC50.unk1A = obj->unk1E;
    D_800DFC50.unk1C = obj->unk20;
    other = SnoboSpawnObject(1, D_80106A30, &D_800DFC50);
    other->unk6C = obj->unk6C * 4 / 5;
    other->unk70 = -0x22000;
    other->unk74 = obj->unk74 * 4 / 5;
    obj->unk1 = 0;
    obj->unk6C = obj->unk7C * 3 / 4;
    obj->unk70 = -0x20000;
    obj->unk74 = obj->unk80 * 3 / 4;
    obj->unk4 = 0xC9;
    obj->unk6 = 0xD0;
    obj->unk14 = 0;
    obj->unk38 = func_800AF5EC;
    func_800A1C4C(3, 0x135, 0);
}

void func_800AF5EC(SnoboObject* obj) {
    s32 ground;
    s32 y;
    s32 dz;

    if ((D_800DDE64.unk24.vz - obj->unk30) >> 12 > 0x200) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    ground = SNOBO_SLOPE(obj->unk30);
    obj->unk70 += 0x1000;
    y = obj->unk70 + obj->unk2C;
    if (obj->unk70 > 0 && ground - 0x40000 < y) {
        obj->unk0 = 1;
        obj->unk4 = 0xD5;
        obj->unk6 = 0;
        obj->unk14 = 0x40;
        obj->unk2C = ground;
        obj->unk1E = -0xAA;
        obj->unk20 = 0;
        obj->unk24 = 0;
        obj->unk16 = obj->unk18 = 0x40;
        obj->unk38 = func_800AE944;
        obj->unk1C = obj->unk1D = 0xA;
        obj->unk2 = ((obj->unk30 >> 12) - 45122) / 1483 + 0x8E;
        dz = obj->unk30 - D_800DDE64.unk24.vz;
        if (dz >> 12 > 0 && dz >> 12 < 0x1000) {
            func_800A1C4C(4, 0x1AB, 0x7F - (dz >> 17));
        }
        return;
    }
    obj->unk2C = y;
    if (obj->unk86++ < 0x40) {
        obj->unk24 = 0;
        obj->unk1E -= 0x20;
    }
}

void func_800AF7D4(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
    obj->unk24 = 0;
    obj->unk28 += obj->unk6C;
    obj->unk70 += 0x1000;
    obj->unk2C = obj->unk70 + obj->unk2C;
    obj->unk30 += obj->unk74;
    obj->unk1E -= 0x200;
}

extern SnoboObjectInit D_800DFC98;

void func_800AF868(s16 id, SnoboSpawnWide* spawn) {
    SnoboObject* obj;
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFC98.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFC98.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFC98.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFC98.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(2, id, &D_800DFC98);
        obj->unk84 = spawn->unk8;
        obj->unk3C = (SnoboObject*)((spawn->unkA << 12) + obj->unk30);
        obj->unk8A = -1;
    }
}

void func_800AFA54(SnoboObject* obj);

void func_800AFA08(SnoboObject* obj) {
    if (obj->unk30 - D_800DDE64.unk24.vz <= 0x200000) {
        obj->unk8A = 0;
        obj->unk74 = D_800DDE64.unk34.vz;
        obj->unk14 = 0x40;
        obj->unk38 = func_800AFA54;
    }
}

void func_800AFBE8(SnoboObject* obj);

void func_800AFA54(SnoboObject* obj) {
    s32 playerZ;
    s32 oldSpeed;
    s32 speed;
    s32 dist;
    s32 objZ;
    s32 z;

    if (obj->unk1 != 0) {
        func_800AF3D8(obj);
        return;
    }
    playerZ = D_800DDE64.unk24.vz;
    oldSpeed = obj->unk74;
    if (playerZ < obj->unk30) {
        z = oldSpeed - 0x400;
    } else {
        z = oldSpeed + 0x800;
    }
    if (z < 0x4000) {
        z = 0x4000;
    }
    speed = z;
    obj->unk74 = speed;
    objZ = obj->unk30;
    z = objZ + speed;
    dist = playerZ - z;
    if (D_800DDE64.unk14 > 0x200) {
        if (dist > 0x80000) {
            z = playerZ - 0x80000;
            if (speed < D_800DDE64.unk34.vz) {
                obj->unk74 = D_800DDE64.unk34.vz;
            }
        } else if (dist < -0x1000000) {
            z = playerZ + 0x1000000;
        }
    }
    obj->unk30 = z;
    obj->unk2C = SNOBO_SLOPE(z);
    obj->unk84 += 0x20;
    obj->unk28 = (rcos(obj->unk84) << 5) + obj->unk28;
    if ((s32)obj->unk3C < z) {
        obj->unk86 = 0;
        obj->unk38 = func_800AFBE8;
    }
}

void func_800AFBE8(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        obj->unk14 = 0;
        obj->unk6C = obj->unk7C * 3 / 4;
        obj->unk70 = -0x20000;
        obj->unk74 = obj->unk80 * 3 / 4;
        obj->unk38 = func_800AE5B0;
        func_800A1C4C(3, 0x135, 0);
        return;
    }
    obj->unk84 += 0x10;
    obj->unk28 = (rcos(obj->unk84) << 3) + obj->unk28;
    obj->unk24 = 0;
    obj->unk30 += obj->unk74;
    obj->unk2C = SNOBO_SLOPE(obj->unk30);
    obj->unk88 += 8;
    obj->unk20 = obj->unk88 + obj->unk20;
    if (obj->unk86++ >= 0x1F) {
        obj->unk70 = -0x20000;
        obj->unk14 = 0;
        obj->unk38 = func_800AF5EC;
    }
}

extern SnoboObjectInit D_800DFCE0;

void func_800AFD7C(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    D_800DFCE0.unk38 = spawn->unk8;
    if (D_801053A4 == 0) {
        D_800DFCE0.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFCE0.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFCE0.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFCE0.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800DFCE0);
    }
}

void func_800B01EC(SnoboObject* obj);
void func_800B027C(SnoboObject* obj);
void func_800B0BA8(SnoboObject* obj);
void func_800B0CF0(SnoboObject* obj, s32 arg1);

// When the player hits it, the object breaks into three pieces that fly
// apart, and its kind picks what comes out.
void func_800AFEFC(SnoboObject* obj) {
    SnoboObject* piece;

    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1C4C(3, 0xF0, 0);
            obj->unk6C = -0x1260;
            obj->unk74 = -0x1A40;
            obj->unk70 = -0x24000;
            obj->unk14 = 0;
            obj->unk38 = func_800B01EC;
            obj->unk4++;
            piece = SnoboFindFreeObject();
            if (piece != NULL) {
                *piece = *obj;
                piece->unk6C = -obj->unk74;
                obj->unk70 = -0x24800;
                piece->unk74 = obj->unk6C;
                piece->unk4 = obj->unk4 + 1;
                piece = SnoboFindFreeObject();
                if (piece != NULL) {
                    *piece = *obj;
                    piece->unk6C = obj->unk74;
                    obj->unk70 = -0x23800;
                    piece->unk74 = -obj->unk6C;
                    piece->unk4 = obj->unk4 + 2;
                    switch ((s32)obj->unk3C) {
                    case 1:
                        func_800B027C(obj);
                        break;
                    case 2:
                        func_800B0BA8(obj);
                        break;
                    case 3:
                        func_800B0CF0(obj, 0);
                        break;
                    case 4:
                        func_800B0CF0(obj, 1);
                        break;
                    }
                }
            }
        } else {
            obj->unk38 = func_800B43C8;
        }
    }
}

void func_800B01EC(SnoboObject* obj) {
    if (obj->unk84++ >= 0x29 && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk2C += obj->unk70;
    obj->unk30 += obj->unk74;
    obj->unk70 += 0x1000;
}

extern SnoboObjectInit D_800DFD28;

void func_800B0748(SnoboObject* obj);
void func_800B0788(SnoboObject* obj);

void func_800B027C(SnoboObject* obj) {
    SnoboObject* parent;
    SnoboObject* piece;

    D_800DFD28.unk0 = 0xD8;
    D_800DFD28.unk2 = 0xD9;
    D_800DFD28.unk24.vx = obj->unk28;
    D_800DFD28.unk24.vy = obj->unk2C;
    D_800DFD28.unk24.vz = obj->unk30;
    D_800DFD28.unk24.pad = D_800DFD28.unk24.vy + 0x600000;
    D_800DFD28.unk34 = func_800B0788;
    parent = SnoboSpawnObject(1, obj->unk2, &D_800DFD28);

    D_800DFD28.unk0 = 0;
    D_800DFD28.unk2 = 0;
    D_800DFD28.unk34 = func_800B0748;
    parent->unk3C = SnoboSpawnObject(1, obj->unk2, &D_800DFD28);

    D_800DFD28.unk0 = 0xDC;
    D_800DFD28.unk2 = 0;
    D_800DFD28.unk24.vx = obj->unk28;
    D_800DFD28.unk24.vy = obj->unk2C - 0x22000;
    D_800DFD28.unk24.vz = obj->unk30 - 0x80000;
    D_800DFD28.unk34 = NULL;
    piece = SnoboSpawnObject(1, obj->unk2, &D_800DFD28);
    parent->unk40 = piece;
    piece->unk70 = -0x18000;

    D_800DFD28.unk0 = 0xDD;
    D_800DFD28.unk2 = 0;
    D_800DFD28.unk34 = NULL;
    piece = SnoboSpawnObject(1, obj->unk2, &D_800DFD28);
    parent->unk44 = piece;
    piece->unk70 = -0x1E000;
}

void func_800B0748(SnoboObject* obj) {
    s32 timer = obj->unk84++;

    if (timer >= 0x3D) {
        if (timer & 4) {
            obj->unk4 = 0xDE;
        } else {
            obj->unk4 = 0;
        }
    }
}

void func_800B0888(SnoboObject* obj);
void func_800B09B8(SnoboObject* obj);
void func_800B0AE4(SnoboObject* obj);

void func_800B0788(SnoboObject* obj) {
    SnoboObject* other;

    if (obj->unk84++ >= 0x79) {
        obj->unk4 = 0xDA;
        obj->unk6 = 0xDB;
        obj->unk38 = func_800B0888;
        other = obj->unk40;
        obj->unk84 = 0;
        obj->unk14 = 0x40;
        obj->unk16 = 0x80;
        other->unk38 = func_800B09B8;
        other->unk14 = 0xC0;
        other->unk16 = 0x40;
        other->unk1A = other->unk1B = other->unk1C = other->unk1D = 0xC;
        other->unk6C = (D_800DDE64.unk24.vx - other->unk28) >> 4;
        other->unk74 = (D_800DDE64.unk24.vz - other->unk30) >> 4;
        other = obj->unk44;
        other->unk38 = func_800B0AE4;
        other->unk6C = (0x10 - (rand() & 0x1F)) << 11;
    }
}

void func_800B0960(SnoboObject* obj);

void func_800B0888(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk70 = -0x20000;
            obj->unk4 = 0xCA;
            obj->unk6 = 0xD0;
            obj->unk1 = 0;
            obj->unk14 = 0;
            obj->unk6C = obj->unk7C;
            obj->unk74 = obj->unk80;
            obj->unk3C->unk0 = 0;
            obj->unk38 = func_800AF5EC;
            func_800A1C4C(3, 0x135, 0);
        } else {
            obj->unk84 = 0;
            obj->unk38 = func_800B0960;
        }
    } else if (++obj->unk84 == 0x3D) {
        obj->unk4 = 0xD8;
        obj->unk6 = 0xD9;
    }
}

void func_800B0960(SnoboObject* obj) {
    SnoboObject* other;

    if (obj->unk84++ >= 0x3D) {
        other = obj->unk3C;
        if (obj->unk8A++ >= 0x1F) {
            obj->unk0 = 0;
            other->unk0 = 0;
        } else {
            other->unk8A = obj->unk8A;
        }
    }
}

void func_800B09B8(SnoboObject* obj) {
    s32 ground;
    s32 y;

    obj->unk30 += obj->unk74;
    obj->unk28 += obj->unk6C;
    obj->unk70 += 0x1000;
    y = obj->unk70 + obj->unk2C;
    ground = SNOBO_SLOPE(obj->unk30);
    if (ground < y) {
        y = ground;
        obj->unk14 = 0;
        obj->unk38 = func_800B43C8;
    }
    obj->unk2C = y;
    if (obj->unk86++ < 0x15) {
        obj->unk24 = 0;
        obj->unk1E += 0x60;
    }
    if (obj->unk1 != 0) {
        obj->unk14 = 0;
        obj->unk1 = 0;
        func_800A1C4C(3, 0xF0, 0);
    }
}

void func_800B0AE4(SnoboObject* obj) {
    s32 ground;
    s32 y;

    obj->unk30 -= 0x4000;
    obj->unk28 += obj->unk6C;
    obj->unk70 += 0x1000;
    y = obj->unk70 + obj->unk2C;
    ground = SNOBO_SLOPE(obj->unk30) + 0x20;
    if (ground < y) {
        y = ground;
        obj->unk38 = func_800B43C8;
    }
    obj->unk2C = y;
}

extern SnoboObjectInit D_800DFD70;

void func_800B0BA8(SnoboObject* obj) {
    SnoboObject* slot;

    D_800DFD70.unk24 = *(VECTOR*)&obj->unk28;
    slot = SnoboSpawnObject(1, D_80106A30, &D_800DFD70);
    *(VECTOR*)&slot->unk6C = *(VECTOR*)&obj->unk6C;
}

extern SnoboObjectInit D_800DFDB8;

void func_800B0CF0(SnoboObject* obj, s32 arg1) {
    SnoboObject* slot;

    D_800DFDB8.unk38 = arg1 != 0 ? 0x20 : -0x20;
    D_800DFDB8.unk24 = *(VECTOR*)&obj->unk28;
    slot = SnoboSpawnObject(1, D_80106A30, &D_800DFDB8);
    *(VECTOR*)&slot->unk6C = *(VECTOR*)&obj->unk6C;
}

void func_800B0FE4(SnoboObject* obj, SnoboScratch* work);

void func_800B0E54(SnoboObject* obj) {
    s32 ground;
    s32 y;

    if ((D_800DDE64.unk24.vz - obj->unk30) >> 12 > 0x200) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    ground = SNOBO_SLOPE(obj->unk30);
    obj->unk70 += 0x1000;
    y = obj->unk70 + obj->unk2C;
    if (obj->unk70 > 0 && ground - 0x40000 < y) {
        obj->unk0 = 1;
        obj->unk4 = 0xDB;
        obj->unk6 = 0xDA;
        obj->unk16 = obj->unk18 = obj->unk14 = 0x40;
        obj->unk1C = obj->unk1D = 0xA;
        obj->unk2C = ground;
        obj->unk1E = 0;
        obj->unk20 = 0;
        obj->unk24 = 0;
        obj->unk84 = obj->unk86 = 0;
        obj->unk38 = (void (*)(SnoboObject*))func_800B0FE4;
        func_800A1C4C(3, 0x38, 0);
        return;
    }
    obj->unk2C = y;
    if (obj->unk86++ < 0x40) {
        obj->unk24 = 0;
        obj->unk1E -= 0x40;
    }
}

s16 func_800B1588(s32 arg0);

// An object that turns on the spot, then walks 0xC00 along its heading each
// frame until it leaves the course on either side.
void func_800B0FE4(SnoboObject* obj, SnoboScratch* work) {
    SnoboSinCos* entry;
    s32 angle;
    u16 sin;
    u16 cos;
    s32 inRange;
    s32 ground;

    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk70 = -0x20000;
            obj->unk4 = 0xCA;
            obj->unk6 = 0xD0;
            obj->unk1 = 0;
            obj->unk14 = 0;
            obj->unk6C = obj->unk7C;
            obj->unk74 = obj->unk80;
            obj->unk38 = func_800AF5EC;
            func_800A1C4C(3, 0x135, 0);
        } else {
            obj->unk84 = 0;
            obj->unk38 = func_800B43C8;
        }
        return;
    }
    if (obj->unk86 != 0) {
        if (obj->unk1E != 0x400) {
            obj->unk1E += 0x80;
            obj->unk24 = 0;
        }
        return;
    }
    if (obj->unk84++ < 0xF) {
        return;
    }
    obj->unk24 = 0;
    angle = (s16)(obj->unk20 + (s32)obj->unk3C);
    entry = &LIBGTE_CSTBL_rcossin_tbl[angle & 0xFFF];
    obj->unk20 = angle;
    sin = entry->sin;
    cos = entry->cos;
    work->unk44.m[1][1] = 0x1000;
    work->unk44.m[0][1] = 0;
    work->unk44.m[1][0] = 0;
    work->unk44.m[1][2] = 0;
    work->unk44.m[2][1] = 0;
    work->unk3A4.vx = 0;
    work->unk3A4.vz = -0xC00;
    work->unk44.m[0][2] = sin;
    work->unk44.m[0][0] = cos;
    work->unk44.m[2][0] = -sin;
    work->unk44.m[2][2] = cos;
    ApplyMatrix(&work->unk44, &work->unk3A4, (VECTOR*)work->unk44.t);
    obj->unk28 += work->unk44.t[0] << 4;
    obj->unk30 += work->unk44.t[2] << 4;
    ground = SNOBO_SLOPE(obj->unk30);
    angle = obj->unk28;
    angle = (u32)angle >> 12;
    inRange = ((u32)angle >= 0xEFDA0 && (u32)angle <= 0xF0900);
    obj->unk2C = ground;
    if (!inRange) {
        obj->unk86 = 1;
        obj->unk4 = 0xE3;
        obj->unk6 = 0xE4;
    }
    obj->unk4 = 0xC9;
    obj->unk6 = func_800B1588((s16)(obj->unk84 >> 1));
}

extern SnoboObjectInit D_800DFE00;
extern SnoboObjectInit D_800DFE48;

// Spawns a large or a small object and a second one above it, and joins the
// two.
void func_800B1248(s16 id, SnoboSpawnFull* spawn) {
    SnoboPoint* point;
    SnoboObject* obj;
    SnoboObject* other;

    if (D_801053A4 == 0) {
        if (spawn->unkE != 0) {
            D_800DFE00.unk0 = 0xE8;
            D_800DFE00.unk10 = 0xA0;
            D_800DFE00.unk12 = 0x100;
            D_800DFE00.unk14 = 0xE0;
        } else {
            D_800DFE00.unk0 = 0xE9;
            D_800DFE00.unk10 = 0x60;
            D_800DFE00.unk12 = 0xC0;
            D_800DFE00.unk14 = 0xA0;
        }
        D_800DFE00.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFE00.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFE00.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFE00.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(1, id, &D_800DFE00);
        obj->unk2C += spawn->unkE != 0 ? -0x80000 : -0x40000;
        D_800DFE48.unk24.vy = spawn->unkE != 0 ? obj->unk2C - 0x80000 : obj->unk2C - 0x40000;
        D_800DFE48.unk1C = spawn->unk0;
        other = SnoboSpawnObject(1, id, &D_800DFE48);
        obj->unk3C = other;
        obj->unk40 = (SnoboObject*)spawn->unkA;
        obj->unk44 = (SnoboObject*)spawn->unkC;
        obj->unk86 = spawn->unk8;
    }
}

extern s16 D_800DFE90[];

s16 func_800B1588(s32 arg0) { return D_800DFE90[arg0 % 6]; }

void func_800B192C(SnoboObject* obj);

void func_800B15C8(SnoboObject* obj, SnoboScratch* work) {
    SnoboObject* other = obj->unk3C;
    s32 shift;
    s32 frame;

    if (obj->unk84 != 0) {
        if (obj->unk86++ >= 0x3D) {
            obj->unk8A++;
            other->unk8A++;
            if (obj->unk8A >= 0x1F) {
                obj->unk0 = 0;
                other->unk0 = 0;
                return;
            }
        }
    } else if (obj->unk1 != 0) {
        D_80105374 = obj->unk2;
        if (obj->unk1 & 2) {
            u16 sin;
            u16 cos;

            obj->unk14 = 0;
            work->unk3A4.vx = obj->unk7C >> 12;
            work->unk3A4.vz = obj->unk80 >> 12;
            sin = LIBGTE_CSTBL_rcossin_tbl[0x100].sin;
            cos = LIBGTE_CSTBL_rcossin_tbl[0x100].cos;
            work->unk44.m[0][1] = 0;
            work->unk44.m[0][2] = sin;
            work->unk44.m[1][0] = 0;
            work->unk44.m[1][1] = 0x1000;
            work->unk44.m[1][2] = 0;
            work->unk44.m[2][0] = -sin;
            work->unk44.m[0][0] = cos;
            work->unk44.m[2][1] = 0;
            work->unk44.m[2][2] = cos;
            ApplyMatrix(&work->unk44, &work->unk3A4, (VECTOR*)work->unk44.t);
            obj->unk6C = work->unk44.t[0] << 12;
            obj->unk70 = -0x28000;
            obj->unk74 = work->unk44.t[2] << 12;
            obj->unk38 = func_800B192C;
            sin = LIBGTE_CSTBL_rcossin_tbl[0xF00].sin;
            cos = LIBGTE_CSTBL_rcossin_tbl[0xF00].cos;
            work->unk44.m[0][1] = 0;
            work->unk44.m[0][2] = sin;
            work->unk44.m[1][0] = 0;
            work->unk44.m[1][1] = 0x1000;
            work->unk44.m[1][2] = 0;
            work->unk44.m[2][0] = -sin;
            work->unk44.m[0][0] = cos;
            work->unk44.m[2][1] = 0;
            work->unk44.m[2][2] = cos;
            ApplyMatrix(&work->unk44, &work->unk3A4, (VECTOR*)work->unk44.t);
            other->unk6C = work->unk44.t[0] << 12;
            other->unk70 = -0x28000;
            other->unk74 = work->unk44.t[2] << 12;
            other->unk4 = 0xCA;
            other->unk38 = func_800B192C;
            other->unk6 = 0xD0;
            func_800A1C4C(3, 0x135, 0);
        } else {
            obj->unk84 = 1;
        }
    }
    work->unk3A4.vx = 0;
    work->unk3A4.vy = 0;
    shift = (s32)obj->unk40;
    work->unk3A4.vz = rcos(obj->unk86++ << shift);
    obj->unk22 = rsin(obj->unk86 << shift);
    obj->unk24 = 0;
    {
        SnoboSinCos* entry = &LIBGTE_CSTBL_rcossin_tbl[((u16)obj->unk20 + 0x400) & 0xFFF];
        u16 sin = entry->sin;
        u16 cos = entry->cos;

        work->unk44.m[0][0] = cos;
        work->unk44.m[0][1] = 0;
        work->unk44.m[0][2] = sin;
        work->unk44.m[1][0] = 0;
        work->unk44.m[1][1] = 0x1000;
        work->unk44.m[1][2] = 0;
        work->unk44.m[2][0] = -sin;
        work->unk44.m[2][1] = 0;
        work->unk44.m[2][2] = cos;
        ApplyMatrixSV(&work->unk44, &work->unk3A4, &work->unk3A4);
    }
    shift = (s32)obj->unk44;
    other->unk28 = obj->unk28 = (work->unk3A4.vx << shift) + obj->unk28;
    other->unk30 = obj->unk30 = (work->unk3A4.vz << shift) + obj->unk30;
    frame = (s16)(other->unk86++ >> 2);
    other->unk6 = D_800DFE90[frame % 6];
}

void func_800B192C(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk24 = 0;
    obj->unk2 = D_80106A30;
    obj->unk28 += obj->unk6C;
    obj->unk70 += 0x1000;
    obj->unk2C = obj->unk70 + obj->unk2C;
    obj->unk30 += obj->unk74;
    obj->unk1E += 0x80;
}

extern SnoboObjectInit D_800DFE9C;

void func_800B19D4(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFE9C.unk0 = spawn->unk8 + 0xE6;
        D_800DFE9C.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFE9C.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFE9C.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFE9C.unk24.vz = (spawn->unk6 + point->vz) << 12;
        D_800DFE9C.unk24.pad = D_800DFE9C.unk24.vy;
        SnoboSpawnObject(1, id, &D_800DFE9C);
    }
}

void func_800B1BEC(SnoboObject* obj);
void func_800B1C7C(SnoboObject* obj);

void func_800B1B60(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            func_800B1C7C(obj);
            return;
        }
        obj->unk38 = func_800B43C8;
    }
    if (obj->unk84++ >= 0x10) {
        obj->unk70 = -0x10000;
        obj->unk38 = func_800B1BEC;
    }
}

void func_800B1BEC(SnoboObject* obj) {
    if (obj->unk1 & 2) {
        func_800B1C7C(obj);
        return;
    }
    obj->unk70 += 0x1000;
    obj->unk2C = obj->unk70 + obj->unk2C;
    if (obj->unk34 < obj->unk2C) {
        obj->unk6 = 0xE5;
        obj->unk84 = 0;
        obj->unk38 = func_800B1B60;
        obj->unk2C = obj->unk34;
    } else {
        obj->unk6 = 0xD0;
    }
}

void func_800B1CD8(SnoboObject* obj);

void func_800B1C7C(SnoboObject* obj) {
    obj->unk0 = 2;
    obj->unk70 = -0x20000;
    obj->unk84 = 0;
    obj->unk14 = 0;
    obj->unk38 = func_800B1CD8;
    obj->unk6C = obj->unk7C;
    obj->unk74 = obj->unk80;
    func_800A1C4C(3, 0x135, 0);
}

void func_800B1CD8(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk24 = 0;
    obj->unk28 += obj->unk6C;
    obj->unk70 += 0x1000;
    obj->unk2C = obj->unk70 + obj->unk2C;
    obj->unk30 += obj->unk74;
    obj->unk1E += 0x80;
}

extern SnoboObjectInit D_800DFEE4;

void func_800B1D74(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (spawn->unk8 == 4 || D_801053A4 == 0) {
        D_800DFEE4.unk38 = spawn->unk8;
        D_800DFEE4.unkC = (((spawn->unk8 + 0x1F0) << 6) & 0xFFFF) | 0x02000000;
        D_800DFEE4.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFEE4.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFEE4.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFEE4.unk24.vz = (spawn->unk6 + point->vz) << 12;
        D_800DFEE4.unk24.vy -= 0xC0000;
        SnoboSpawnObject(1, id, &D_800DFEE4);
    }
}

extern u16 D_800DFF2C[];

void func_800B2084(SnoboObject* obj);

// func_800B2110 and func_800B2260 take the id of a course point, and this
// function calls them with no argument. So the PS1 build has no prototype
// in scope here.
// On the PS1 their a0 still holds what AkaoExec put there for
// AkaoGetCommandQueue: its stack pointer plus 16. The startup code sets the
// stack to 0x80200000, and the frames from main through func_800A0910 (the
// play frame function), func_800A32C8, func_800B3BEC, this function,
// func_800A1C4C and AkaoExec take 328 bytes, so a0 is 0x801FFEC8 and the id
// is its low half. After the finish line func_800A1718 or func_800A1874
// runs the update one frame deeper, and a0 is 0x801FFEB8 there. The id goes
// to unk2 of a state 2 object, and no code reads unk2 of a state 2 object.
// The native build passes the id of the play frame.
#ifdef PLATFORM_PSYZ
#define SNOBO_POINT_LEFT_IN_A0 ((s16)0xFEC8)
void func_800B2110(s16 id);
void func_800B2260(s16 id);
#endif

void func_800B1F34(SnoboObject* obj) {
    s16 timer;

    if (obj->unk1 != 0) {
        obj->unk0 = 0;
        func_800A1C4C(3, 0xF9, 0);
        switch ((s32)obj->unk3C) {
        case 3:
#ifdef PLATFORM_PSYZ
            func_800B2110(SNOBO_POINT_LEFT_IN_A0);
#else
            func_800B2110();
#endif
            D_801053A4 = 1;
            break;
        case 4:
#ifdef PLATFORM_PSYZ
            func_800B2260(SNOBO_POINT_LEFT_IN_A0);
#else
            func_800B2260();
#endif
            D_80105388 = 1;
            break;
        default:
            D_801069BC += D_800DFF2C[(s32)obj->unk3C];
            break;
        }
        return;
    }
    timer = obj->unk84++;
    obj->unk4 = ((timer >> 3) & 3) + 0xB8;
    obj->unk2C = rsin(timer << 5) * 2 + obj->unk2C;
    if (D_80105374 != 0 && abs(D_80105374 - obj->unk2) < 2) {
        obj->unk38 = func_800B2084;
        D_80105374 = 0;
    }
}

void func_800B2084(SnoboObject* obj) {
    if (obj->unk88++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk4 = ((obj->unk84++ >> 3) & 3) + 0xB8;
    obj->unk2C += obj->unk70;
    obj->unk70 -= 0x800;
}

extern SnoboObjectInit D_800DFA50;

void func_800B220C(SnoboObject* obj);

// The caller, func_800B1F34, passes no argument (see there).
void func_800B2110(s16 id) {
    D_800DFA50.unk34 = func_800B220C;
    SnoboSpawnObject(2, id, &D_800DFA50);
}

void func_800ABB50(s32 frame);

void func_800B220C(SnoboObject* obj) {
    func_800ABB50(obj->unk84);
    if (obj->unk84++ >= 0x3D) {
        obj->unk0 = 0;
    }
}

void func_800B235C(SnoboObject* obj);

// The caller, func_800B1F34, passes no argument (see there).
void func_800B2260(s16 id) {
    D_800DFA50.unk34 = func_800B235C;
    SnoboSpawnObject(2, id, &D_800DFA50);
}

void func_800ABD5C(s32 frame);

void func_800B235C(SnoboObject* obj) {
    func_800ABD5C(obj->unk84);
    if (obj->unk84++ >= 0x3D) {
        obj->unk0 = 0;
    }
}

extern SnoboObjectInit D_800DFF38;

void func_800B23B0(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFF38.unk0 = spawn->unk8 + 0xAE;
        D_800DFF38.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFF38.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFF38.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFF38.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800DFF38);
    }
}

void func_800B25A0(SnoboObject* obj);

void func_800B2534(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800B25A0;
            func_800A1C4C(1, 0x10C, 0x7F);
        } else {
            obj->unk38 = func_800B43C8;
        }
    }
}

void func_800B25A0(SnoboObject* obj) {
    obj->unk1E -= rsin(obj->unk86++ >> 1) >> 2;
    obj->unk24 = 0;
    if (obj->unk1E < -0x480) {
        obj->unk38 = func_800B43C8;
    }
}

extern SnoboObjectInit D_800DFF80;

void func_800B2610(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800DFF80.unk0 = spawn->unk8 + 0xAE;
        D_800DFF80.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800DFF80.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800DFF80.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800DFF80.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800DFF80);
    }
}

void func_800B2800(SnoboObject* obj);

void func_800B2794(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800B2800;
            func_800A1C4C(1, 0x10C, 0x7F);
        } else {
            obj->unk38 = func_800B43C8;
        }
    }
}

void func_800B2800(SnoboObject* obj) {
    obj->unk1E += rsin(obj->unk86++ >> 1) >> 2;
    obj->unk24 = 0;
    if (obj->unk1E > 0x480) {
        obj->unk38 = func_800B43C8;
    }
}

extern SnoboObjectInit D_800DFFC8;

void func_800B2870(s16 id, SnoboSpawnWide* spawn) {
    SnoboPoint* point;

    D_800DFFC8.unk0 = spawn->unk8;
    D_800DFFC8.unk2 = spawn->unkA;
    D_800DFFC8.unk1C = spawn->unk0;
    point = &D_800C5A8C[id];
    D_800DFFC8.unk24.vx = (spawn->unk2 + point->vx) << 12;
    D_800DFFC8.unk24.vy = (spawn->unk4 + point->vy) << 12;
    D_800DFFC8.unk24.vz = (spawn->unk6 + point->vz) << 12;
    SnoboSpawnObject(1, id, &D_800DFFC8);
}

extern SnoboObjectInit D_800E0010;

void func_800B29EC(s16 id, SnoboSpawnShort* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800E0010.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800E0010.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800E0010.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800E0010.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800E0010);
    }
}

extern SnoboObjectInit D_800E0058;

void func_800B2B60(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        if (spawn->unk8 != 0) {
            D_800E0058.unk0 = 0xF2;
            D_800E0058.unk10 = 0x100;
        } else {
            D_800E0058.unk0 = 0xF3;
            D_800E0058.unk10 = 0xC0;
        }
        D_800E0058.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800E0058.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800E0058.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800E0058.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800E0058);
    }
}

void func_800B2D0C(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1C4C(2, 0x10C, 0);
        }
        obj->unk38 = func_800B43C8;
    }
}

extern SnoboObjectInit D_800E00A0;

void func_800B2D70(s16 id, SnoboSpawnShort* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800E00A0.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800E00A0.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800E00A0.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800E00A0.unk24.vz = (spawn->unk6 + point->vz) << 12;
        SnoboSpawnObject(1, id, &D_800E00A0);
    }
}

void func_800B2F74(SnoboObject* obj);
void func_800B2FB4(SnoboObject* obj);

void func_800B2EE4(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1C4C(2, 0x10C, 0);
            obj->unk38 = (D_801053B4 & 0x800) ? func_800B2F74 : func_800B2FB4;
        } else {
            obj->unk38 = func_800B43C8;
        }
    }
}

void func_800B2F74(SnoboObject* obj) {
    obj->unk84 += 8;
    obj->unk1E -= obj->unk84;
    obj->unk24 = 0;
    if (obj->unk1E < -0x500) {
        obj->unk84 = 0;
        obj->unk38 = func_800B43C8;
    }
}

void func_800B2FB4(SnoboObject* obj) {
    obj->unk84 += 8;
    obj->unk1E = obj->unk84 + obj->unk1E;
    obj->unk24 = 0;
    if (obj->unk1E > 0x500) {
        obj->unk84 = 0;
        obj->unk38 = func_800B43C8;
    }
}

extern SnoboObjectInit D_800E00E8;

void func_800B31D8(SnoboObject* obj);

void func_800B2FF4(s16 id, SnoboSpawnLong* spawn) {
    SnoboPoint* point;

    if (D_801053A4 == 0) {
        D_800E00E8.unk34 = (spawn->unkC != 0) ? NULL : func_800B31D8;
        D_800E00E8.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800E00E8.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800E00E8.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800E00E8.unk24.vz = (spawn->unk6 + point->vz) << 12;
        D_800E00E8.unk38 = spawn->unkA;
        D_800E00E8.unk0 = (spawn->unkA != 0) ? 0xF1 : 0xF6;
        D_800E00E8.unk24.pad = D_800E00E8.unk24.vy;
        D_800E00E8.unk24.vy -= spawn->unk8 << 12;
        SnoboSpawnObject(1, id, &D_800E00E8);
    }
}

void func_800B32B0(SnoboObject* obj);

void func_800B31D8(SnoboObject* obj) {
    s32 dx;
    s32 dz;

    obj->unk8A = (obj->unk2 - D_80106A30 < 3) ? 0 : -1;
    dx = (D_800DDE64.unk24.vx - obj->unk28) >> 12;
    dz = (D_800DDE64.unk24.vz - obj->unk30) >> 12;
    if (SquareRoot0(dx * dx + dz * dz) < D_800DDE64.unk14 + 0x400) {
        obj->unk38 = func_800B32B0;
        if (obj->unk3C != NULL) {
            obj->unk14 = 0x180;
        } else {
            obj->unk14 = 0x40;
        }
        obj->unk16 = 0x100;
        obj->unk18 = 0x100;
    }
}

void func_800B3370(SnoboObject* obj);

void func_800B32B0(SnoboObject* obj) {
    obj->unk70 += 0x1000;
    obj->unk2C += obj->unk70;
    if (obj->unk2C > obj->unk34) {
        obj->unk38 = func_800B3370;
        obj->unk84 = 0x3C;
    }
    if (obj->unk86 == 0 && obj->unk2C > obj->unk34 - 0x20000) {
        func_800A1C4C(3, 0x1AB, 0);
        obj->unk86 = 1;
    }
    if (obj->unk1 & 2) {
        func_800A1C4C(2, 0xF0, 0);
        obj->unk1 = 0;
        obj->unk14 = 0;
    }
}

void func_800B3370(SnoboObject* obj) {
    if (obj->unk84 != 0) {
        obj->unk84--;
        if (obj->unk1 & 2) {
            func_800A1C4C(2, 0xF0, 0);
            obj->unk1 = 0;
            obj->unk14 = 0;
        }
    } else {
        obj->unk14 = 0;
        if (obj->unk8A++ >= 0x1F) {
            obj->unk0 = 0;
        }
    }
}

extern SnoboObjectInit D_800E0130;

void func_800B33F8(s16 id, SnoboSpawn* spawn) {
    SnoboPoint* point;
    SnoboObject* obj;

    if (D_801053A4 == 0) {
        D_800E0130.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800E0130.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800E0130.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800E0130.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(1, id, &D_800E0130);
        obj->unk88 = spawn->unk8;
        obj->unk3C = (SnoboObject*)obj->unk28;
        obj->unk40 = (SnoboObject*)obj->unk30;
        obj->unk44 = (SnoboObject*)(obj->unk2C - 0x60000);
    }
}

inline s32 func_800B3664(SnoboObject* obj);

void func_800B3598(SnoboObject* obj) {
    s32 angle;

    if (func_800B3664(obj) == 0) {
        angle = (obj->unk86 << 5) + obj->unk88;
        obj->unk28 = rsin(angle) * 0x1C0 + (s32)obj->unk3C;
        obj->unk30 = rcos(angle) * 0x1C0 + (s32)obj->unk40;
        obj->unk2C = 0;
        obj->unk24 = 0;
        obj->unk20 += 0x20;
        obj->unk2C = (rsin((obj->unk86 << 6) + obj->unk88) << 6) + (s32)obj->unk44;
        obj->unk86++;
    }
}

void func_800B3738(SnoboObject* obj);

// Returns 1 when the object is done or has just been hit. func_800B398C has
// an inline copy of it.
inline s32 func_800B3664(SnoboObject* obj) {
    if (obj->unk84 != 0) {
        if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
            obj->unk0 = 0;
            return 1;
        }
    } else if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk84 = 0;
            obj->unk14 = 0;
            obj->unk38 = func_800B3738;
            obj->unk6C = obj->unk7C;
            obj->unk74 = obj->unk80;
            func_800A1C4C(2, 0x10C, 0);
            return 1;
        }
        obj->unk84 = 1;
    }
    return 0;
}

void func_800B3738(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
    obj->unk24 = 0;
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk70 -= 0xC00;
    obj->unk2C = obj->unk70 + obj->unk2C;
    obj->unk20 += obj->unk48;
    if (obj->unk48 < 0) {
        obj->unk48 -= 4;
    } else {
        obj->unk48 += 4;
    }
}

extern SnoboObjectInit D_800E0178;

void func_800B37E8(s16 id, SnoboSpawnLong* spawn) {
    SnoboPoint* point;
    SnoboObject* obj;

    if (D_801053A4 == 0) {
        D_800E0178.unk1C = spawn->unk0;
        point = &D_800C5A8C[id];
        D_800E0178.unk24.vx = (spawn->unk2 + point->vx) << 12;
        D_800E0178.unk24.vy = (spawn->unk4 + point->vy) << 12;
        D_800E0178.unk24.vz = (spawn->unk6 + point->vz) << 12;
        obj = SnoboSpawnObject(1, id, &D_800E0178);
        obj->unk88 = spawn->unkC;
        obj->unk48 = spawn->unkA;
        obj->unk44 = (SnoboObject*)(obj->unk2C - (spawn->unk8 << 12));
    }
}

void func_800B398C(SnoboObject* obj) {
    if (func_800B3664(obj) == 0) {
        obj->unk2C = (rsin((obj->unk86++ << 5) + obj->unk88) << 5) + (s32)obj->unk44;
        obj->unk24 = 0;
        obj->unk20 += obj->unk48;
    }
}

void func_800B3AB4(void) {
    s32 speed;

    D_800DDE64.unkC = 0xB;
    speed = D_800DDE64.unk34.vy;
    if (speed < 0) {
        speed = -speed;
    }
    if (speed < 0x40000) {
        speed = 0x40000;
    }
    D_800DDE64.unk34.vy = speed;
    func_800A1C4C(2, 0x10C, 0);
}

// One flag for each course point, set when its object has been made.
extern u8 D_801050F4[0x280];

void func_800B3B14(void) {
    s32* flags = (s32*)D_801050F4;
    s32 i;

    for (i = 0x9F; i != -1; i--) {
        *flags++ = 0;
    }
    D_80105374 = 0;
}

// The entry of each course point. A point with no object has a null entry.
extern void (*D_800E0F04[])(s32 id, s32 first);

void func_800B3B44(s32 point) {
    s16 id = point;
    s32 first = 0;

    if (D_801050F4[id] == 0) {
        first = 1;
        D_801050F4[id] = 1;
    }
    if (D_800E0F04[id] != NULL) {
        D_800E0F04[id](id, first);
    }
}

extern s16 D_80105378;

void func_800B3BB4(void) {
    SnoboObject* obj = D_80103F70;
    s32 i;

    for (i = 0x1F; i != -1; i--) {
        obj->unk0 = 0;
        obj++;
    }
    D_801050F0 = 0;
    D_80105378 = 0;
}

void func_800B3BEC(SnoboObjectWork* list) {
    VECTOR* playerPos = &list->unk29C;
    s32 i = 0;
    SnoboObject* obj = D_80103F70;
    MATRIX* view = &list->unk84;
    MATRIX* transform;
    s32 value;
    s32 distanceX;
    s32 radius;

    list->unk24 = D_80106A30;
    list->unk2 = (u8)D_80106B50;
    playerPos->vx = D_800DDE64.unk24.vx >> 12;
    playerPos->vy = D_800DDE64.unk24.vy >> 12;
    playerPos->vz = D_800DDE64.unk24.vz >> 12;
    transform = &list->unk44;
    for (; i < 32; i++, obj++) {
        if (obj->unk0 == 0) {
            continue;
        }
        if (!(obj->unk0 & 2) && obj->unk2 < list->unk24) {
            obj->unk0 = 0;
            D_801050F0 = i;
            continue;
        }
        if (list->unk2 != 0 && obj->unk38 != NULL) {
            ((void (*)(SnoboObject*, SnoboObjectWork*))obj->unk38)(obj, list);
            if (obj->unk0 == 0) {
                continue;
            }
        }
        if (obj->unk8A & 1) {
            continue;
        }
        if (obj->unk24 == 0) {
            RotMatrix((SVECTOR*)&obj->unk1E, transform);
            {
                s16* element = (s16*)transform;
                value = obj->unk8;
                if (value != 0) {
                    for (distanceX = 8; distanceX != -1; distanceX--) {
                        *element = *element << value;
                        element++;
                    }
                }
            }
            obj->unk4C = list->unk44;
            obj->unk24 = 1;
        } else {
            list->unk44 = obj->unk4C;
        }
        list->unk44.t[0] = (obj->unk28 >> 12) - list->unk18.vx;
        list->unk44.t[1] = (obj->unk2C >> 12) - list->unk18.vy;
        list->unk44.t[2] = (obj->unk30 >> 12) - list->unk18.vz;
        gte_SetRotMatrix(view);
        gte_ldclmv(transform);
        gte_rtir();
        gte_stclmv(transform);
        gte_ldclmv((char*)&list->unk44 + 2);
        gte_rtir();
        gte_stclmv((char*)&list->unk44 + 2);
        gte_ldclmv((char*)&list->unk44 + 4);
        gte_rtir();
        gte_stclmv((char*)&list->unk44 + 4);
        gte_SetTransMatrix(view);
        gte_ldlv0(list->unk44.t);
        gte_rt();
        gte_stlvl(list->unk44.t);
        if (obj->unk4 != 0) {
            s32 index = D_80105384++;
            SnoboTmdEntry* entry = &D_801053B8[index];
            entry->unk0 = list->unk44;
            entry->unk20 = 0;
            entry->unk22 = obj->unk4;
            entry->unk24 = obj->unkC;
            entry->unk28 = obj->unk10;
            if (obj->unk6 != 0) {
                SnoboTmdEntry* entry = &D_801053B8[D_80105384++];
                entry->unk20 = 2;
                entry->unk22 = obj->unk6;
                entry->unk24 = obj->unkC;
                entry->unk28 = obj->unk10;
            }
        }
        if (obj->unk14 == 0 || (!(obj->unk0 & 2) && obj->unk2 != list->unk24)) {
            continue;
        }
        {
            s32 rear;
            u8 response;

            switch ((u8)D_800DDE64.unkC) {
            case 0xA:
            case 0xC:
            case 0xE:
                if (D_800DDE64.unkE < 8) {
                    continue;
                }
                break;
            }
            value = obj->unk2C >> 12;
            distanceX = value - obj->unk16;
            if (playerPos->vy < distanceX) {
                continue;
            }
            distanceX = value + 0x100;
            if (distanceX < playerPos->vy) {
                continue;
            }
            distanceX = value - obj->unk18;
            rear = playerPos->vy < distanceX;
            radius = obj->unk14;
            value = playerPos->vx - (obj->unk28 >> 12);
            distanceX = value < 0 ? -value : value;
            if (radius < distanceX) {
                continue;
            }
            value = playerPos->vz - (obj->unk30 >> 12);
            value = value < 0 ? -value : value;
            if (radius < value) {
                continue;
            }
            if (radius < SquareRoot0(distanceX * distanceX + value * value)) {
                continue;
            }
            obj->unk1 |= 1;
            if (obj->unk1A == 0xFF) {
                continue;
            }
            func_800A24F8();
            if (D_800DDE64.unk14 > 0x100) {
                obj->unk1 |= 2;
                obj->unk7C = D_800DDE64.unk34.vx;
                obj->unk80 = D_800DDE64.unk34.vz;
                rear += 2;
            }
            response = ((SnoboObject*)((u8*)obj + rear))->unk1A;
            if (response != 0) {
                distanceX = response;
                if (distanceX == 0x80) {
                    if ((u8)D_800DDE64.unkC >= 0xB && (u8)D_800DDE64.unkC < 0x10) {
                        distanceX = 0xC;
                    } else if (D_800DDE64.unk14 > 0x280) {
                        distanceX = 8;
                    } else {
                        distanceX = 0xC;
                    }
                } else if (distanceX == 0x81) {
                    distanceX = 0xC;
                    D_800DDE64.unk34.vx >>= 2;
                    D_800DDE64.unk34.vz >>= 2;
                }
                if (distanceX == 8) {
                    if ((s16)(D_801069D0 % 12) >= 6) {
                        distanceX = 9;
                    }
                    D_800DDE64.unk34.vx -= D_800DDE64.unk34.vx >> 1;
                    D_800DDE64.unk34.vz -= D_800DDE64.unk34.vz >> 1;
                }
                D_800DDE64.unkC = distanceX;
            } else {
                D_800DDE64.unk34.vz = 0;
                D_800DDE64.unk34.vx = 0;
            }
        }
    }
}

void func_800B43C8(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

extern SnoboSpawn D_800E01C0;

void func_800B4414(s16 id, s32 first) {
    if (first != 0 && D_80106AF4[2] >= 0x46) {
        func_800B1D74(id, &D_800E01C0);
    }
}

extern SnoboSpawnWide D_800E01CC;
extern SnoboSpawn D_800E01D8;
extern SnoboRecord D_80106B08[3][5];

void func_800B4458(s32 id, s32 first) {
    if (first != 0) {
        func_800B2870(id, &D_800E01CC);
        if (D_801053A4 != 0 && D_80106B08[0][0].unk0 != 0 && D_80106B08[0][0].unk0 <= 0x104FFFF) {
            func_800B1D74(id, &D_800E01D8);
        }
    }
    if (D_80105398 == 0 && D_80106A30 == id) {
        D_80106A28 = 1;
        D_80105398 = 1;
    }
}

extern SnoboSpawn D_800E01E4;

void func_800B4524(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E01E4);
    }
}

extern SnoboSpawn D_800E01F0;

void func_800B4554(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E01F0);
    }
}

extern SnoboSpawn D_800E01FC;

void func_800B4584(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E01FC);
    }
}

extern SnoboSpawn D_800E0208;

void func_800B45B4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0208);
    }
}

extern SnoboSpawn D_800E0214;

void func_800B45E4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0214);
    }
}

extern SnoboSpawn D_800E0220;

void func_800B4614(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0220);
    }
}

extern SnoboSpawn D_800E022C;

void func_800B4644(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E022C);
    }
}

extern SnoboSpawn D_800E0238;

void func_800B4674(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0238);
    }
}

extern SnoboSpawn D_800E0244;

void func_800B46A4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0244);
    }
}

extern SnoboSpawn D_800E0250;

void func_800B46D4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0250);
    }
}

extern SnoboSpawn D_800E025C;

void func_800B4704(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E025C);
    }
}

extern SnoboSpawn D_800E0268;

void func_800B4734(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0268);
    }
}

extern SnoboSpawn D_800E0274;

void func_800B4764(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0274);
    }
}

extern SnoboSpawn D_800E0280;

void func_800B4794(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0280);
    }
}

extern SnoboSpawn D_800E028C;

void func_800B47C4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E028C);
    }
}

extern SnoboSpawn D_800E0298;

void func_800B47F4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0298);
    }
}

extern SnoboSpawn D_800E02A4;

void func_800B4824(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E02A4);
    }
}

extern SnoboSpawn D_800E02B0;

void func_800B4854(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E02B0);
    }
}

extern SnoboSpawn D_800E02BC[2];
extern SnoboSpawn D_800E02D0;

void func_800B4884(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E02D0);
        func_800ADBD8(id, &D_800E02BC[0]);
        func_800ADBD8(id, &D_800E02BC[1]);
    }
}

extern SnoboSpawn D_800E02DC;

void func_800B48E8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E02DC);
    }
}

extern SnoboSpawn D_800E02E8;

void func_800B4918(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E02E8);
    }
}

extern SnoboSpawn D_800E02F4;

void func_800B4948(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E02F4);
    }
}

extern SnoboSpawn D_800E0300;

void func_800B4978(s32 id, s32 first) {
    s32 dist;
    s32 state;

    if (first != 0) {
        func_800B1D74(id, &D_800E0300);
    }
    if (id == D_80106A30 && D_801069D0 >= 0x18 && D_801069D0 < 0x30 && (u8)D_800DDE64.unkC != 0xA &&
        (u8)D_800DDE64.unkC != 0xC) {
        dist = (D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12;
        if (dist >= 0x100) {
            if (dist < 0x1C0) {
                state = 0xC;
            } else if (dist < 0x1C8) {
                state = 0xA;
            } else {
                return;
            }
            D_800DDE64.unkC = state;
            func_800A1C4C(2, 0xF0, 0);
        }
    }
}

void func_800B23B0(s16 id, SnoboSpawn* spawn);

extern SnoboSpawnShort D_800E030C;
extern SnoboSpawn D_800E0314;

void func_800B4A54(s16 id, s32 first) {
    if (first != 0) {
        func_800AE18C(id, &D_800E030C);
        func_800B23B0(id, &D_800E0314);
    }
}

extern SnoboSpawnShort D_800E0320;
extern SnoboSpawn D_800E0328;

void func_800B4AA0(s16 id, s32 first) {
    if (first != 0) {
        func_800AE18C(id, &D_800E0320);
        func_800B23B0(id, &D_800E0328);
    }
}

extern SnoboSpawn D_800E0334;

void func_800B4AEC(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0334);
    }
}

extern SnoboSpawn D_800E0340;
extern SnoboSpawnWide D_800E034C;

void func_800B4B1C(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E0340);
        func_800AEAD0(id, &D_800E034C);
    }
}

extern SnoboSpawn D_800E0358;
extern SnoboSpawnWide D_800E0364;

void func_800B4B68(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E0358);
        func_800AEAD0(id, &D_800E0364);
    }
}

extern SnoboSpawn D_800E0370;

void func_800B4BB4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0370);
    }
}

extern SnoboSpawn D_800E037C;

void func_800B4BE4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E037C);
    }
}

extern SnoboSpawn D_800E0388;

void func_800B4C14(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0388);
    }
}

extern SnoboSpawn D_800E0394[5];

void func_800B4C44(s16 id, s32 first) {
    s32 i;

    if (first != 0) {
        for (i = 0; i < 5; i++) {
            func_800B23B0(id, &D_800E0394[i]);
        }
    }
}

extern SnoboSpawn D_800E03C8[6];

void func_800B4CA4(s16 id, s32 first) {
    s32 i;

    if (first != 0) {
        for (i = 0; i < 6; i++) {
            func_800B23B0(id, &D_800E03C8[i]);
        }
    }
}

extern SnoboSpawnShort D_800E0404;
extern SnoboSpawn D_800E040C;

void func_800B4D04(s16 id, s32 first) {
    if (first != 0) {
        func_800AF040(id, &D_800E0404);
        func_800B23B0(id, &D_800E040C);
    }
}

extern SnoboSpawnShort D_800E0418;
extern SnoboSpawn D_800E0420;

void func_800B4D50(s16 id, s32 first) {
    if (first != 0) {
        func_800AF040(id, &D_800E0418);
        func_800B23B0(id, &D_800E0420);
    }
}

extern SnoboSpawn D_800E042C;

void func_800B4D9C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E042C);
    }
}

extern SnoboSpawn D_800E0438;

void func_800B4DCC(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0438);
    }
}

extern SnoboSpawn D_800E0444;
extern SnoboSpawnWide D_800E0450;

void func_800B4DFC(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E0444);
        func_800AF868(id, &D_800E0450);
    }
}

extern SnoboSpawn D_800E045C;
extern SnoboSpawnWide D_800E0468;

void func_800B4E48(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E045C);
        func_800AF868(id, &D_800E0468);
    }
}

extern SnoboSpawn D_800E0474;
extern SnoboSpawnWide D_800E0480;

void func_800B4E94(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E0474);
        func_800AF868(id, &D_800E0480);
    }
}

extern SnoboSpawn D_800E048C;

void func_800B4EE0(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E048C);
    }
}

extern SnoboSpawn D_800E0498;

void func_800B4F10(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E0498);
    }
}

extern SnoboSpawn D_800E04A4[2];

void func_800B4F40(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E04A4[0]);
        func_800AFD7C(id, &D_800E04A4[1]);
    }
}

extern SnoboSpawn D_800E04B8[2];

void func_800B4F94(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E04B8[0]);
        func_800AFD7C(id, &D_800E04B8[1]);
    }
}

extern SnoboSpawn D_800E04CC[2];

void func_800B4FE8(s16 id, s32 first) {
    if (first != 0) {
        func_800AFD7C(id, &D_800E04CC[0]);
        func_800AFD7C(id, &D_800E04CC[1]);
    }
}

extern SnoboSpawn D_800E04E0;

void func_800B503C(s32 id, s32 first) {
    s32 dist;
    s32 state;

    if (first != 0) {
        func_800B1D74(id, &D_800E04E0);
    }
    if (id == D_80106A30 && D_801069D0 >= 0x18 && D_801069D0 < 0x30 && (u8)D_800DDE64.unkC != 0xA &&
        (u8)D_800DDE64.unkC != 0xC) {
        dist = (D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12;
        if (dist >= 0x100) {
            if (dist < 0x1C0) {
                state = 0xC;
            } else if (dist < 0x1C8) {
                state = 0xA;
            } else {
                return;
            }
            D_800DDE64.unkC = state;
            func_800A1C4C(2, 0xF0, 0);
        }
    }
}

extern SnoboSpawn D_800E04EC;

void func_800B5118(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E04EC);
    }
}

extern SnoboSpawnWide D_800E04F8;

void func_800B5148(s16 id, s32 first) {
    if (first != 0) {
        func_800B2870(id, &D_800E04F8);
    }
}

extern SnoboSpawnWide D_800E0504;

void func_800B5178(s16 id, s32 first) {
    if (first != 0 && D_800C824C[2].unk2 != 0) {
        func_800B2870(id, &D_800E0504);
    }
}

extern SnoboSpawnWide D_800E0510;
extern SnoboSpawn D_800E051C;
extern SnoboSpawnShort D_800E0528;
extern SnoboSpawn D_800E0530;
extern SnoboRecord D_80106B08[3][5];

void func_800B51B8(s32 id, s32 first) {
    if (first != 0) {
        func_800B2870(id, &D_800E0510);
        func_800B1D74(id, &D_800E051C);
        func_800B29EC(id, &D_800E0528);
        if (D_801053A4 != 0 && D_80106B08[1][0].unk0 != 0 && D_80106B08[1][0].unk0 <= 0x11FFFFF) {
            func_800B1D74(id, &D_800E0530);
        }
    }
    if (D_80105398 == 0 && D_80106A30 == id) {
        D_80106A28 = 2;
        D_80105398 = 1;
    }
}

extern SnoboSpawnShort D_800E053C;
extern SnoboSpawn D_800E0544;

void func_800B52A4(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E053C);
        func_800B1D74(id, &D_800E0544);
    }
}

extern SnoboSpawnShort D_800E0550;

void func_800B52F0(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E0550);
    }
}

extern SnoboSpawnShort D_800E0558;

void func_800B5320(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E0558);
    }
}

extern SnoboSpawnShort D_800E0560;

void func_800B5350(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E0560);
    }
}

extern SnoboSpawnShort D_800E0568;
extern SnoboSpawn D_800E0570;

void func_800B5380(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E0568);
        func_800B1D74(id, &D_800E0570);
    }
}

extern SnoboSpawnShort D_800E057C;

void func_800B53CC(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E057C);
    }
}

extern SnoboSpawnShort D_800E0584;

void func_800B53FC(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E0584);
    }
}

extern SnoboSpawnShort D_800E058C[2];

void func_800B542C(s16 id, s32 first) {
    if (first != 0) {
        func_800B29EC(id, &D_800E058C[0]);
        func_800B29EC(id, &D_800E058C[1]);
    }
}

extern SnoboSpawn D_800E059C;

void func_800B5480(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E059C);
    }
}

extern SnoboSpawnShort D_800E05A8;

void func_800B54B0(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05A8);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05B0;

void func_800B5544(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05B0);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05B8;

void func_800B55D8(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05B8);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05C0;

void func_800B566C(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05C0);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05C8;

void func_800B5700(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05C8);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E05D0;
extern SnoboSpawnShort D_800E05DC;

void func_800B5794(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05DC);
        func_800B1D74(id, &D_800E05D0);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05E4;

void func_800B5844(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05E4);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05EC;

void func_800B58D8(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05EC);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E05F4;

void func_800B596C(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E05F4);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E05FC;

void func_800B5A00(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E05FC);
    }
}

extern SnoboSpawnShort D_800E0608;

void func_800B5A30(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0608);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E0610[2];

void func_800B5AC4(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0610[0]);
        func_800B2D70(id, &D_800E0610[1]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E0620;

void func_800B5B7C(s32 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0620);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E062C[2];

void func_800B5C10(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E062C[0]);
        func_800B2D70(id, &D_800E062C[1]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E063C;

void func_800B5CC8(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E063C);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E0644[2];

void func_800B5D5C(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0644[0]);
        func_800B2D70(id, &D_800E0644[1]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E0654[2];

void func_800B5E14(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0654[0]);
        func_800B2D70(id, &D_800E0654[1]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E0664;

void func_800B5ECC(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0664);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E066C[2];
extern SnoboSpawn D_800E067C;

void func_800B5F60(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E066C[0]);
        func_800B2D70(id, &D_800E066C[1]);
        func_800B1D74(id, &D_800E067C);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E0688;

void func_800B6028(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0688);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E0690;

void func_800B60BC(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E0690);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E0698;

void func_800B6150(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0698);
    }
}

extern SnoboSpawnShort D_800E06A4[3];

void func_800B6180(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E06A4[0]);
        func_800B2D70(id, &D_800E06A4[1]);
        func_800B2D70(id, &D_800E06A4[2]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

void func_800B6244(s32 id, s32 first) {
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E06BC;

void func_800B62AC(s32 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E06BC);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E06C8[3];

void func_800B6340(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E06C8[0]);
        func_800B2D70(id, &D_800E06C8[1]);
        func_800B2D70(id, &D_800E06C8[2]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

void func_800B6404(s32 id, s32 first) {
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E06E0;

void func_800B646C(s32 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E06E0);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawnShort D_800E06EC[3];

void func_800B6500(s32 id, s32 first) {
    if (first != 0) {
        func_800B2D70(id, &D_800E06EC[0]);
        func_800B2D70(id, &D_800E06EC[1]);
        func_800B2D70(id, &D_800E06EC[2]);
    }
    if (D_80106A30 == id && (u8)D_800DDE64.unkC != 0xB && ((D_800DDE64.unk18 - D_800DDE64.unk24.vy) >> 12) > 0x240) {
        func_800B3AB4();
    }
}

extern SnoboSpawn D_800E0704;

void func_800B65C4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0704);
    }
}

extern SnoboSpawn D_800E0710;

void func_800B65F4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0710);
    }
}

extern SnoboSpawn D_800E071C;

void func_800B6624(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E071C);
    }
}

extern SnoboSpawn D_800E0728;
extern SnoboSpawn D_800E0734[2];

void func_800B6654(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0728);
        func_800B33F8(id, &D_800E0734[0]);
        func_800B33F8(id, &D_800E0734[1]);
    }
}

extern SnoboSpawnLong D_800E0748[2];

void func_800B66B8(s16 id, s32 first) {
    if (first != 0) {
        func_800B37E8(id, &D_800E0748[0]);
        func_800B37E8(id, &D_800E0748[1]);
    }
}

extern SnoboSpawnLong D_800E0764[2];

void func_800B670C(s16 id, s32 first) {
    if (first != 0) {
        func_800B37E8(id, &D_800E0764[0]);
        func_800B37E8(id, &D_800E0764[1]);
    }
}

extern SnoboSpawnLong D_800E0780[2];

void func_800B6760(s16 id, s32 first) {
    if (first != 0) {
        func_800B37E8(id, &D_800E0780[0]);
        func_800B37E8(id, &D_800E0780[1]);
    }
}

extern SnoboSpawnLong D_800E079C[2];

void func_800B67B4(s16 id, s32 first) {
    if (first != 0) {
        func_800B37E8(id, &D_800E079C[0]);
        func_800B37E8(id, &D_800E079C[1]);
    }
}

extern SnoboSpawnLong D_800E07B8;

void func_800B6808(s16 id, s32 first) {
    if (first != 0) {
        func_800B37E8(id, &D_800E07B8);
    }
}

extern SnoboSpawnLong D_800E07C8[2];

void func_800B6838(s16 id, s32 first) {
    if (first != 0) {
        func_800B37E8(id, &D_800E07C8[0]);
        func_800B37E8(id, &D_800E07C8[1]);
    }
}

extern SnoboSpawn D_800E07E4;
extern SnoboSpawn D_800E07F0;
extern SnoboSpawn D_800E07FC[2];

void func_800B688C(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E07E4);
        func_800B1D74(id, &D_800E07F0);
        func_800ADBD8(id, &D_800E07FC[0]);
        func_800ADBD8(id, &D_800E07FC[1]);
    }
}

extern SnoboSpawn D_800E0810;

void func_800B6900(s16 id, s32 first) {
    if (first != 0) {
        func_800ADE94(id, &D_800E0810);
    }
}

extern SnoboSpawn D_800E081C;

void func_800B6930(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E081C);
    }
}

extern SnoboSpawn D_800E0828;

void func_800B6960(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0828);
    }
}

extern SnoboSpawn D_800E0834;

void func_800B6990(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0834);
    }
}

extern SnoboSpawn D_800E0840;
extern SnoboSpawn D_800E084C;

void func_800B69C0(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0840);
        func_800ADBD8(id, &D_800E084C);
    }
}

extern SnoboSpawn D_800E0858;

void func_800B6A0C(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0858);
    }
}

extern SnoboSpawn D_800E0864;
extern SnoboSpawn D_800E0870[2];

void func_800B6A3C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0864);
        func_800ADBD8(id, &D_800E0870[0]);
        func_800ADBD8(id, &D_800E0870[1]);
    }
}

void func_800B2610(s16 id, SnoboSpawn* spawn);

extern SnoboSpawn D_800E0884;

void func_800B6AA0(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0884);
    }
}

extern SnoboSpawn D_800E0890;

void func_800B6AD0(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0890);
    }
}

extern SnoboSpawn D_800E089C;

void func_800B6B00(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E089C);
    }
}

extern SnoboSpawn D_800E08A8;

void func_800B6B30(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E08A8);
    }
}

extern SnoboSpawn D_800E08B4;

void func_800B6B60(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E08B4);
    }
}

extern SnoboSpawn D_800E08C0;

void func_800B6B90(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E08C0);
    }
}

extern SnoboSpawn D_800E08CC;

void func_800B6BC0(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E08CC);
    }
}

extern SnoboSpawn D_800E08D8[2];

void func_800B6BF0(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E08D8[0]);
        func_800B2610(id, &D_800E08D8[1]);
    }
}

extern SnoboSpawn D_800E08EC[2];
extern SnoboSpawn D_800E0900;

void func_800B6C44(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E08EC[0]);
        func_800B2610(id, &D_800E08EC[1]);
        func_800B1D74(id, &D_800E0900);
    }
}

extern SnoboSpawn D_800E090C;

void func_800B6CA8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E090C);
    }
}

extern SnoboSpawn D_800E0918;

void func_800B6CD8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0918);
    }
}

extern SnoboSpawn D_800E0924;

void func_800B6D08(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0924);
    }
}

extern SnoboSpawn D_800E0930;

void func_800B6D38(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0930);
    }
}

extern SnoboSpawn D_800E093C;

void func_800B6D68(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E093C);
    }
}

extern SnoboSpawn D_800E0948[2];

void func_800B6D98(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0948[0]);
        func_800B2610(id, &D_800E0948[1]);
    }
}

extern SnoboSpawn D_800E095C;

void func_800B6DEC(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E095C);
    }
}

extern SnoboSpawn D_800E0968;

void func_800B6E1C(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0968);
    }
}

extern SnoboSpawn D_800E0974;

void func_800B6E4C(s16 id, s32 first) {
    if (first != 0) {
        func_800B2610(id, &D_800E0974);
    }
}

extern SnoboSpawn D_800E0980;
extern SnoboSpawn D_800E098C;

void func_800B6E7C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0980);
        func_800ADE94(id, &D_800E098C);
    }
}

extern SnoboSpawn D_800E0998;

void func_800B6EC8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0998);
    }
}

extern SnoboSpawn D_800E09A4;

void func_800B6EF8(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E09A4);
    }
}

extern SnoboSpawn D_800E09B0;

void func_800B6F28(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E09B0);
    }
}

extern SnoboSpawn D_800E09BC;

void func_800B6F58(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E09BC);
    }
}

extern SnoboSpawn D_800E09C8;

void func_800B6F88(s16 id, s32 first) {
    if (first != 0) {
        func_800ADE94(id, &D_800E09C8);
    }
}

extern SnoboSpawn D_800E09D4;

void func_800B6FB8(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E09D4);
    }
}

extern SnoboSpawn D_800E09E0;

void func_800B6FE8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E09E0);
    }
}

extern SnoboSpawn D_800E09EC;

void func_800B7018(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E09EC);
    }
}

extern SnoboSpawn D_800E09F8;

void func_800B7048(s16 id, s32 first) {
    if (first != 0) {
        func_800ADE94(id, &D_800E09F8);
    }
}

extern SnoboSpawn D_800E0A04;

void func_800B7078(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E0A04);
    }
}

extern SnoboSpawn D_800E0A10;

void func_800B70A8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0A10);
    }
}

extern SnoboSpawn D_800E0A1C;

void func_800B70D8(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E0A1C);
    }
}

extern SnoboSpawn D_800E0A28;

void func_800B7108(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0A28);
    }
}

extern SnoboSpawn D_800E0A34;

void func_800B7138(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0A34);
    }
}

extern SnoboSpawn D_800E0A40;

void func_800B7168(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0A40);
    }
}

extern SnoboSpawn D_800E0A4C;

void func_800B7198(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0A4C);
    }
}

extern SnoboSpawn D_800E0A58;

void func_800B71C8(s16 id, s32 first) {
    if (first != 0) {
        func_800B19D4(id, &D_800E0A58);
    }
}

extern SnoboSpawn D_800E0A64;

void func_800B71F8(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0A64);
    }
}

extern SnoboSpawn D_800E0A70[2];

void func_800B7228(s16 id, s32 first) {
    if (first != 0) {
        func_800ADE94(id, &D_800E0A70[0]);
        func_800ADE94(id, &D_800E0A70[1]);
    }
}

extern SnoboSpawn D_800E0A84;

void func_800B727C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0A84);
    }
}

extern SnoboSpawnWide D_800E0A90;

void func_800B72AC(s16 id, s32 first) {
    if (first != 0) {
        func_800B2870(id, &D_800E0A90);
    }
}

extern SnoboSpawnWide D_800E0A9C;

void func_800B72DC(s16 id, s32 first) {
    if (first != 0 && D_800C824C[4].unk2 != 0) {
        func_800B2870(id, &D_800E0A9C);
    }
}

extern SnoboSpawnWide D_800E0AA8;
extern SnoboSpawn D_800E0AB4;
extern SnoboRecord D_80106B08[3][5];

void func_800B731C(s32 id, s32 first) {
    if (first != 0) {
        func_800B2870(id, &D_800E0AA8);
        if (D_801053A4 != 0 && D_80106B08[2][0].unk0 != 0 && D_80106B08[2][0].unk0 <= 0x134FFFF) {
            func_800B1D74(id, &D_800E0AB4);
        }
    }
    if (D_80105398 == 0 && D_80106A30 == id) {
        D_80106A28 = 3;
        D_80105398 = 1;
    }
}

extern SnoboSpawn D_800E0AC0[2];

void func_800B73E8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0AC0[0]);
        func_800B1D74(id, &D_800E0AC0[1]);
    }
}

extern SnoboSpawn D_800E0AD4[2];

void func_800B743C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0AD4[0]);
        func_800B1D74(id, &D_800E0AD4[1]);
    }
}

extern SnoboSpawn D_800E0AE8[2];

void func_800B7490(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0AE8[0]);
        func_800B1D74(id, &D_800E0AE8[1]);
    }
}

extern SnoboSpawn D_800E0AFC[2];

void func_800B74E4(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0AFC[0]);
        func_800B1D74(id, &D_800E0AFC[1]);
    }
}

extern SnoboSpawn D_800E0B10;

void func_800B7538(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0B10);
    }
}

extern SnoboSpawn D_800E0B1C;

void func_800B7568(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0B1C);
    }
}

extern SnoboSpawn D_800E0B28;

void func_800B7598(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0B28);
    }
}

extern SnoboSpawn D_800E0B34;

void func_800B75C8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0B34);
    }
}

extern SnoboSpawn D_800E0B40;

void func_800B75F8(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0B40);
    }
}

extern SnoboSpawn D_800E0B4C;

void func_800B7628(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0B4C);
    }
}

extern SnoboSpawn D_800E0B58;

void func_800B7658(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0B58);
    }
}

void func_800B2FF4(s16 id, SnoboSpawnLong* spawn);

extern SnoboSpawnLong D_800E0B64;

void func_800B7688(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0B64);
    }
}

extern SnoboSpawnLong D_800E0B74;

void func_800B76B8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0B74);
    }
}

extern SnoboSpawnLong D_800E0B84;

void func_800B76E8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0B84);
    }
}

extern SnoboSpawnLong D_800E0B94;

void func_800B7718(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0B94);
    }
}

extern SnoboSpawnLong D_800E0BA4;

void func_800B7748(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0BA4);
    }
}

extern SnoboSpawnLong D_800E0BB4;

void func_800B7778(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0BB4);
    }
}

extern SnoboSpawnLong D_800E0BC4;

void func_800B77A8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0BC4);
    }
}

extern SnoboSpawnLong D_800E0BD4;

void func_800B77D8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0BD4);
    }
}

extern SnoboSpawnLong D_800E0BE4;

void func_800B7808(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0BE4);
    }
}

extern SnoboSpawnLong D_800E0BF4;

void func_800B7838(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0BF4);
    }
}

extern SnoboSpawnLong D_800E0C04;

void func_800B7868(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C04);
    }
}

extern SnoboSpawnLong D_800E0C14;

void func_800B7898(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C14);
    }
}

extern SnoboSpawnLong D_800E0C24;

void func_800B78C8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C24);
    }
}

extern SnoboSpawnLong D_800E0C34;

void func_800B78F8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C34);
    }
}

extern SnoboSpawnLong D_800E0C44;

void func_800B7928(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C44);
    }
}

extern SnoboSpawnLong D_800E0C54;

void func_800B7958(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C54);
    }
}

extern SnoboSpawnLong D_800E0C64;

void func_800B7988(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C64);
    }
}

extern SnoboSpawnLong D_800E0C74;

void func_800B79B8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C74);
    }
}

extern SnoboSpawnLong D_800E0C84;
extern SnoboSpawn D_800E0C94;

void func_800B79E8(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0C84);
        func_800B1D74(id, &D_800E0C94);
    }
}

extern SnoboSpawnLong D_800E0CA0;

void func_800B7A34(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0CA0);
    }
}

extern SnoboSpawnLong D_800E0CB0;

void func_800B7A64(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0CB0);
    }
}

extern SnoboSpawnLong D_800E0CC0;

void func_800B7A94(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0CC0);
    }
}

extern SnoboSpawnLong D_800E0CD0;
extern SnoboSpawn D_800E0CE0;

void func_800B7AC4(s16 id, s32 first) {
    if (first != 0) {
        func_800B2FF4(id, &D_800E0CD0);
        func_800B1D74(id, &D_800E0CE0);
    }
}

extern SnoboSpawn D_800E0CEC;

void func_800B7B10(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0CEC);
    }
}

void func_800B2B60(s16 id, SnoboSpawn* spawn);

extern SnoboSpawn D_800E0CF8;

void func_800B7B40(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0CF8);
    }
}

void func_800B7B70(void) {}

extern SnoboSpawn D_800E0D04;
extern SnoboSpawn D_800E0D10;

void func_800B7B78(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D04);
        func_800B1D74(id, &D_800E0D10);
    }
}

extern SnoboSpawn D_800E0D1C;

void func_800B7BC4(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D1C);
    }
}

extern SnoboSpawn D_800E0D28;

void func_800B7BF4(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D28);
    }
}

extern SnoboSpawn D_800E0D34;

void func_800B7C24(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D34);
    }
}

extern SnoboSpawn D_800E0D40;

void func_800B7C54(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0D40);
    }
}

void func_800B7C84(void) {}

void func_800B7C8C(void) {}

extern SnoboSpawn D_800E0D4C;

void func_800B7C94(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D4C);
    }
}

void func_800B7CC4(void) {}

void func_800B7CCC(void) {}

extern SnoboSpawn D_800E0D58;

void func_800B7CD4(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D58);
    }
}

extern SnoboSpawn D_800E0D64;
extern SnoboSpawn D_800E0D70;

void func_800B7D04(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D64);
        func_800B1D74(id, &D_800E0D70);
    }
}

void func_800B7D50(void) {}

void func_800B7D58(void) {}

extern SnoboSpawn D_800E0D7C;

void func_800B7D60(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D7C);
    }
}

extern SnoboSpawn D_800E0D88;
extern SnoboSpawn D_800E0D94;

void func_800B7D90(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0D88);
        func_800B1D74(id, &D_800E0D94);
    }
}

extern SnoboSpawn D_800E0DA0[2];

void func_800B7DDC(s16 id, s32 first) {
    if (first != 0) {
        func_800B2B60(id, &D_800E0DA0[0]);
        func_800B2B60(id, &D_800E0DA0[1]);
    }
}

extern SnoboSpawn D_800E0DB4;

void func_800B7E30(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0DB4);
    }
}

extern SnoboSpawn D_800E0DC0;

void func_800B7E60(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0DC0);
    }
}

extern SnoboSpawn D_800E0DCC;

void func_800B7E90(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0DCC);
    }
}

extern SnoboSpawn D_800E0DD8;

void func_800B7EC0(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0DD8);
    }
}

extern SnoboSpawn D_800E0DE4;

void func_800B7EF0(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0DE4);
    }
}

extern SnoboSpawn D_800E0DF0;

void func_800B7F20(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0DF0);
    }
}

extern SnoboSpawn D_800E0DFC;

void func_800B7F50(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0DFC);
    }
}

extern SnoboSpawn D_800E0E08;

void func_800B7F80(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0E08);
    }
}

extern SnoboSpawn D_800E0E14;

void func_800B7FB0(s16 id, s32 first) {
    if (first != 0) {
        func_800ADBD8(id, &D_800E0E14);
    }
}

extern SnoboSpawn D_800E0E20;

void func_800B7FE0(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0E20);
    }
}

extern SnoboSpawnFull D_800E0E2C;
extern SnoboSpawn D_800E0E3C;

void func_800B8010(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0E2C);
        func_800B1D74(id, &D_800E0E3C);
    }
}

void func_800B1248(s16 id, SnoboSpawnFull* spawn);

extern SnoboSpawnFull D_800E0E48;

void func_800B805C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0E48);
    }
}

extern SnoboSpawnFull D_800E0E58[2];
extern SnoboSpawn D_800E0E78;

void func_800B808C(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0E58[0]);
        func_800B1248(id, &D_800E0E58[1]);
        func_800B1D74(id, &D_800E0E78);
    }
}

extern SnoboSpawnFull D_800E0E84;

void func_800B80F0(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0E84);
    }
}

extern SnoboSpawnFull D_800E0E94[2];
extern SnoboSpawn D_800E0EB4;

void func_800B8120(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0E94[0]);
        func_800B1248(id, &D_800E0E94[1]);
        func_800B1D74(id, &D_800E0EB4);
    }
}

extern SnoboSpawnFull D_800E0EC0;
extern SnoboSpawn D_800E0ED0;

void func_800B8184(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0EC0);
        func_800B1D74(id, &D_800E0ED0);
    }
}

extern SnoboSpawnFull D_800E0EDC;

void func_800B81D0(s16 id, s32 first) {
    if (first != 0) {
        func_800B1248(id, &D_800E0EDC);
    }
}

extern SnoboSpawn D_800E0EEC;

void func_800B8200(s16 id, s32 first) {
    if (first != 0) {
        func_800B1D74(id, &D_800E0EEC);
    }
}

extern SnoboSpawnWide D_800E0EF8;

void func_800B8230(s16 id, s32 first) {
    if (first != 0) {
        func_800B2870(id, &D_800E0EF8);
    }
}
