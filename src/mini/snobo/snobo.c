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

typedef struct {
    s16 m[3][3];
    s16 unk12;
} SnoboRotation;

typedef struct {
    /* 0x00 */ SnoboRotation unk0;
    /* 0x14 */ SnoboRotation unk14;
    /* 0x28 */ SnoboRotation unk28;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
} SnoboJoint; // size:0x40

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SnoboModelPart; // size:0x8

typedef struct {
    /* 0x000 */ SnoboRotation rotations[19];
    /* 0x17C */ SVECTOR positions[19];
    /* 0x214 */ SVECTOR points[15];
    /* 0x28C */ u8 unk28C[0x20];
    /* 0x2AC */ MATRIX view;
    /* 0x2CC */ MATRIX result;
    /* 0x2EC */ MATRIX modelView;
    /* 0x30C */ SnoboRotation rotation;
    /* 0x320 */ SnoboRotation axis;
    /* 0x334 */ VECTOR vector;
    /* 0x344 */ SVECTOR offset;
} SnoboPoseWork;

extern SnoboJoint D_800DB504[];
extern SnoboModelPart D_800DB9C4[];
extern SVECTOR D_80102840;

// One section of the course: 49 points, the words that go with them, and
// triangles stored as three point numbers and one flag byte.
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

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ u8* unk8;
    /* 0x0C */ u8* unkC;
    /* 0x10 */ u8 unk10[4];
    /* 0x14 */ u32* unk14;
    /* 0x18 */ s16* unk18;
    /* 0x1C */ void* unk1C; // SnoboPoint[], as in SnoboCourse
} SnoboNode;                // size:0x20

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
} SnoboPlayer;

typedef struct {
    /* 0x00 */ s32 vx;
    /* 0x04 */ s32 vy;
    /* 0x08 */ s32 vz;
} SnoboPoint; // size:0xC

typedef struct {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u8* unk8;
    /* 0x0C */ u8* unkC;
    /* 0x10 */ u8* unk10;
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ u16* unk18;
    /* 0x1C */ SnoboPoint* unk1C;
} SnoboCourse;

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
    /* 0x38 */ SnoboNode* unk38;
    /* 0x3C */ struct SnoboSection* unk3C;
    /* 0x40 */ SnoboPoint* unk40;
    /* 0x44 */ VECTOR unk44;
    /* 0x54 */ VECTOR unk54;
    /* 0x64 */ MATRIX unk64;
    /* 0x84 */ MATRIX unk84;
    /* 0xA4 */ s32 unkA4[49];
    /* 0x168 */ s32 unk168[13];
    /* 0x19C */ s32 unk19C[49];
    /* 0x260 */ u8 unk260[8];
    /* 0x268 */ s32 unk268[13];
    /* 0x29C */ s32 unk29C[49];
    /* 0x360 */ u8 unk360[8];
    /* 0x368 */ s32 unk368[13];
    /* 0x39C */ OT_TYPE* unk39C;
    /* 0x3A0 */ u8* unk3A0;
    /* 0x3A4 */ SVECTOR unk3A4;
} SnoboDrawList;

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

// The layout of a TMD file: the three tops are offsets from the first object
// until func_800AAE1C turns them into addresses.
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

// One model to draw this frame: its matrix, how much of the matrix to load,
// and the three words that go to the scratchpad.
typedef struct {
    /* 0x00 */ MATRIX unk0;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
} SnoboTmdEntry; // size:0x2C

extern s16 D_80102954;
extern SnoboTmdEntry D_80101194[];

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
    /* 0x0A */ u8 unkA[2];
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
    /* 0x12 */ u8 unk12[8];
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u8 unk1E[6];
    /* 0x24 */ VECTOR unk24;
    /* 0x34 */ void (*unk34)(SnoboObject* obj);
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
} SnoboObjectInit; // size:0x48

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ DVECTOR unk4;
    /* 0x08 */ u8 unk8[8];
    /* 0x10 */ SVECTOR unk10;
    /* 0x18 */ u8 unk18[8];
    /* 0x20 */ VECTOR unk20;
    /* 0x30 */ u8 unk30[0x10];
    /* 0x40 */ MATRIX unk40;
    /* 0x60 */ MATRIX unk60;
} SnoboView;

typedef struct {
    /* 0x00 */ s16 sin;
    /* 0x02 */ s16 cos;
} SnoboSinCos;

// The camera's rotation angles, then the player's place seen from the course.
typedef struct {
    /* 0x00 */ SVECTOR unk0;
    /* 0x08 */ SVECTOR unk8;
} SnoboCameraWork;

extern SnoboCameraWork D_800FFAF4;
extern s16 D_801027F0;
extern s32 D_800BFEB4;
extern s16 D_801027C0;
extern s16 D_80102814;
extern s16 D_801028F0;

extern u32 D_800BFEE4[][2];
extern SnoboNode D_800D37D4[];
extern SnoboSection D_800C000C[];
extern s16 D_801028F4;
extern SVECTOR D_800DD734;
extern u8 D_800DB1D0;
extern s16 D_800DB364[];
extern SnoboPoint D_800DC928[2];
extern SnoboPoint D_800DC838[3];
extern SnoboPoint D_800DC874[3];
extern SnoboObjectInit D_800DBA98;
extern SnoboPoint D_800DC258[3];
extern SnoboPoint D_800DC288[3];
extern SnoboObjectInit D_800DBC00;
extern SnoboPoint D_800DC79C[3];
extern SnoboPoint D_800DC7FC[3];
extern SnoboObjectInit D_800DBEA8;
extern s16 D_800DBEF0[];
extern s16 D_800DBEA0;
extern s16 D_800DBEA2;
extern SnoboObjectInit D_800DBE58;
extern SnoboObjectInit D_800DBEF8;
extern SnoboPoint D_800DBF40[4];
extern s16 D_800DBF70[4];
extern s32 D_800BFD74;
extern s32 D_800BFD78;
extern DRAWENV D_800BFD8C[2];
extern DISPENV D_800BFE44[2];
extern s16 D_800BFE70[];
extern SnoboPlayer D_800DB1D4;
extern s32 D_800DD74C;
extern u8 D_800DD750[2][0xD000];
extern OT_TYPE D_800F7750[2][0x1000];
extern SnoboDrawEntry D_800FF784[];
extern s16 D_800FF77C;
extern s32 D_801027A8;
extern s32 D_801027AC;
extern s32 D_801027B0;
extern s32 D_801027B4;
extern s32 D_801027B8;
extern OT_TYPE* D_80102794;
extern u8* D_80102798;
extern s16 D_80102848;
extern s16 D_801027C4;
extern s16 D_801027C8;
extern SnoboPoint D_800DC784[2];
extern SnoboPoint D_800DC7C0[2];
extern SnoboPoint D_800DC7E4[2];
extern SnoboPoint D_800DC820[2];
extern SnoboPoint D_800DC85C[2];
extern SnoboPoint D_800DC8D4[2];
extern s16 D_8010281C;
extern VECTOR D_8010284C;
extern SnoboCourse* D_801028D4;
extern u8 D_801028EC;
extern VECTOR D_801028F8;
extern s16 D_80102908;
extern s16 D_8010290A;
extern s16 D_8010290C;
extern s16 D_800D71A6;
extern u16 D_800DBA64[];
extern s16 D_800FFC04;
extern s16 D_800FFC08;
extern u16 D_800FFC18;
extern u8 D_800FFC1C[4];
extern u8 D_800FFC20[4];
extern u8 D_800FFC24[4];
extern u8 D_800FFC28;
extern u8 D_800FFC2C;
extern DR_MODE D_800FFC34;
extern SnoboSlot D_800FFC40[];
extern s16 D_800FFD40;
extern u8 D_80100F34[0x25C];
extern s16 D_80101190;
extern u16 D_801027CC;
extern u16 D_801027BC;
extern u16 D_80102958;
extern s16 D_800FFC14;
extern u8 D_800FFC0C[4];
extern u8 D_800FFC10[4];
extern u8 D_800FFC30;
extern u16 D_800DB2C4[];
extern u16 D_800DB2D4[];
extern u8 D_800DB3A4[];
extern SnoboSinCos LIBGTE_CSTBL_rcossin_tbl[];
extern u8 D_800BFF28[];
extern s32 (*D_800BFF68[])(SnoboUnit* unit, s32 kind);
extern s16 D_801028E4;
extern s16 D_801028E8;
extern void (*D_800DB2E4[])(SnoboPlayer* player, s32 enter, SnoboView* view);
extern MATRIX D_800D71BC;
extern SnoboPoint D_800DC00C[2];
extern SnoboPoint D_800DC3E4[2];
extern SnoboPoint D_800DC3FC;
extern SnoboPoint D_800DC048[3];
extern SnoboPoint D_800DC06C[3];
extern SnoboPoint D_800DCD38[3];
extern SnoboPoint D_800DCD74[3];
extern SnoboPoint D_800DCD5C[2];
extern SnoboPoint D_800DCD98[2];
extern SnoboPoint D_800DC180;
extern SnoboPoint D_800DC18C;

extern s16 D_800DBA3C[6];
extern u16 D_800DBA48[3];
extern u32 D_800DBA50[3];
extern u16 D_800DBA5C[3];
void func_800AA15C(u_long* packet, s32 uv, s32 size, s32 xy);

void func_800AA66C(void);
void func_800BC4EC(void);
void func_800BC58C(void);
void func_800A17A4(void);
void func_800A4930(s32 node, s32 index, SVECTOR* out, SnoboView* view);
void func_800A88A8(SnoboPlayer* player, SnoboView* view);
void func_800A5848(SnoboView* view);
s32 func_800A4728(SVECTOR* pos, SVECTOR* p0, SVECTOR* p1, SVECTOR* p2);
void func_800A8A80(SnoboPlayer* player);
void func_800A48D4(SVECTOR* dir, SVECTOR* rot);
void func_800A18C4(void);
void func_800A1A68(void);
void func_800A38CC(SnoboUnit* unit, s16 point);
void func_800A4488(SnoboUnit* unit);
void func_800A8CB4(SnoboPlayer* player);
void func_800A8E20(MATRIX* model, MATRIX* view);
void func_800A6F2C(SnoboView* view);
void func_800BCE0C(SnoboObject* obj);
void func_800BCD30(SnoboObject* obj);
void func_800BC51C(s32 point);
s32 func_800A39CC(SVECTOR* pos, struct SnoboSection* section, SnoboUnit* unit);
s32 func_800A3CB4(SnoboUnit* unit);
void func_800A6480(void);
void func_800A86A4(SnoboPlayer* player);
void func_800A884C(SnoboPlayer* player);
s32 func_800A79BC(SnoboPlayer* player);
void func_800A848C(SnoboPlayer* player, SnoboView* view);
s32 func_800A8B20(s32 target, s32 angle, s32 step);
u16 func_800AA5E4(u16 a, u16 b);
void func_800ABAFC(SnoboObject* obj);
void func_800ABB94(SnoboObject* obj);
void func_800AC820(SnoboObject* obj);
void func_800ACA48(SnoboObject* obj);
void func_800ACAB8(SnoboObject* obj);
extern void (*D_800DCDC8[])(s32 id, s32 first);

// One known member; how far the struct runs is not known (see snobo2.c).
typedef struct {
    /* 0x00 */ s32 unk0;
} SnoboFade;

extern SnoboFade D_800FF750;
extern SnoboFade D_800FF754;
extern void (*D_800DD748)(void);

extern RECT D_800BFEB8;
extern u8 D_800DD740;
extern s16 D_80102818;
extern s32 D_8010285C;

void func_800A057C(void);
void func_800A05FC(void);
void func_800A12DC(void);
void func_800A1378(void);
void func_800A1470(void);
void func_800A1514(void);
void func_800A155C(void);
void func_800A1624(void);
void func_800A1670(void);
void func_800A16F0(void);
void func_800A1CC0(s32 node, s32 index, s32 state);
void func_800A62C4(s32 color, OT_TYPE* ot);
void func_800A6D04(void);
void func_800A9DB4(void);
u8* func_800AAE98(void* tmd, OT_TYPE* ot, u8* prim);
s32 SetSp(s32 sp);

// The game: loads the data, then runs one frame after another until the
// state function clears D_800DD740.
void func_800A0390(void) {
    g_AkaoCmd.opcode = AKAO_SET_ALL_PAN;
    g_AkaoCmd.params[0] = 0x40;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = 0x7F;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    func_800A1514();
    func_800A155C();
    func_800A1624();
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    func_800A1CC0(0, 0, 0x10);
    func_800A6D04();
    func_800A9DB4();
    D_800DD74C = 0;
    D_800DD740 = 1;
    ClearImage(&D_800BFEB8, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    D_801027BC = 0;
    D_80102818 = 0;
    D_800FF750.unk0 = 0;
    D_800DD748 = func_800A057C;
    while (D_800DD740 != 0) {
        func_800A1470();
        func_800A1670();
        D_800DD748();
        D_8010285C = SetSp(0x1F8003FC);
        D_80102798 = func_800AAE98((void*)0x80180000, D_80102794, D_80102798);
        SetSp(D_8010285C);
        func_800A16F0();
        SystemCdromReadChain();
        D_80102958++;
    }
    SetDispMask(1);
    func_800A1378();
    func_800A12DC();
}

void func_800A057C(void) {
    u8 level;

    D_800FF750.unk0 += 4;
    level = D_800FF750.unk0;
    func_800A62C4((level << 16) | (level << 8) | level, D_80102794);
    if (D_800FF750.unk0 >= 0xFC) {
        D_800FF750.unk0 = 0;
        D_800DD748 = func_800A05FC;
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
} SnoboCamera; // size:0x10

extern SnoboCamera D_800BFE90;
extern SnoboCamera D_800BFEA0;
extern SVECTOR D_800FF770;
extern u8 D_801027A4;

void func_800A0820(void);
void func_800A1874(void);
void func_800A1978(void);
void func_800A212C(s32 mode, s32 back, s32 count);
void func_800A36C4(VECTOR* pos, VECTOR* next);
void func_800A56C4(SnoboView* view);
void func_800A5E80(void);
void func_800A61EC(s32 level, OT_TYPE* ot);
void func_800A6D28(SVECTOR* position, SnoboView* view, s32 update, s32 draw);

// The start of a run: the picture fades in for 128 frames and the camera
// moves to its place behind the player for 256.
void func_800A05FC(void) {
    s32 t;

    D_800FF750.unk0++;
    t = D_800FF750.unk0;
    if (t < 0x80) {
        func_800A61EC(0x100 - t * 2, D_80102794);
    }
    if (t < 0x100) {
        D_800BFE90.unk0 = ((t * 0x60) >> 8) - 0x20;
        D_800BFE90.unk2 = 0x1000 - ((t * 0x800) >> 8);
        D_800BFE90.unk4 = 0;
        D_800BFE90.unk8 = 0;
        D_800BFE90.unkA = ((t * 0x40) >> 8) + 0x40;
        D_800BFE90.unkC = ((t * 0xE0) >> 8) + 0x60;
    } else {
        D_800BFE90 = D_800BFEA0;
    }
    func_800A36C4(&D_800DB1D4.unk24, &D_800DB1D4.unk24);
    func_800A1874();
    func_800A56C4((SnoboView*)0x1F800000);
    func_800A212C(0, 1, 2);
    D_800FF770.vx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
    D_800FF770.vy = (D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy;
    D_800FF770.vz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;
    func_800A6D28(&D_800FF770, (SnoboView*)0x1F800000, 1, 1);
    func_800A5E80();
    func_800A1978();
    if ((u8)D_800DB1D4.unkC != 0x10 && D_800FF750.unk0 > 0x100) {
        D_801027A4 = 1;
        D_800DD748 = func_800A0820;
    }
}

extern s16 D_800BFE6E;
extern s16 D_801028E0;
extern SVECTOR D_800DD72C;
extern MATRIX D_801027F4;
extern u8 D_800BFF8C[];

void func_800A1B08(s32 distance);
void func_800AA69C(SnoboPlayer* player);
void func_800AAB88(SnoboPlayer* player, MATRIX* matrix, SnoboView* view, s32 update);
void func_800A5508(SnoboView* view);
void func_800A633C(void);
void func_800A0CDC(void);

void func_800A0820(void) {
    SVECTOR triangle[3];
    VECTOR position;
    SnoboSection* section;
    SVECTOR* previous;
    s32 i;
    s32 index;

    func_800A17A4();
    if ((D_801027B8 & 0x800) && !(D_801027AC & 4)) {
        D_80102848 ^= 1;
        if (D_80102848) {
            g_AkaoCmd.opcode = 0x99;
        } else {
            g_AkaoCmd.opcode = 0x98;
        }
        AkaoExec();
    }
    D_801028F4 = !D_80102848;
    if (D_801028F4) {
        func_800A4930(D_801027C4, D_801027C8, (SVECTOR*)&D_800DB1D4.unk6C, (SnoboView*)0x1F800000);
        func_800A88A8(&D_800DB1D4, (SnoboView*)0x1F800000);
        func_800A36C4(&D_800DB1D4.unk24, &D_801028F8);
        D_8010281C = D_801027C4 + D_800BFE70[D_801028E0];
        section = &D_800C000C[D_801028D4->unk8[D_801027C4]];
        func_800A1874();
        func_800A1B08(D_800BFE6E);
        previous = section->unk8;
        if (D_801027C4 > 0) {
            previous = &D_800C000C[D_801028D4->unk8[D_801027C4 - 1]].unk8[42];
        }
        for (i = 0; i < 3; i++) {
            index = section->unk254[D_801027C8][i];
            triangle[i] = section->unk8[index];
            if (index < 7) {
                triangle[i].vy = previous[index].vy - previous[0].vy;
            }
        }
        D_800DB1D4.unk18 = (func_800A4728((SVECTOR*)&D_801028E4, &triangle[0], &triangle[1], &triangle[2]) +
                            D_801028D4->unk1C[D_801027C4].vy)
                           << 12;
        func_800A8A80(&D_800DB1D4);
        if (D_800DB1D4.unk12 > 8) {
            D_800DB1D4.unk60 = 0;
            D_800DB1D4.unk5C = 0;
        } else {
            func_800A48D4((SVECTOR*)&D_800DB1D4.unk6C, (SVECTOR*)&D_800DB1D4.unk5C);
        }
    }
    D_800DD72C.vx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
    D_800DD72C.vy = (D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy;
    D_800DD72C.vz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;
    func_800A212C(0, 1, D_801028D4->unk10[D_801027C4] + 1);
    if (D_801028F4) {
        func_800A18C4();
    }
    D_8010285C = SetSp(0x1F8003FC);
    func_800A6D28(&D_800DD72C, (SnoboView*)0x1F800000, D_801028F4, 1);
    SetSp(D_8010285C);
    if (D_801028F4) {
        if (D_801027F0-- < 0 && D_800DB1D4.unk12 < 4) {
            func_800AA69C(&D_800DB1D4);
            D_801027F0 = 8;
        }
        func_800AAB88(&D_800DB1D4, &D_801027F4, (SnoboView*)0x1F800000, D_801028F4);
    }
    func_800A5E80();
    func_800A1978();
    func_800A633C();
    func_800A1A68();
    if (D_801028D4->unkC[D_801027C4] & 0x80) {
        func_800A5508((SnoboView*)0x1F800000);
        D_800DD748 = func_800A0CDC;
    }
}

extern s16 D_800BFE80[];
extern u8 D_800DD744;

void func_800A0F1C(s32 update, s32 draw);
void func_800A0DC0(void);

void func_800A0CDC(void) {
    D_801027B8 = 0;
    D_801027AC = 0;
    func_800A0F1C(1, 1);
    if (D_8010281C == D_800BFE80[D_801028E0]) {
        if (D_801027C8 >= 0x3C) {
            switch ((u8)D_800DB1D4.unkC) {
            case 1:
            case 0x11:
            case 0x12:
                D_800DB1D4.unkC = 3;
                break;
            }
        }
        if (D_800DD744 != 0) {
            D_800FF754.unk0 = 0;
            D_800FF750.unk0 = 0;
            D_800DD748 = func_800A0DC0;
        }
    }
}

void func_800A0EB0(void);

void func_800A0DC0(void) {
    u8 state;
    SnoboFade fade;

    D_800DB1D4.unk34.vy -= 0xC00;
    state = D_800DB1D4.unkC;
    if (state >= 3 && state <= 6) {
        D_801027B8 = 0;
        D_801027AC |= 0x40;
    } else {
        D_801027B8 = 0;
        D_801027AC = 0;
    }
    func_800A0F1C(1, 1);
    D_800FF750.unk0++;
    if (D_800FF750.unk0 > 0x3C) {
        fade.unk0 = D_800FF754.unk0 + 2;
        D_800FF754 = fade;
        func_800A61EC(fade.unk0, D_80102794);
        fade = D_800FF754;
        if (fade.unk0 >= 0xFC) {
            D_800DD748 = func_800A0EB0;
        }
    }
}

void func_800A0EB0(void) {
    s32 level;

    D_800FF754.unk0 -= 4;
    level = D_800FF754.unk0 & 0xFF;
    func_800A62C4((level << 16) | (level << 8) | level, D_80102794);
    if (D_800FF754.unk0 <= 0) {
        D_800DD740 = 0;
    }
}

void func_800A0F1C(s32 update, s32 draw) {
    SVECTOR triangle[3];
    SnoboSection* section;
    SVECTOR* previous;
    s32 i;
    s32 index;

    func_800A17A4();
    D_801028F4 = 1;
    if (update) {
        func_800A4930(D_801027C4, D_801027C8, (SVECTOR*)&D_800DB1D4.unk6C, (SnoboView*)0x1F800000);
        func_800A88A8(&D_800DB1D4, (SnoboView*)0x1F800000);
    }
    if (!D_800DD744) {
        func_800A36C4(&D_800DB1D4.unk24, &D_801028F8);
        D_8010281C = D_801027C4 + D_800BFE70[D_801028E0];
    }
    section = &D_800C000C[D_801028D4->unk8[D_801027C4]];
    func_800A5848((SnoboView*)0x1F800000);
    previous = section->unk8;
    if (D_801027C4 > 0) {
        previous = &D_800C000C[D_801028D4->unk8[D_801027C4 - 1]].unk8[42];
    }
    for (i = 0; i < 3; i++) {
        index = section->unk254[D_801027C8][i];
        triangle[i] = section->unk8[index];
        if (index < 7) {
            triangle[i].vy = previous[index].vy - previous[0].vy;
        }
    }
    if (!D_800DD744) {
        D_800DB1D4.unk18 = (func_800A4728((SVECTOR*)&D_801028E4, &triangle[0], &triangle[1], &triangle[2]) +
                            D_801028D4->unk1C[D_801027C4].vy)
                           << 12;
    } else {
        D_800DB1D4.unk18 = 0x7FFFFFFF;
    }
    if (update) {
        func_800A8A80(&D_800DB1D4);
    }
    if (D_800DB1D4.unk12 > 8) {
        D_800DB1D4.unk60 = 0;
        D_800DB1D4.unk5C = 0;
    } else {
        func_800A48D4((SVECTOR*)&D_800DB1D4.unk6C, (SVECTOR*)&D_800DB1D4.unk5C);
    }
    D_800DD734.vx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
    D_800DD734.vy = (D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy;
    D_800DD734.vz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;
    if (draw) {
        func_800A212C(0, 7 - (D_800BFE80[D_801028E0] - D_8010281C), 8);
    }
    func_800A18C4();
    D_8010285C = SetSp(0x1F8003FC);
    func_800A6D28(&D_800DD734, (SnoboView*)0x1F800000, D_801028F4, 0);
    SetSp(D_8010285C);
    func_800A1978();
    func_800A1A68();
}

extern u8 D_800BFEC0[];

void func_800A12DC(void) { Savemap.memory_bank_2[0xCE] = D_800BFEC0[D_801028E0]; }

void func_800A1300(s32 slot, s32 soundId, s32 balance) {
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

extern s32 D_800BFEB0;

void func_800A1378(void) {
    s32 volume = 0x7F;

    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = D_800BFEB0 + 0x801FC000;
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

void func_800A1470(void) {
    s32 repeat;

    D_801027B0 = D_801027AC;
    D_801027AC = InputReadPadsRaw(0);
    D_801027B8 = (D_801027B0 ^ D_801027AC) & D_801027AC;
    if (D_801027B0 != D_801027AC) {
        D_801027A8 = 0;
    }
    repeat = D_801027AC;
    if (D_801027A8 != 0 && D_801027A8 < 0x10) {
        repeat = 0;
    }
    D_801027B4 = repeat;
    D_801027A8++;
}

void func_800A1514(void) {
    SysCdromStartLoadLzs(D_800BFD74, D_800BFD78, (u_long*)0x801FC000, NULL);
    while (SystemCdromReadChain()) {
    }
}

extern s32 D_800BFD7C;
extern s32 D_800BFD80;
extern s32 D_800BFEC8[];

void func_800A155C(void) {
    TIM_IMAGE tim;
    s32 i;

    SysCdromStartLoadLzs(D_800BFD7C, D_800BFD80, (u_long*)0x80120000, NULL);
    while (SystemCdromReadChain()) {
    }
    for (i = 0; i < 7; i++) {
        OpenTIM((u_long*)(D_800BFEC8[i] + 0x80120000));
        ReadTIM(&tim);
        LoadImage(tim.prect, tim.paddr);
        if (tim.crect != NULL) {
            LoadImage(tim.crect, tim.caddr);
        }
    }
    DrawSync(0);
    DrawSync(0);
}

extern s32 D_800BFD84;
extern s32 D_800BFD88;

void func_800AAE1C(void* arg);

void func_800A1624(void) {
    SysCdromStartLoadLzs(D_800BFD84, D_800BFD88, (u_long*)0x80180000, NULL);
    while (SystemCdromReadChain()) {
    }
    func_800AAE1C((void*)0x80180000);
}

void func_800A1670(void) {
    D_800DD74C ^= 1;
    D_80102794 = D_800F7750[D_800DD74C];
    ClearOTagR(D_80102794, 0x1000);
    D_80102798 = D_800DD750[D_800DD74C];
}

void func_800A16F0(void) {
    DrawSync(0);
    VSync(D_80102848 ? 2 : 0);
    PutDrawEnv(&D_800BFD8C[D_800DD74C]);
    PutDispEnv(&D_800BFE44[D_800DD74C]);
    DrawOTag(&D_800F7750[D_800DD74C][0xFFF]);
    D_800FF77C = 0;
}

void func_800A17A4(void) {
    D_801028F8 = D_800DB1D4.unk24;
    D_80102908 = D_801027C4;
    D_8010290A = D_8010281C;
    D_8010290C = D_801027C8;
}

void func_800A180C(void) {
    D_800DB1D4.unk24 = D_801028F8;
    D_801027C4 = D_80102908;
    D_8010281C = D_8010290A;
    D_801027C8 = D_8010290C;
}

void func_800A1874(void) {
    SnoboPoint* point = &D_801028D4->unk1C[D_801027C4];

    D_8010284C.vx = point->vx;
    D_8010284C.vy = point->vy;
    D_8010284C.vz = point->vz;
}

void func_800A18C4(void) {
    s32 diff;
    s32 step;

    diff = D_800DB1D4.unk60 - D_800DB1D4.unk68;
    if (diff != 0) {
        step = (diff < 0 ? -diff : diff) >> 3;
        if (step == 0) {
            step = 1;
        }
        if (diff < 0) {
            step = -step;
        }
        D_800DB1D4.unk68 += step;
    }
    diff = D_800DB1D4.unk5C - D_800DB1D4.unk64;
    if (diff != 0) {
        step = (diff < 0 ? -diff : diff) >> 2;
        if (step == 0) {
            step = 1;
        }
        if (diff < 0) {
            step = -step;
        }
        D_800DB1D4.unk64 += step;
    }
}

// A time in BCD digits, passed and returned by value.
typedef union {
    u32 unk0;
    struct {
        u32 digit0 : 4;
        u32 digit1 : 4;
        u32 digit2 : 4;
        u32 digit3 : 4;
        u32 digit4 : 4;
        u32 digit5 : 4;
        u32 digit6 : 4;
        u32 digit7 : 4;
    } digits;
} SnoboClock;

extern SnoboClock D_801028D8;
extern u16 D_80102910;

SnoboClock func_800A9DFC(SnoboClock clock);
void func_800A9FF8(SnoboClock clock, s32 x, s32 y);
void func_800AA1D0(u16 value, s32 x, s32 y);
void func_800AA44C(void);
u16 func_800AA574(u16 value);

void func_800A1978(void) {
    if (D_801028F4 != 0) {
        if (D_801027A4 != 0) {
            D_801028D8 = func_800A9DFC(D_801028D8);
        }
        if (D_80102958 & 1) {
            D_80102910 = func_800AA574((D_800DB1D4.unk14 * 150) / 2048);
        }
    }
    func_800A9FF8(D_801028D8, -0x98, -0x60);
    func_800AA1D0(D_80102910, 0x5C, -0x60);
    if (D_80102848 != 0) {
        func_800AA44C();
    }
}

extern u8 D_800DD73C;

void func_800A1A68(void) {
    u8 flag = D_801028D4->unkC[D_801027C4] & 4;

    if (flag != D_800DD73C) {
        D_800DD73C = flag;
        if (flag) {
            g_AkaoCmd.params[0] = 0x1E;
            g_AkaoCmd.params[1] = 1;
        } else {
            g_AkaoCmd.params[0] = 8;
            g_AkaoCmd.params[1] = 0x7F;
        }
        g_AkaoCmd.opcode = 0xC1;
        AkaoExec();
    }
}

extern MATRIX D_801027D0;
extern MATRIX D_80102820;
s16 func_800A4818(SVECTOR* pos, SnoboSection* section);
void func_800A4A8C(SVECTOR* pos, SnoboSection* section, SnoboView* view);
void func_800A4D38(SnoboView* view);
void func_800A50B4(SnoboView* view, s32 mode);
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

void func_800A1B08(s32 distance) {
    SnoboSection* section = &D_800C000C[D_801028D4->unk8[D_801027C4]];
    SVECTOR* position = (SVECTOR*)&D_801028E4;
    u16 heading = func_800A4818(position, section) & 0xFFF;
    D_801027BC = heading;
    SnoboSetYawMatrix(&D_801027D0, heading);
    heading = D_801028D4->unk18[D_801027C4];
    D_80102818 = heading;
    SnoboSetYawMatrix(&D_80102820, heading);
    func_800A4A8C(position, section, (SnoboView*)0x1F800000);
    if (distance != 0) {
        func_800A50B4((SnoboView*)0x1F800000, distance);
    } else {
        func_800A4D38((SnoboView*)0x1F800000);
    }
}

void func_800A1CC0(s32 node, s32 index, s32 state) {
    SVECTOR pos;
    MATRIX matrix;
    SnoboSection* section;
    SnoboCourse* course;
    SnoboSinCos* angle;
    u16 sine;
    u16 cosine;
    s32 sectionId;
    s32 heading;
    s32 x;
    s32 y;
    s32 z;
    s32 volume = 0x7F;

    D_801028D8.unk0 = 0;
    D_801027A4 = 0;
    D_80102910 = 0;
    D_80102848 = 0;
    D_801027F0 = 0;
    D_801027CC = 0;
    D_801027C0 = 0;
    D_80102814 = 0;
    D_801028F0 = 0;
    D_800DD73C = 0;
    D_800DD744 = 0;
    D_801028E0 = node;
    D_801028D4 = (SnoboCourse*)&D_800D37D4[node];
    D_801027C4 = index;
    sectionId = D_801028D4->unk8[index];
    D_800BFE90 = D_800BFEA0;
    D_800FFAF4.unk0.vx = 0;
    D_800FFAF4.unk0.vy = 0x800;
    D_800FFAF4.unk0.vz = 0;
    section = &D_800C000C[sectionId];
    heading = ((s16*)D_801028D4->unk18)[index];
    angle = &LIBGTE_CSTBL_rcossin_tbl[heading & 0xFFF];
    sine = angle->sin;
    cosine = angle->cos;
    matrix.m[0][0] = cosine;
    matrix.m[0][1] = 0;
    matrix.m[0][2] = sine;
    matrix.m[1][0] = 0;
    matrix.m[1][1] = 0x1000;
    matrix.m[1][2] = 0;
    matrix.m[2][0] = -sine;
    matrix.m[2][1] = 0;
    matrix.m[2][2] = cosine;
    pos.vx = (section->unk8[0].pad + section->unk8[2].pad) >> 1;
    pos.vy = (section->unk8[3].vy + section->unk8[45].vy) >> 1;
    pos.vz = (section->unk8[3].pad + section->unk8[5].pad) >> 1;
    ApplyMatrixSV(&matrix, &pos, &pos);
    course = D_801028D4;
    D_8010284C.vx = course->unk1C[index].vx;
    x = (pos.vx + D_8010284C.vx) << 12;
    D_8010284C.vy = course->unk1C[index].vy;
    y = (pos.vy + D_8010284C.vy) << 12;
    D_8010284C.vz = course->unk1C[index].vz;
    z = (pos.vz + D_8010284C.vz) << 12;
    D_800DB1D4.unk24.vx = x;
    D_800DB1D4.unk24.vy = y;
    D_800DB1D4.unk24.vz = z;
    D_800DB1D4.unk34.vx = 0;
    D_800DB1D4.unk34.vy = 0;
    D_800DB1D4.unk34.vz = 0;
    D_800DB1D4.unk74 = 0;
    D_800DB1D4.unk76 = course->unk18[index];
    D_800DB1D4.unk78 = 0;
    D_800DB1D4.unk64 = 0;
    D_800DB1D4.unk5C = 0;
    D_800DB1D4.unk66 = 0;
    D_800DB1D4.unk5E = 0;
    D_800DB1D4.unk68 = 0;
    D_800DB1D4.unk60 = 0;
    D_800DB1D4.unkC = state;
    pos.vx = x >> 12;
    pos.vy = y >> 12;
    pos.vz = z >> 12;
    // Retail calls this with two arguments, as in SNOBO2's func_800A2EF0.
    D_801027C8 = ((s32 (*)(SVECTOR*, SnoboSection*))func_800A39CC)(&pos, section);
    func_800AA66C();
    func_800BC4EC();
    func_800BC58C();
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = D_800BFEB0 + 0x801FC000;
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
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = D_800BFEB4 + 0x801FC000;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_BETWEEN_TARGETS;
    g_AkaoCmd.params[0] = 0x12C;
    g_AkaoCmd.params[1] = 0;
    g_AkaoCmd.params[2] = volume;
    AkaoExec();
}

void func_800A255C(SnoboDrawList* list);
void func_800A2FD4(SnoboDrawList* list);
void func_800A2934(SnoboDrawList* list);
void func_800A24C4(SnoboDrawList* list);
s32 func_800A27FC(SnoboDrawList* list, s32* arg1, s32* arg2, s32* arg3);
void func_800A32E8(SnoboDrawList* list);
void func_800A3624(SnoboDrawList* list);
void func_800BC5BC(SnoboDrawList* list);

void func_800A212C(s32 mode, s32 back, s32 count) {
    SnoboDrawList* list = (SnoboDrawList*)0x1F800000;
    s16 point;
    s16 course;
    s16 previous;
    u16 next;

    list->unk28 = 0;
    list->unk0 = mode;
    list->unk84 = D_801027F4;
    list->unk2E = count;
    list->unk36 = 0;
    list->unk32 = D_801028E0;
    list->unk34 = D_801027C4;
    list->unk39C = D_80102794;
    list->unk3A0 = D_80102798;
    list->unk18.vx = D_8010284C.vx;
    list->unk18.vy = D_8010284C.vy;
    list->unk18.vz = D_8010284C.vz;
    point = D_801027C4 - back;
    course = D_801028E0;
    if (point < 0) {
        previous = D_801028D4->unk0[3];
        if (previous == 0xFF) {
            point = 0;
        } else {
            point += D_800D37D4[previous].unk0;
            if (point < 0) {
                point = 0;
            }
            course = previous;
        }
    }
    list->unk24 = point;
    list->unk26 = course;
    list->unk38 = &D_800D37D4[course];
    list->unk40 = &((SnoboPoint*)list->unk38->unk1C)[list->unk24];
    func_800A255C(list);
    func_800A2FD4(list);
loop:
    func_800A2934(list);
    func_800A24C4(list);
    list->unk3 = 0;
    while (list->unk2E-- > 0) {
        if (list->unk3C->unk0 == 3) {
            list->unk26 = list->unk38->unk4;
            list->unk28 = list->unk38->unk5;
            list->unk38 = &D_800D37D4[list->unk26];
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
        func_800A255C(list);
        if (list->unk2) {
            func_800A27FC(list, list->unk268, list->unk368, list->unk168);
        } else {
            func_800A27FC(list, &list->unk19C[42], &list->unk29C[42], &list->unkA4[42]);
        }
        func_800A2934(list);
        func_800A24C4(list);
    }
    next = list->unk28;
    if (next != 0) {
        list->unk26 = next;
        list->unk28 = 0;
        list->unk38 = &D_800D37D4[list->unk26];
        list->unk24 = 0;
        list->unk40 = list->unk38->unk1C;
        list->unk2E = list->unk30;
        func_800A255C(list);
        // The scratchpad base has no low bits set; the original ORs the offsets in.
        if (func_800A27FC(list, (s32*)((u32)list | 0x280), (s32*)((u32)list | 0x380), (s32*)((u32)list | 0x180)) == 0) {
            goto loop;
        }
    }
    D_80102798 = list->unk3A0;
    func_800A32E8(list);
    func_800A3624(list);
    func_800BC5BC(list);
}

void func_800A24C4(SnoboDrawList* list) {
    SnoboDrawEntry* entry = &D_800FF784[list->unk36];

    entry->unk0 = list->unk26;
    entry->unk2 = list->unk24;
    entry->unk8 = (s32)list->unk3C;
    entry->unkC = list->unk44;
    entry->unk1C = list->unk54;
    list->unk36++;
}

#include <psxsdk/inline_o.h>

void func_800A255C(SnoboDrawList* list) {
    s32 heading = list->unk38->unk18[list->unk24];
    SnoboSinCos* angle = &LIBGTE_CSTBL_rcossin_tbl[heading & 0xFFF];
    s16* column;
    u16 sine = angle->sin;
    u16 cosine = angle->cos;

    list->unk64.m[1][1] = 0x1000;
    list->unk64.m[0][1] = 0;
    list->unk64.m[1][0] = 0;
    list->unk64.m[1][2] = 0;
    list->unk64.m[2][1] = 0;
    list->unk64.m[0][2] = sine;
    list->unk64.m[0][0] = cosine;
    list->unk64.m[2][0] = -sine;
    list->unk64.m[2][2] = cosine;
    list->unk64.t[0] = list->unk40->vx - list->unk18.vx;
    list->unk64.t[1] = list->unk40->vy - list->unk18.vy;
    list->unk64.t[2] = list->unk40->vz - list->unk18.vz;
    column = &list->unk64.m[0][0];
    gte_SetRotMatrix(&list->unk84);
    gte_ldclmv(column);
    gte_rtir();
    gte_stclmv(&list->unk44);
    gte_ldclmv(&list->unk64.m[0][1]);
    gte_rtir();
    gte_stclmv((s16*)&list->unk44 + 1);
    gte_ldclmv(&list->unk64.m[0][2]);
    gte_rtir();
    gte_stclmv((s16*)&list->unk44 + 2);
    gte_SetTransMatrix(&list->unk84);
    gte_ldlv0(list->unk64.t);
    gte_rt();
    gte_stlvl(&list->unk54.vy);
    gte_SetRotMatrix(&list->unk44);
    gte_SetTransMatrix(&list->unk44);
    list->unk3C = &D_800C000C[list->unk38->unk8[list->unk24]];
}

void func_800A318C(SnoboDrawList* list);

s32 func_800A27FC(SnoboDrawList* list, s32* arg1, s32* arg2, s32* arg3) {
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
        func_800A318C(list);
    }
    return 0;
}

void func_800A2934(SnoboDrawList* list) {
    u32* triangle;
    POLY_G3* g3;
    POLY_G4* g4;
    POLY_F3* f3;
    s32 i;
    u32 indices;
    s32 count;
    s32 quad;
    s32 column;

    if (!((u8)list->unk0 & 1)) {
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
        list->unkC[0] = D_800BFEE4[list->unk26][0];
        list->unkC[1] = D_800BFEE4[list->unk26][1];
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

void func_800A2FD4(SnoboDrawList* list) {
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
            node = &D_800D37D4[list->unk38->unk3];
            src = &D_800C000C[node->unk8[node->unk0 - 1]].unk1AC[35];
        }
    } else {
        src = &D_800C000C[list->unk38->unk8[index]].unk1AC[35];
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
        func_800A318C(list);
    }
}

// Splits the last six spans of the edge in two: each new point is the mean of
// its two neighbours (screen position, depth and colour).
void func_800A318C(SnoboDrawList* list) {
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

extern s16 D_800BFF1C[6];

void func_800A32E8(SnoboDrawList* list) {
    SnoboDrawEntry* draw = D_800FF784;
    SVECTOR* point;
    u32 models;
    s32 count;

    count = list->unk36;
    while (--count != -1) {
        *(MATRIX*)&list->unk44 = *(MATRIX*)&draw->unkC;
        models = D_800D37D4[draw->unk0].unk14[draw->unk2];
        if (models != 0) {
            SnoboTmdEntry* entry;
            s32 model = models & 0xFF;
            models = (u32)models >> 8;
            entry = &D_80101194[D_80102954++];
            entry->unk0 = *(MATRIX*)&list->unk44;
            entry->unk20 = 0;
            entry->unk22 = model;
            entry->unk24 = 0;
            entry->unk28 = 0;
            while (models != 0) {
                SnoboTmdEntry* extra;
                s32 model = models & 0xFF;
                models = (u32)models >> 8;
                extra = &D_80101194[D_80102954++];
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
                point = &((SnoboSection*)draw->unk8)->unk8[D_800BFF1C[i]];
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
                entry = &D_80101194[D_80102954++];
                entry->unk0 = *(MATRIX*)&list->unk44;
                entry->unk20 = 0;
                entry->unk22 = 0xE6;
                entry->unk24 = 2;
                entry->unk28 = 0;
            }
        }
        draw++;
    }
}

void func_800A3624(SnoboDrawList* list) {
    SnoboDrawEntry* entry = D_800FF784;
    s16 count = list->unk36;

    while (--count != -1) {
        func_800BC51C(D_800BFE70[entry->unk0] + entry->unk2);
        entry++;
    }
}

void func_800A36C4(VECTOR* pos, VECTOR* next) {
    SnoboUnit* unit = (SnoboUnit*)0x1F800000;
    SVECTOR* points;
    s32 i;
    s32 j;
    s32 value;

    unit->unk8 = 0;
    unit->unk0 = D_801028E0;
    unit->unk2 = D_801027C4;
    unit->unk10 = (SnoboNode*)D_801028D4;
    unit->unk40.vx = pos->vx >> 12;
    unit->unk40.vz = pos->vz >> 12;
    unit->unk50.vx = next->vx >> 12;
    unit->unk50.vz = next->vz >> 12;
    func_800A38CC(unit, D_801027C4);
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
    value = D_800BFF28[j * 4 + i + (unit->unk3C->unk0 << 4)];
    unit->unk6 = D_800BFF68[value](unit, value);
    if (unit->unk6 != 0 && ++unit->unk8 < 4) {
        *pos = *next;
        ((void (*)(SnoboUnit*, VECTOR*, VECTOR*))func_800A4488)(unit, pos, next);
    } else {
        D_801028E4 = unit->unk34.vx;
        D_801028E8 = unit->unk34.vz;
    }
}

SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1);

// Puts the unit at a point of its course: the section, the turn of the course
// there, and the unit's place seen from the point.
inline void func_800A38CC(SnoboUnit* unit, s16 point) {
    SnoboSinCos* entry;
    SnoboPoint* origin;
    s16 sin;
    s16 cos;

    unit->unk3C = &D_800C000C[unit->unk10->unk8[point]];
    entry = &LIBGTE_CSTBL_rcossin_tbl[-unit->unk10->unk18[point] & 0xFFF];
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
    origin = &((SnoboPoint*)unit->unk10->unk1C)[point];
    unit->unk34.vx = unit->unk40.vx - origin->vx;
    unit->unk34.vz = unit->unk40.vz - origin->vz;
    ApplyMatrixSV(&unit->unk14, &unit->unk34, &unit->unk34);
}

// Finds the triangle of a section that a point stands on: a box test on each
// corner, then three winding tests with x and z packed as a screen point.
// Returns the triangle number, or -1.
s32 func_800A39CC(SVECTOR* pos, SnoboSection* section, SnoboUnit* unit) {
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

s32 func_800A3C4C(SnoboUnit* unit) {
    unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return 1;
    }
    D_801027C8 = unit->unk4;
    D_801028EC = unit->unk63;
    return 0;
}

// Moves the unit to the next point of its course. Returns 1 when the unit is
// not on the course there, and sets D_800DD744 after the last point.
s32 func_800A3CB4(SnoboUnit* unit) {
    unit->unk2++;
    if (unit->unk2 >= unit->unk10->unk0) {
        D_800DD744 = 1;
        return 0;
    }
    func_800A38CC(unit, unit->unk2);
    if (unit->unk34.vz > 0) {
        unit->unk34.vz = 0;
    }
    unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return 1;
    }
    D_801027C4 = unit->unk2;
    D_801027C8 = unit->unk4;
    D_801028EC = unit->unk63;
    return 0;
}

s32 func_800A3E58(SnoboUnit* unit) {
    unit->unk2--;
    if (unit->unk2 < 0) {
        if (unit->unk10->unk3 == 0xFF) {
            return 1;
        }
        unit->unk0 = unit->unk10->unk3;
        unit->unk10 = &D_800D37D4[unit->unk0];
        unit->unk2 = unit->unk10->unk0 - 1;
        func_800A38CC(unit, unit->unk2);
        unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
        if (unit->unk4 < 0) {
            return 1;
        }
        D_801028E0 = unit->unk0;
        D_801028D4 = (SnoboCourse*)unit->unk10;
    } else {
        func_800A38CC(unit, unit->unk2);
        unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
        if (unit->unk4 < 0) {
            return 1;
        }
    }
    D_801027C4 = unit->unk2;
    D_801027C8 = unit->unk4;
    D_801028EC = unit->unk63;
    return 0;
}

s32 func_800A4144(SnoboUnit* unit) {
    unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return func_800A3CB4(unit);
    }
    D_801027C8 = unit->unk4;
    D_801028EC = unit->unk63;
    return 0;
}

s32 func_800A41DC(SnoboUnit* unit);

inline s32 func_800A41B0(SnoboUnit* unit) {
    unit->unk0 = unit->unk10->unk4;
    return func_800A41DC(unit);
}

// Puts the unit at the first point of course unit->unk0. Returns 1 when the
// unit is not on the course there.
s32 func_800A41DC(SnoboUnit* unit) {
    unit->unk10 = &D_800D37D4[unit->unk0];
    unit->unk2 = 0;
    func_800A38CC(unit, 0);
    unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return 1;
    }
    D_801028E0 = unit->unk0;
    D_801027C4 = unit->unk2;
    D_801027C8 = unit->unk4;
    D_801028D4 = (SnoboCourse*)unit->unk10;
    D_801028EC = unit->unk63;
    return 0;
}

inline s32 func_800A435C(SnoboUnit* unit) {
    unit->unk0 = unit->unk10->unk5;
    return func_800A41DC(unit);
}

s32 func_800A4388(SnoboUnit* unit) {
    unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return func_800A41B0(unit);
    }
    D_801027C8 = unit->unk4;
    D_801028EC = unit->unk63;
    return 0;
}

s32 func_800A4404(SnoboUnit* unit) {
    unit->unk4 = func_800A39CC(&unit->unk34, unit->unk3C, unit);
    if (unit->unk4 < 0) {
        return func_800A435C(unit);
    }
    D_801027C8 = unit->unk4;
    D_801028EC = unit->unk63;
    return 0;
}

s32 func_800A4480(void) { return 1; }

s32 func_800A45AC(SnoboUnit* unit);
void func_800A8B68(SnoboPlayer* player, s32 angle);

void func_800A4488(SnoboUnit* unit) {
    s32 angle;
    s32 side;

    if (D_801028D4->unkC[D_801027C4] & 0x80) {
        func_800A45AC(unit);
        return;
    }
    if ((u8)D_800DB1D4.unkC != 2) {
        if (unit->unk6 >= 2) {
            if (D_800DB1D4.unk14 > 0x80) {
                side = (s16)D_801027BC;
                angle = (unit->unk6 == 2 ? side + 0x200 : side - 0x200) & 0x7FF;
                func_800A8B68(&D_800DB1D4, angle);
                return;
            }
        } else if (D_800DB1D4.unk14 > 0x80) {
            angle = func_800A45AC(unit);
            if (angle > 0x800) {
                angle = 0x1000 - angle;
            }
            func_800A8B68(&D_800DB1D4, angle);
            return;
        }
    }
    D_800DB1D4.unk34.vx = 0;
    D_800DB1D4.unk34.vz = 0;
}

// Turns the player's speed by twice the angle between it and the course, and
// returns that angle.
s32 func_800A45AC(SnoboUnit* unit) {
    SnoboSinCos* entry;
    s32 angle;
    s32 turn;
    s16 sin;
    s16 cos;

    unit->unk10 = (SnoboNode*)D_801028D4;
    unit->unk2 = D_801027C4;
    unit->unk3C = &D_800C000C[unit->unk10->unk8[unit->unk2]];
    angle = ratan2(D_800DB1D4.unk34.vx, D_800DB1D4.unk34.vz) & 0xFFF;
    turn = (unit->unk3C->unk8[(s16)(D_801027C8 / 6) + 8].pad + unit->unk10->unk18[unit->unk2] + 0x800) & 0x7FF;
    turn = ((0x800 - (angle - turn)) * 2) & 0xFFF;
    entry = &LIBGTE_CSTBL_rcossin_tbl[turn];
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
    ApplyMatrixLV(&unit->unk14, &D_800DB1D4.unk34, &D_800DB1D4.unk34);
    return turn;
}

// The height at pos of the plane through p0, p1 and p2.
s32 func_800A4728(SVECTOR* pos, SVECTOR* p0, SVECTOR* p1, SVECTOR* p2) {
    s32 x;
    s32 y;
    s32 z;

    x = ((p0->vy - p1->vy) * (p0->vz - p2->vz) - (p0->vy - p2->vy) * (p0->vz - p1->vz)) * (p0->vx - pos->vx);
    y = (p0->vz - p1->vz) * (p0->vx - p2->vx) - (p0->vz - p2->vz) * (p0->vx - p1->vx);
    z = ((p0->vx - p1->vx) * (p0->vy - p2->vy) - (p0->vx - p2->vx) * (p0->vy - p1->vy)) * (p0->vz - pos->vz);
    if (y != 0) {
        y = (x + z) / y;
    }
    return y + p0->vy;
}

extern s16 D_801028DC;

s16 func_800A4818(SVECTOR* pos, SnoboSection* section) {
    if (section->unk4 > 0) {
        D_801028DC = -ratan2(pos->vz, section->unk4 + pos->vx);
    } else if (section->unk4 < 0) {
        D_801028DC = ratan2(pos->vz, section->unk8[6].vx - pos->vx - section->unk4);
    } else {
        D_801028DC = 0;
    }
    return D_801028D4->unk18[D_801027C4] + D_801028DC;
}

void func_800A48D4(SVECTOR* dir, SVECTOR* rot) {
    rot->vx = ratan2(-dir->vz, dir->vy);
    rot->vy = 0;
    rot->vz = ratan2(dir->vx, dir->vy);
}

void func_800A4930(s32 node, s32 index, SVECTOR* out, SnoboView* view) {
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
        section = D_801028D4->unk8[node];
        tri = D_800C000C[section].unk254[index];
        verts = D_800C000C[section].unk8;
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
        ApplyMatrixSV(&D_80102820, &view->unk10, out);
    }
}

void func_800A4A8C(SVECTOR* pos, SnoboSection* section, SnoboView* view) {
    s32 node = D_801027C4;
    SnoboCourse* course = D_801028D4;
    s32 radius = section->unk4;
    s32 height = course->unk1C[node].vy;
    SVECTOR* points = D_800C000C[course->unk8[node]].unk8;
    s32 nearHeight = ((height + (height + points[6].vy)) >> 1) - D_8010284C.vy;
    s32 farEdge = height + points[48].vy;
    s32 farHeight;
    s32 angle;
    s32 result;
    u16 sin;
    u16 cos;
    SnoboSinCos* entry;

    farHeight = ((height + points[42].vy + farEdge) >> 1) - D_8010284C.vy;
    if (radius != 0) {
        MATRIX* matrix = &view->unk40;
        angle = D_801028DC;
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
        nearHeight += ((farHeight - nearHeight) * (D_801028DC < 0 ? -D_801028DC : D_801028DC)) / section->unk6;
    } else {
        view->unk10.vx = section->unk8[3].vx;
        view->unk10.vz = pos->vz;
        nearHeight += ((farHeight - nearHeight) * pos->vz) / section->unk8[5].pad;
    }
    result = nearHeight;
    farHeight = (D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy + 0x40;
    if (farHeight < result) {
        result = farHeight;
    }
    D_800FFAF4.unk8.vy = result;
    D_800FFAF4.unk8.vx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
    D_800FFAF4.unk8.vz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;
}

void func_800A4D38(SnoboView* view) {
    s32 heading;
    s32 difference;
    s32 pitch;
    s16 step;
    u32 stepBits;
    SnoboCameraWork* camera;
    MATRIX* matrix;
    SVECTOR* point;

    if (D_801027C4 < 0) {
        return;
    }
    {
        camera = &D_800FFAF4;
        switch (D_800BFF8C[(u8)D_800DB1D4.unkC]) {
        case 1:
            if (D_800DB1D4.unk14 > 0x80) {
                heading = ratan2(-D_800DB1D4.unk34.vx, -D_800DB1D4.unk34.vz) & 0xFFF;
            } else {
            case 2:
                heading = (s16)D_801027BC;
            }
            difference = (heading - (s16)D_801027BC) & 0xFFF;
            if (difference > 0x400 && difference < 0xC00) {
                heading = (heading + 0x800) & 0xFFF;
            }
            difference = (heading - (s16)D_801027BC) & 0xFFF;
            if (difference > 0x200 && difference < 0x800) {
                heading = (s16)D_801027BC + 0x200;
            } else if (difference > 0x800 && difference < 0xE00) {
                heading = (s16)D_801027BC - 0x200;
            }
            step = D_800DB1D4.unk14 >> 4;
            stepBits = (u32)(u16)step << 16;
            // Identical arms, as the target has them.
            if (difference) {
                heading = (0x800 - heading) & 0xFFF;
            } else {
                heading = (0x800 - heading) & 0xFFF;
            }
            difference = (s32)stepBits >> 16;
            if (difference < 4) {
                difference = 4;
            }
            camera->unk0.vy = func_800A8B20(heading, camera->unk0.vy, difference);
            break;
        }
        if (D_801028D4->unkC[D_801027C4] & 8) {
            pitch = 0x40;
        } else if (D_800DB1D4.unk12 > 8) {
            pitch = 0x80;
        } else {
            pitch = *(s16*)D_800C000C[D_801028D4->unk8[D_801027C4]].unk2 * 3;
        }
        pitch += 0x40;
        pitch -= camera->unk0.vx;
        if (pitch != 0) {
            step = camera->unk0.vx + (pitch > 0 ? 4 : -4);
            camera->unk0.vx = step;
        }
        camera->unk0.vz = 0;
        matrix = &D_801027F4;
        RotMatrix(&D_800FFAF4.unk0, matrix);
        point = &view->unk10;
        ApplyMatrixSV(matrix, &D_800FFAF4.unk8, point);
        D_801027F4.t[0] = -view->unk10.vx;
        D_801027F4.t[1] = 0x80 - view->unk10.vy;
        D_801027F4.t[2] = 0x140 - view->unk10.vz;
        view->unk10.vx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
        view->unk10.vy = (D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy;
        view->unk10.vz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;
        SetGeomOffset(0, 0);
        SetGeomScreen(0xA0);
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        gte_ldv0(point);
        gte_rtps();
        gte_stsxy(view);
        pitch = (s16)(view->unk0 >> 16);
        if (pitch < 0) {
            pitch = -pitch;
        } else if (pitch > 0x40) {
            pitch = (0x40 - pitch) * 2;
        } else {
            pitch = 0;
        }
        D_801027F4.t[1] += pitch;
    }
}

static inline void SnoboUpdateCameraHeading(SnoboCameraWork* work) {
    s32 heading;
    s32 difference;
    s16 step;

    switch (D_800BFF8C[(u8)D_800DB1D4.unkC]) {
    case 1:
        if (D_800DB1D4.unk14 > 0x80) {
            heading = ratan2(-D_800DB1D4.unk34.vx, -D_800DB1D4.unk34.vz) & 0xFFF;
        } else {
            heading = D_801027BC;
        }
        break;
    case 2:
        heading = D_801027BC;
        break;
    default:
        return;
    }
    if (((heading - D_801027BC) & 0xFFF) > 0x400 && ((heading - D_801027BC) & 0xFFF) < 0xC00) {
        heading = (heading + 0x800) & 0xFFF;
    }
    difference = (heading - D_801027BC) & 0xFFF;
    if (difference > 0x200 && difference < 0x800) {
        heading = D_801027BC + 0x200;
    } else if (difference > 0x800 && difference < 0xE00) {
        heading = D_801027BC - 0x200;
    }
    step = D_800DB1D4.unk14 >> 4;
    if (step < 4) {
        step = 4;
    }
    work->unk0.vy = func_800A8B20((0x800 - heading) & 0xFFF, work->unk0.vy, step);
}

void func_800A50B4(SnoboView* view, s32 mode) {
    s16 screenY;
    s32 courseHeading;
    s16 pitch;
    MATRIX* matrix;
    SVECTOR* point;
    SnoboCameraWork* work;
    SnoboCamera* camera;

    if (D_801027C4 < 0) {
        return;
    }
    work = &D_800FFAF4;
    camera = &D_800BFE90;
    if (mode == 1) {
        courseHeading = D_801027BC;
        D_800FFAF4.unk0.vy = func_800A8B20(((u16)D_800BFE90.unk2 - courseHeading) & 0xFFF, D_800FFAF4.unk0.vy, 0x40);
    } else {
        SnoboUpdateCameraHeading(work);
    }
    if (D_801028D4->unkC[D_801027C4] & 8) {
        pitch = 0x40;
    } else if (D_800DB1D4.unk12 > 8) {
        pitch = 0x80;
    } else {
        pitch = *(s16*)D_800C000C[D_801028D4->unk8[D_801027C4]].unk2 * 3;
    }
    pitch += camera->unk0;
    if (mode == 1 && (D_801027AC & 1)) {
        work->unk0.vx = pitch;
    } else {
        pitch -= work->unk0.vx;
        if (pitch != 0) {
            work->unk0.vx += pitch > 0 ? 4 : -4;
        }
    }
    work->unk0.vz = camera->unk4;
    matrix = &view->unk40;
    RotMatrix(&D_800FFAF4.unk0, matrix);
    point = &view->unk10;
    ApplyMatrixSV(matrix, &D_800FFAF4.unk8, point);
    view->unk40.t[0] = camera->unk8 - view->unk10.vx;
    view->unk40.t[1] = camera->unkA - view->unk10.vy;
    view->unk40.t[2] = camera->unkC - view->unk10.vz;
    view->unk10.vx = (D_800DB1D4.unk24.vx >> 12) - (u16)D_8010284C.vx;
    view->unk10.vy = (D_800DB1D4.unk24.vy >> 12) - (u16)D_8010284C.vy;
    view->unk10.vz = (D_800DB1D4.unk24.vz >> 12) - (u16)D_8010284C.vz;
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
    D_801027F4 = view->unk40;
}

extern s16 D_800BFFAC[];
extern u8 D_800D067C[];
extern SnoboPoint D_800D123C[];
void func_800A5508(SnoboView* view) {
    s16 point = D_800BFE80[D_801028E0];
    s32 heading = D_80102818;
    u16* entry = (u16*)&LIBGTE_CSTBL_rcossin_tbl[heading & 0xFFF];
    s32 sin = entry[0];
    s32 cos = entry[1];
    s32 step;
    SnoboSection* section;
    SVECTOR* position;
    SnoboPoint* origin;
    s16* m;

    m = (s16*)&view->unk40;
    m[0] = cos;
    m[1] = 0;
    m[2] = sin;
    m[3] = 0;
    m[4] = 0x1000;
    m[5] = 0;
    m[6] = -sin;
    m[7] = 0;
    m[8] = cos;
    step = D_800BFFAC[(D_801027C8 >> 1) % 6];
    section = &D_800C000C[D_800D067C[point]];
    position = &section->unk8[step];
    view->unk10.vx = position->vx;
    view->unk10.vy = position->vy;
    view->unk10.vz = position->vz - 0x80;
    ApplyMatrix(&view->unk40, &view->unk10, &view->unk20);
    origin = &D_800D123C[point];
    D_8010284C.vx = view->unk20.vx + origin->vx;
    D_8010284C.vy = view->unk20.vy + origin->vy;
    D_8010284C.vz = view->unk20.vz + origin->vz;
}

void func_800A56C4(SnoboView* view) {
    u16 heading = D_80102818;

    D_800FFAF4.unk8.vx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
    D_800FFAF4.unk8.vy = (D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy;
    D_800FFAF4.unk8.vz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;
    D_800FFAF4.unk0.vx = D_800BFE90.unk0;
    D_800FFAF4.unk0.vy = (D_800BFE90.unk2 - heading) & 0xFFF;
    D_800FFAF4.unk0.vz = D_800BFE90.unk4;
    RotMatrix(&D_800FFAF4.unk0, &view->unk40);
    ApplyMatrixSV(&view->unk40, &D_800FFAF4.unk8, &view->unk10);
    view->unk40.t[0] = D_800BFE90.unk8 - view->unk10.vx;
    view->unk40.t[1] = D_800BFE90.unkA - view->unk10.vy;
    view->unk40.t[2] = D_800BFE90.unkC - view->unk10.vz;
    D_801027F4 = view->unk40;
}

// Turns the view to look from D_8010284C at the player.
void func_800A5848(SnoboView* view) {
    s32 dx = (D_800DB1D4.unk24.vx >> 12) - D_8010284C.vx;
    s32 dz = (D_800DB1D4.unk24.vz >> 12) - D_8010284C.vz;

    view->unk10.vx = ratan2((D_800DB1D4.unk24.vy >> 12) - D_8010284C.vy, SquareRoot0(dx * dx + dz * dz));
    view->unk10.vy = -ratan2(dx, dz);
    view->unk10.vz = 0;
    RotMatrix(&view->unk10, &view->unk40);
    view->unk40.t[0] = 0;
    view->unk40.t[1] = 0x60;
    view->unk40.t[2] = 0;
    D_801027F4 = view->unk40;
}

extern SVECTOR D_800BFFB8[6];
extern CVECTOR D_800BFFE8[3];

void func_800A5964(MATRIX* matrix) {
    SVECTOR point;
    s32 otz;
    LINE_F2* line;
    SVECTOR* src;
    s32 i;

    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    line = (LINE_F2*)D_80102798;
    src = D_800BFFB8;
    for (i = 0; i < 3; i++, line++) {
        setLineF2(line);
        line->r0 = D_800BFFE8[i].r;
        line->g0 = D_800BFFE8[i].g;
        line->b0 = D_800BFFE8[i].b;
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
        addPrim(D_80102794, line);
    }
    D_80102798 = (u8*)line;
}

void func_800A5B3C(SnoboView* view, SVECTOR* points) {
    SnoboCourse* course = D_801028D4;
    SnoboSinCos* angle;
    SnoboPoint* position;
    u16 sine;
    u16 cosine;
    MATRIX* matrix;
    s32 heading;
    POLY_G3* triangle;

    view->unk0 = D_801027C4;
    heading = ((s16*)course->unk18)[view->unk0];
    angle = &LIBGTE_CSTBL_rcossin_tbl[heading & 0xFFF];
    sine = angle->sin;
    cosine = angle->cos;
    view->unk40.m[1][1] = 0x1000;
    view->unk40.m[0][1] = 0;
    view->unk40.m[1][0] = 0;
    view->unk40.m[1][2] = 0;
    view->unk40.m[2][1] = 0;
    view->unk40.m[0][2] = sine;
    view->unk40.m[2][0] = -sine;
    view->unk40.m[0][0] = cosine;
    view->unk40.m[2][2] = cosine;
    position = &course->unk1C[view->unk0];
    view->unk40.t[0] = position->vx - D_8010284C.vx;
    view->unk40.t[1] = position->vy - D_8010284C.vy;
    view->unk40.t[2] = position->vz - D_8010284C.vz;
    matrix = &view->unk40;
    gte_SetRotMatrix(&D_801027F4);
    gte_ldclmv(matrix);
    gte_rtir();
    gte_stclmv(matrix);
    gte_ldclmv(&view->unk40.m[0][1]);
    gte_rtir();
    gte_stclmv(&view->unk40.m[0][1]);
    gte_ldclmv(&view->unk40.m[0][2]);
    gte_rtir();
    gte_stclmv(&view->unk40.m[0][2]);
    gte_SetTransMatrix(&D_801027F4);
    gte_ldlv0(view->unk40.t);
    gte_rt();
    gte_stlvl(view->unk40.t);
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    triangle = (POLY_G3*)D_80102798;
    *(u32*)&triangle->tag = 0x06000000;
    PSYZ_TAG_WORD(triangle, 0x06000000);
    *(u32*)&triangle->r0 = 0x30F08080;
    *(u32*)&triangle->r1 = 0x0080F080;
    *(u32*)&triangle->r2 = 0x008080F0;
    gte_ldv3(&points[0], &points[1], &points[2]);
    gte_rtpt();
    gte_stsxy3(&triangle->x0, &triangle->x1, &triangle->x2);
    AddPrim(D_80102794 + 1, triangle);
    D_80102798 = (u8*)(triangle + 1);
}

// A background band: height below the horizon, extent, and two colour words.
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ u_long unk4;
    /* 0x8 */ u_long unk8;
} SnoboSkyBand;

extern SnoboSkyBand D_800BFFF4[2];

void func_800A5E80(void) {
    u_long* prim = (u_long*)D_80102798;
    OT_TYPE* ot = D_80102794 + 0xFFF;
    SnoboSkyBand* band;
    s16 x;
    s32 top;
    u32 yaw;
    u8 u;
    s32 page;
    s32 y;
    s32 bottom;
    s32 i;
    s32 mode;

    if (D_801028D4->unkC[D_801027C4] & 2) {
        SNOBO_TAG(prim, 0x03000000);
        prim[SNOBO_W(1)] = 0x6006203C;
        prim[SNOBO_W(2)] = 0xFF88FF60;
        prim[SNOBO_W(3)] = 0x00F00140;
        addPrim(ot, prim);
        D_80102798 = (u8*)(prim + SNOBO_N(4));
        return;
    }
    x = D_800FFAF4.unk0.vx;
    if (x >= 0x800) {
        x |= 0xF000;
    }
    top = -(x >> 2) - 0x40;
    yaw = 0x400 - (D_800FFAF4.unk0.vy >> 2);
    x = yaw & 0x3FF;
    u = x & 0xC0;
    page = x >> 8;
    x = -((yaw & 0x3F) + 0xA0);
    while (1) {
        SNOBO_TAG(prim, 0x04000000);
        prim[SNOBO_W(1)] = 0x65000000;
        prim[SNOBO_W(2)] = (top << 16) | (u16)x;
        prim[SNOBO_W(3)] = 0x78000000 | (u8)u;
        prim[SNOBO_W(4)] = 0x00600040;
        addPrim(ot, prim);
        prim += SNOBO_N(5);
        mode = 1;
        setlen(prim, mode);
        mode = GetGraphType();
        if (mode == 1 || GetGraphType() == 2) {
            prim[SNOBO_W(1)] = (page + 5) | 0xE1000800;
        } else {
            prim[SNOBO_W(1)] = (page + 5) | 0xE1000200;
        }
        addPrim(ot, prim);
        prim += SNOBO_N(2);
        x += 0x40;
        if (x >= 0xA0) {
            break;
        }
        u += 0x40;
        if ((u8)u == 0) {
            page = (page + 1) & 3;
        }
    }
    top += 0x60;
    band = D_800BFFF4;
    for (i = 1; i != -1; i--) {
        SNOBO_TAG(prim, 0x08000000);
        prim[SNOBO_W(1)] = prim[SNOBO_W(3)] = band->unk4;
        prim[SNOBO_W(5)] = prim[SNOBO_W(7)] = band->unk8;
        y = (top + band->unk0) << 16;
        prim[SNOBO_W(2)] = y | 0xFF60;
        prim[SNOBO_W(4)] = y | 0xA0;
        bottom = y + (band->unk2 << 16);
        prim[SNOBO_W(6)] = bottom | 0xFF60;
        prim[SNOBO_W(8)] = bottom | 0xA0;
        addPrim(ot, prim);
        prim += SNOBO_N(9);
        band++;
    }
    D_80102798 = (u8*)prim;
}

void func_800A61EC(s32 level, OT_TYPE* ot) {
    u_long* prim = (u_long*)D_80102798;

    level |= (level << 16) | (level << 8);
    SNOBO_TAG(prim, 0x03000000);
    prim[SNOBO_W(1)] = level | 0x62000000;
    prim[SNOBO_W(2)] = 0xFF88FF60;
    prim[SNOBO_W(3)] = 0x00F00140;
    AddPrim(ot, prim);
    prim += SNOBO_N(4);
    SetDrawMode((DR_MODE*)prim, 1, 0, getTPage(0, 1, 0, 0), NULL);
    AddPrim(ot, prim);
    D_80102798 = (u8*)(prim + SNOBO_N(3));
}

void func_800A62C4(s32 color, OT_TYPE* ot) {
    u_long* prim = (u_long*)D_80102798;

    SNOBO_TAG(prim, 0x03000000);
    prim[SNOBO_W(1)] = (color & 0xFFFFFF) | 0x61000000;
    prim[SNOBO_W(2)] = 0xFF88FF60;
    prim[SNOBO_W(3)] = 0x00F00140;
    AddPrim(ot, prim);
    D_80102798 = (u8*)(prim + SNOBO_N(4));
}

void func_800A637C(void);

void func_800A633C(void) {
    if (D_80102814 == 0 && D_8010281C == 0x116) {
        func_800A637C();
    }
}

extern s16 D_8010279C;
extern s16 D_8010279E;
extern s16 D_801027A0;
extern s16 D_801027A2;

// The three parts of the score: falls, time and D_801027C0.
void func_800A637C(void) {
    u32 time;
    s32 seconds;
    s32 value;
    s32 bonus;

    value = 30 - (s16)D_801027CC;
    if (value < 0) {
        value = 0;
    }
    D_8010279C = value;
    time = D_801028D8.unk0;
    seconds = ((time >> 16) & 0xF) + ((time >> 20) & 0xF) * 10 + ((time >> 24) & 0xF) * 60 + (time >> 28) * 3600;
    value = 30 - ((seconds - 0x78) >> 1);
    if (value > 30) {
        value = 30;
    } else if (value < 0) {
        value = 0;
    }
    D_8010279E = value;
    bonus = D_801027C0;
    if (bonus > 0x28) {
        bonus = 0x28;
    }
    D_801027A0 = bonus;
    D_80102814 = 1;
    D_801028F0 = 1;
    D_801027A2 = D_8010279C + value + bonus;
}

extern s32 (*D_800DB28C[])(u8* script);
void func_800A6B20(void);
void func_800A6480(void) {
    s32 i;
    u8* script;
    u8 opcode;

    // Dead if/else preserves the scan loop layout.
    if (D_800D71A6 != 0) {
        i = D_800FFC1C[0] * 3;
        i += D_800FFC20[0];
    } else {
        i = D_800FFC20[0] * 5;
        i -= D_800FFC1C[0];
    }
    for (i = 0; i < 4; i++) {
        if (D_800FFC1C[i] != 0 && D_800FFC20[i] != 0) {
            D_800FFC18 = D_800FFC24[i];
            D_800FFC20[i] = 0;
            D_800FFC1C[i] = 0;
            D_800D71A6 = 0;
            break;
        }
    }
    if (D_800D71A6 == 0) {
        while (1) {
            // The command table starts in the matrix's unused translation storage.
            script = ((u8 (*)[0x40][4])D_800D71BC.t)[(u8)D_800DB1D4.unkC][(s16)D_800FFC18];
            opcode = script[0];
            if (opcode >= 0xE) {
                break;
            }
            if (D_800DB28C[opcode](script) != 0) {
                break;
            }
        }
    }
    func_800A6B20();
}

s32 func_800A65A8(u8* script) { return 1; }

extern s16 D_800D71A8;

void func_800A6968(s32 step, s32 frames, s32 curve);

s32 func_800A65B0(u8* script) {
    D_800D71A8 = script[1];
    func_800A6968(0, script[2], script[3]);
    D_800FFC18++;
    return 1;
}

s32 func_800A6600(u8* script) {
    if (D_800FFC14 >= 3) {
        return 1;
    }
    D_800FFC0C[++D_800FFC14] = D_800FFC18 + 1;
    D_800FFC10[D_800FFC14] = script[1];
    D_800FFC18++;
    return 0;
}

s32 func_800A6690(u8* script) {
    if (D_800FFC14 <= 0) {
        return 1;
    }
    if (D_800FFC10[D_800FFC14] != 0) {
        D_800FFC10[D_800FFC14]--;
        D_800FFC18 = D_800FFC0C[D_800FFC14];
    } else {
        D_800FFC14--;
        D_800FFC18++;
    }
    return 0;
}

s32 func_800A671C(u8* script) {
    D_800FFC18 = script[1];
    return 0;
}

s32 func_800A6730(u8* script) {
    D_800FFC1C[script[1]] = 1;
    D_800FFC20[script[1]] = 0;
    D_800FFC24[script[1]] = script[2];
    D_800FFC18++;
    return 0;
}

s32 func_800A6788(u8* script) { return 1; }

s32 func_800A6790(u8* script) {
    D_800DB1D4.unkC = script[1];
    return 1;
}

s32 func_800A67A4(u8* script) {
    D_800DB1D4.unk34.vy = -script[1] << 8;
    D_800DB1D4.unk34.pad = 0x1000;
    D_800DB1D4.unk12 = 1;
    D_800FFC18++;
    return 0;
}

s32 func_800A67EC(u8* script) {
    u16 pad = D_801027AC;

    if (script[2] != 0) {
        pad = ~pad;
    }
    if (pad & D_800DB2C4[script[1]]) {
        D_800FFC18++;
        return 0;
    }
    return 1;
}

s32 func_800A6854(u8* script) {
    if (D_800FFC28) {
        D_800FFC18 = script[D_800FFC28];
    } else {
        D_800FFC18++;
    }
    return 0;
}

s32 func_800A6898(u8* script) {
    D_800FFC1C[script[1]] = 0;
    D_800FFC18++;
    return 0;
}

s32 func_800A68C8(u8* script) {
    D_800FFC2C = script[1];
    D_800FFC18++;
    return 0;
}

s32 func_800A68F0(u8* script) {
    g_AkaoCmd.opcode = script[1] + 0x27;
    g_AkaoCmd.params[0] = script[3];
    g_AkaoCmd.params[1] = D_800DB2D4[script[2]];
    AkaoExec();
    D_800FFC18++;
    return 0;
}

typedef struct {
    /* 0x00 */ s16 vx;
    /* 0x02 */ s16 vy;
    /* 0x04 */ s16 vz;
} SnoboAngles; // size:0x6

extern s32 D_800D39E4[][0x1D];
extern SnoboAngles D_800D6EE8[];
extern s32 (*D_800D71AC[])(s32 t);
extern SVECTOR D_800FFB04;
extern SVECTOR D_800FFB0C;
extern s16 D_800FFB14[];
extern s16 D_800FFB88[];
extern s32 (*D_800FFBFC)(s32 t);
extern s16 D_800FFC00;
extern SVECTOR D_80102840;
extern s16 D_80102860[];

void func_800A6AF8(s32* dst, s32* src);

// Starts the move to pose D_800D71A8 over a number of frames. A step other
// than 0 selects the next or the previous pose first.
void func_800A6968(s32 step, s32 frames, s32 curve) {
    s32* src;
    s32* dst;
    s32 i;

    if (step != 0) {
        D_800D71A8 += step;
        if (D_800D71A8 < 0) {
            D_800D71A8 = 0x74;
        }
        if (D_800D71A8 >= 0x75) {
            D_800D71A8 = 0;
        }
    }
    func_800A6AF8((s32*)D_800FFB14, (s32*)D_80102860);
    src = D_800D39E4[D_800D71A8];
    dst = (s32*)D_800FFB88;
    for (i = 0x1C; i != -1; i--) {
        *dst++ = *src++;
    }
    D_800FFB04 = D_80102840;
    D_800FFB0C.vx = D_800D6EE8[D_800D71A8].vx;
    D_800FFB0C.vy = D_800D6EE8[D_800D71A8].vy;
    D_800FFB0C.vz = D_800D6EE8[D_800D71A8].vz;
    D_800FFC00 = frames;
    D_800D71A6 = frames;
    D_800FFBFC = D_800D71AC[curve];
}

void func_800A6AF8(s32* dst, s32* src) {
    s32 count = 0x1D;

    while (--count != -1) {
        *dst++ = *src++;
    }
}

void func_800A6B20(void) {
    s16* from;
    s16* to;
    s16* dst;
    s32 count;
    s32 t;

    if (D_800D71A6 != 0) {
        D_800D71A6--;
        t = D_800FFBFC(((D_800FFC00 - D_800D71A6) << 12) / D_800FFC00);
        if (t < 0) {
            t = 0;
        } else if (t > 0x1000) {
            t = 0x1000;
        }
        from = D_800FFB14;
        to = D_800FFB88;
        dst = D_80102860;
        count = 0x39;
        while (--count != -1) {
            *dst++ = *from + (((*to - *from) * t) >> 12);
            from++;
            to++;
        }
        from = &D_800FFB04.vx;
        to = &D_800FFB0C.vx;
        dst = &D_80102840.vx;
        count = 3;
        while (--count != -1) {
            *dst++ = *from + (((*to - *from) * t) >> 12);
            from++;
            to++;
        }
    }
}

s32 func_800A6C78(s32 t) { return t; }

s32 func_800A6C80(s32 t) { return (rsin((t >> 2) * 2 - 0x400) + 0x1000) >> 1; }

s32 func_800A6CB0(s32 t) { return 0x1000 - rsin((t >> 2) + 0x400); }

s32 func_800A6CDC(s32 t) { return -rsin((t >> 2) + 0x800); }

void func_800A6D04(void) {
    D_800D71A6 = 0;
    D_800FFC04 = 0;
    D_800FFC08 = 0x7F;
}

void func_800A6D28(SVECTOR* position, SnoboView* view, s32 update, s32 draw) {
    s32 enter;
    s32 i;
    s16* state;
    SnoboSinCos* entry;
    s16 sin;
    s16 cos;

    if (update) {
        if (!(D_800DB1D4.unkC & 0x8000)) {
            D_800FFC18 = 0;
            D_800FFC14 = 0;
            D_800FFC28 = 0;
            D_800FFC2C = 0;
            D_800D71A6 = 0;
            D_800DB1D4.unk0 = 0;
            for (i = 0; i < 4; i++) {
                D_800FFC1C[i] = 0;
                D_800FFC20[i] = 0;
            }
            enter = 1;
            state = &D_800DB1D4.unkC;
            D_800DB1D4.unkE = 0;
            *state |= 0x8000;
        } else {
            enter = 0;
        }
        D_800DB2E4[(u8)D_800DB1D4.unkC](&D_800DB1D4, enter, view);
        D_800DB1D4.unkE++;
        func_800A8CB4(&D_800DB1D4);
    }
    RotMatrixYXZ((SVECTOR*)&D_800DB1D4.unk64, &view->unk40);
    entry = &LIBGTE_CSTBL_rcossin_tbl[D_800DB1D4.unk76 & 0xFFF];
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
    MulMatrix0(&view->unk40, &D_800D71BC, &D_800DB1D4.unk98);
    D_800DB1D4.unk98.t[0] = position->vx;
    D_800DB1D4.unk98.t[1] = position->vy;
    D_800DB1D4.unk98.t[2] = position->vz;
    func_800A8E20(&D_800DB1D4.unk98, &D_801027F4);
    if (draw) {
        func_800A6F2C(view);
    }
}

void func_800A6F2C(SnoboView* view) {
    s16 height = (D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12;
    s16 limit;
    MATRIX* matrix;
    SnoboSinCos* angle;
    u16 sine;
    u16 cosine;
    SnoboTmdEntry* model;

    if (D_800DB1D0 != 0) {
        if (height <= 0) {
            D_800DB1D0 = 0;
        }
    } else {
        limit = D_800DB364[(u8)D_800DB1D4.unkC];
        if (limit != 0 && limit < height) {
            D_800DB1D0 = 1;
        }
    }
    if (D_800DB1D0 != 0) {
        matrix = &view->unk40;
        RotMatrixYXZ((SVECTOR*)&D_800DB1D4.unk5C, matrix);
        angle = &LIBGTE_CSTBL_rcossin_tbl[D_800DB1D4.unk76 & 0xFFF];
        sine = angle->sin;
        cosine = angle->cos;
        view->unk40.m[0][1] = 0;
        view->unk40.m[1][0] = 0;
        view->unk40.m[1][1] = 0x1000;
        view->unk40.m[1][2] = 0;
        view->unk40.m[2][1] = 0;
        view->unk40.m[0][2] = sine;
        view->unk40.m[0][0] = cosine;
        view->unk40.m[2][0] = -sine;
        view->unk40.m[2][2] = cosine;
        view->unk40.t[0] = D_800DB1D4.unk98.t[0];
        view->unk40.t[1] = (D_800DB1D4.unk18 >> 12) - D_8010284C.vy;
        view->unk40.t[2] = D_800DB1D4.unk98.t[2];
        gte_SetRotMatrix(&D_801027F4);
        gte_ldclmv(matrix);
        gte_rtir();
        gte_stclmv(matrix);
        gte_ldclmv(&view->unk40.m[0][1]);
        gte_rtir();
        gte_stclmv(&view->unk40.m[0][1]);
        gte_ldclmv(&view->unk40.m[0][2]);
        gte_rtir();
        gte_stclmv(&view->unk40.m[0][2]);
        gte_SetTransMatrix(&D_801027F4);
        gte_ldlv0(view->unk40.t);
        gte_rt();
        gte_stlvl(view->unk40.t);
        model = &D_80101194[D_80102954++];
        model->unk0 = view->unk40;
        model->unk22 = 0x110;
        model->unk24 = 3;
        model->unk20 = 0;
        model->unk28 = 2;
    }
}

void func_800A7284(SnoboPlayer* player, s32 enter) {
    if (enter) {
        D_800DB1D4.unk90 = 0;
        D_800DB1D4.unk8E = 0;
        D_800DB1D4.unk8C = 0;
    }
    func_800A6480();
}

void func_800A72C0(SnoboPlayer* player) {
    player->unk72 = 0;
    player->unk66 = 0;
    D_800FFC28 = player->unk14 < 0x100;
    func_800A6480();
    if ((D_801027B8 & 0x40) && player->unk12 < 8) {
        player->unkC = func_800A79BC(player);
    } else if (D_801027AC & 0x8000) {
        if (player->unk14 > 0x20) {
            player->unkC = 0x11;
        } else {
            player->unk76 -= 0x20;
        }
    } else if (D_801027AC & 0x2000) {
        if (player->unk14 > 0x20) {
            player->unkC = 0x12;
        } else {
            player->unk76 += 0x20;
        }
    } else if ((D_801027AC & 0x4080) && player->unk14 > 0x100) {
        player->unkC = 0x16;
    } else if (player->unk14 < 0x100 && (D_801027AC & 0x1000)) {
        player->unkC = 2;
    }
    func_800A884C(player);
}

void func_800A7A4C(SnoboPlayer* player, s32 turn, SnoboView* view);
s32 func_800A7BA0(SnoboPlayer* player);
void func_800A87A0(s16* from, s16* to, s16* fromTail, s16* toTail, s32 t);

void func_800A7404(SnoboPlayer* player, s32 enter, SnoboView* view) {
    s32* src;
    s32* dst;
    s32 i;
    s32 target;
    s32 step;

    if (enter) {
        player->unk72 = 0;
        player->unk10 = 0;
        player->unkA = 0;
        dst = (s32*)D_800FFB14;
        src = D_800D39E4[65];
        for (i = 0x1C; i != -1; i--) {
            *dst++ = *src++;
        }
        D_800FFB04 = D_80102840;
    }
    if (D_801027AC & 0x8000) {
        target = (D_801027AC & 0xC) ? 0x80 : 0x20;
    } else {
        target = 0;
    }
    step = (D_801027AC & 0xC) ? 2 : 1;
    if (target == 0) {
        step *= 2;
    }
    if (player->unk10 < target) {
        player->unk10 += step;
        if (target < player->unk10) {
            player->unk10 = target;
        }
    } else if (target < player->unk10) {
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
    func_800A87A0(D_800FFB14, (s16*)D_800D39E4[21], &D_800FFB04.vx, &D_800D6EE8[21].vx, target << 7);
    if (player->unk10 > 0x20) {
        player->unkA += player->unk10 >> 5;
    } else if (player->unkA != 0) {
        player->unkA--;
    }
    func_800A7A4C(player, -player->unk10, view);
    func_800A884C(player);
    if (func_800A7BA0(player)) {
        player->unkC = 0x17;
    } else if ((D_801027B8 & 0x40) && player->unk12 < 8) {
        player->unkC = func_800A79BC(player);
    } else if (player->unk10 == 0) {
        player->unkC = (D_801027AC & 0x2000) ? 0x12 : 1;
    } else if ((D_801027AC & 0x4080) && player->unk14 > 0x100) {
        player->unkC = 0x16;
    } else if (player->unk14 < 0x100 && (D_801027AC & 0x1000)) {
        player->unkC = 2;
    }
}

void func_800A76E4(SnoboPlayer* player, s32 enter, SnoboView* view) {
    s32* src;
    s32* dst;
    s32 i;
    s32 target;
    s32 step;

    if (enter) {
        player->unk72 = 0;
        player->unk10 = 0;
        player->unkA = 0;
        dst = (s32*)D_800FFB14;
        src = D_800D39E4[65];
        for (i = 0x1C; i != -1; i--) {
            *dst++ = *src++;
        }
        D_800FFB04 = D_80102840;
    }
    if (D_801027AC & 0x2000) {
        target = (D_801027AC & 0xC) ? 0x80 : 0x20;
    } else {
        target = 0;
    }
    step = (D_801027AC & 0xC) ? 2 : 1;
    if (target == 0) {
        step *= 2;
    }
    if (player->unk10 < target) {
        player->unk10 += step;
        if (target < player->unk10) {
            player->unk10 = target;
        }
    } else if (target < player->unk10) {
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
    func_800A87A0(D_800FFB14, (s16*)D_800D39E4[20], &D_800FFB04.vx, &D_800D6EE8[20].vx, target << 7);
    if (player->unk10 > 0x20) {
        player->unkA += player->unk10 >> 5;
    } else if (player->unkA != 0) {
        player->unkA--;
    }
    func_800A7A4C(player, player->unk10, view);
    func_800A884C(player);
    if (func_800A7BA0(player)) {
        player->unkC = 0x18;
    } else if ((D_801027B8 & 0x40) && player->unk12 < 8) {
        player->unkC = func_800A79BC(player);
    } else if (player->unk10 == 0) {
        player->unkC = (D_801027AC & 0x8000) ? 0x11 : 1;
    } else if ((D_801027AC & 0x4080) && player->unk14 > 0x100) {
        player->unkC = 0x16;
    } else if (player->unk14 < 0x100 && (D_801027AC & 0x1000)) {
        player->unkC = 2;
    }
}

s32 func_800A79BC(SnoboPlayer* player) {
    if (player->unk14 > 0x400 && ((D_801028EC & 8) || (D_801028D4->unkC[D_801027C4] & 1))) {
        return 6;
    }
    if (D_801027AC & 0x8000) {
        return 5;
    }
    if (D_801027AC & 0x2000) {
        return 4;
    }
    return 3;
}

void func_800A7A4C(SnoboPlayer* player, s32 turn, SnoboView* view) {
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

s32 func_800A7BA0(SnoboPlayer* player) { return (0x8C - ((player->unk14 * player->unk14) >> 16)) < player->unk10; }

void func_800A7BC8(SnoboPlayer* player) {
    player->unk66 = 0;
    func_800A6480();
    func_800A884C(player);
}

void func_800A7BFC(SnoboPlayer* player) {
    player->unk66 = 0;
    func_800A6480();
    func_800A884C(player);
}

int rand(void);

void func_800A7C30(SnoboPlayer* player, s32 enter, SnoboView* view) {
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
        player->unk34.vx >>= 1;
        player->unk34.vz >>= 1;
        D_801027CC++;
    }
    if (D_801027AC & 0x8000) {
        turn = -((rand() & 0xF) + 4);
    } else if (D_801027AC & 0x2000) {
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
    func_800A6480();
    func_800A884C(player);
}

void func_800A7D90(SnoboPlayer* player, s32 enter, SnoboView* view) {
    s16 turn;

    if (enter) {
        player->unk72 = 1;
    }
    if (D_800FFC2C != 0) {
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
        D_800FFC2C--;
    }
    turn = 0x20 - (player->unk14 >> 4);
    if (D_801027AC & 0x8000) {
        turn = -turn;
    } else {
        s16 mask = -((u32)(D_801027AC & 0x2000) != 0);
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
    D_800FFC28 = player->unk14 >= 0x100 || !(D_801027AC & 0x1000);
    func_800A6480();
    if ((u8)player->unkC != 2) {
        player->unk72 = 0;
    }
}

void func_800A7F7C(SnoboPlayer* player, s32 enter) {
    if (enter) {
        player->unk34.vx = 0;
        player->unk34.vz = 0;
        D_800FFC28 = D_800FFC30;
        player->unk0 |= 1;
    }
    func_800A6480();
    if (D_800FFC2C != 0) {
        player->unk76 = func_800A8B20((s16)D_801027BC, player->unk76, 0x10);
    }
}

void func_800A7FFC(SnoboPlayer* player, s32 enter) {
    if (enter) {
        player->unk34.vz = 0;
        player->unk34.vx = 0;
        player->unk0 |= 1;
    }
    D_800FFC28 = ((u32)D_801027AC >> 12) & 1;
    func_800A6480();
}

extern s16 D_800D4280[];
extern s16 D_800D6F5A[];
void func_800A87A0(s16* from, s16* to, s16* fromTail, s16* toTail, s32 t);
void func_800A8050(SnoboPlayer* player, s32 enter) {
    s32 lean;
    s32 target;
    if (enter) {
        player->unk4 = 0;
        player->unk10 = 0;
        player->unk72 = 4;
    }
    lean = player->unk10;
    target = 0;
    if (D_801027AC & 0x4080) {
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
    func_800A87A0(D_800D4280, &D_800D4280[0x137C], D_800D6F5A, &D_800D6F5A[0x102], -rsin(lean * 0x20 + 0x800));
    if (player->unk12 == 0) {
        player->unk34.vx -= player->unk34.vx >> 5;
        player->unk34.vz -= player->unk34.vz >> 5;
        func_800A884C(player);
    }
    if (player->unk10 == 0) {
        player->unkC = 1;
        player->unk72 = 0;
    }
}

void func_800A815C(SnoboPlayer* player, s32 enter, SnoboView* view) {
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
        D_801027CC++;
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
    func_800A848C(player, view);
}

void func_800A82F4(SnoboPlayer* player, s32 enter, SnoboView* view) {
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
        D_801027CC++;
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
    func_800A848C(player, view);
}

void func_800A848C(SnoboPlayer* player, SnoboView* view) {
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
        D_800FFC20[1] = 1;
    }
    player->unk76 += player->unk6;
    func_800A6480();
}

void func_800A8554(SnoboPlayer* player, s32 enter) {
    if (enter) {
        if ((u8)player->unkC == 0xC) {
            player->unk34.vx = -player->unk34.vx;
            player->unk34.vz = -player->unk34.vz;
        }
        player->unk66 = 0;
        player->unk72 = 0;
        player->unk34.vx >>= 1;
        player->unk34.vz >>= 1;
        D_801027CC += 2;
        D_800FFC30 = player->unk14 > 0x500 ? ((u32)D_80102958 % 3) + 1 : 0;
    }
    if (D_800FFC2C != 0) {
        func_800A86A4(player);
    }
    func_800A6480();
    func_800A884C(player);
}

void func_800A864C(SnoboPlayer* player, s32 enter) {
    if (enter) {
        player->unk66 = 0;
        D_801027CC++;
    }
    func_800A86A4(player);
    func_800A6480();
    func_800A884C(player);
}

void func_800A86A4(SnoboPlayer* player) {
    if (player->unk12 < 5) {
        player->unk34.vx -= player->unk34.vx >> 5;
        player->unk34.vz -= player->unk34.vz >> 5;
        if (player->unk14 < 0x180) {
            player->unk72 = 3;
        }
        if ((D_800FFC28 == 0 && player->unk14 < 0x100) || player->unkE > 0xF0) {
            player->unk72 = 0;
            D_800FFC28 = 1;
        }
    }
}

void func_800A8740(SnoboPlayer* player) {
    func_800A6480();
    if (D_800FFC2C != 0 && (D_801027AC & 0x1000)) {
        player->unkC = 2;
    }
}

void func_800A8798(void) {}

extern s16 D_80102860[];
extern SVECTOR D_80102840;
void func_800A87A0(s16* from, s16* to, s16* fromTail, s16* toTail, s32 t) {
    s16* dst = D_80102860;
    s32 count = 0x39;
    while (--count != -1) {
        *dst++ = *from + (((*to - *from) * t) >> 12);
        from++;
        to++;
    }
    from = fromTail;
    to = toTail;
    dst = &D_80102840.vx;
    count = 3;
    while (--count != -1) {
        *dst++ = *from + (((*to - *from) * t) >> 12);
        from++;
        to++;
    }
}

void func_800A884C(SnoboPlayer* player) {
    if (player->unk14 >= 0x80) {
        player->unk76 = func_800A8B20(ratan2(player->unk34.vx, player->unk34.vz) + 0x800, player->unk76, 0x10);
    }
}

void func_800A88A8(SnoboPlayer* player, SnoboView* view) {
    s32 speedX;
    s32 speedZ;
    s32 value;
    s32 pushX;
    s32 pushZ;
    s32 square;
    s32 x;
    s32 z;

    if (!(player->unk0 & 1)) {
        if (player->unk12 <= 0) {
            value = player->unk6C >> player->unk72;
            speedX = player->unk34.vx;
            if ((value ^ speedX) < 0) {
                pushX = speedX + value;
            } else {
                pushX = speedX + (value - (value * player->unk14) / 0x800);
            }
            player->unk34.vx = pushX;
            value = player->unk70 >> player->unk72;
            speedZ = player->unk34.vz;
            if ((value ^ speedZ) < 0) {
                pushZ = speedZ + value;
            } else {
                pushZ = speedZ + (value - (value * player->unk14) / 0x800);
            }
            player->unk34.vz = pushZ;
            if (((u8)player->unkC < 3 || (u8)player->unkC > 6) && (D_801028EC & 8)) {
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

void func_800A8A80(SnoboPlayer* player) {
    player->unk34.vy += player->unk34.pad;
    player->unk24.vy += player->unk34.vy;
    if (player->unk1C >= 0 && player->unk24.vy > player->unk18) {
        player->unk24.vy = player->unk18;
        player->unk34.pad = player->unk34.vy;
        player->unk34.vy = 0;
        player->unk12 = 0;
        D_800FFC20[0] = 1;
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

s32 func_800A8B20(s32 target, s32 angle, s32 step) {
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

void func_800A8B68(SnoboPlayer* player, s32 angle) {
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
    next = D_800DB3A4[index];
    switch (next) {
    case 0xFF:
        return;
    case 0xFE:
        func_800A1300(3, 0x135, 0);
        player->unk34.vx -= player->unk34.vx >> 2;
        player->unk34.vz -= player->unk34.vz >> 2;
        return;
    case 8:
        if ((s16)(D_801027C8 % 12) > 6) {
            next++;
        }
        break;
    }
    func_800A1300(3, 0xEF, 0);
    player->unkC = next;
}

extern s16 D_800DB4C4[];

void func_800A8CB4(SnoboPlayer* player) {
    s16 sound = 0;
    s16 volume;

    if (player->unk12 < 9) {
        sound = D_800DB4C4[(u8)player->unkC];
        if (sound == 0xED && (D_801028EC & 4)) {
            sound = 0x105;
        }
    }
    if (sound != D_800FFC04) {
        D_800FFC04 = sound;
        if (sound == 0) {
            g_AkaoCmd.opcode = 0xA4;
            D_800FFC08 = 0;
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
        if (volume != D_800FFC08) {
            D_800FFC08 = volume;
            g_AkaoCmd.opcode = 0xA0;
            g_AkaoCmd.params[0] = volume;
            AkaoExec();
        }
    }
}

void func_800A8E20(MATRIX* model, MATRIX* view) {
    // As in SNOBO2, retail retains local transform storage beside the scratchpad.
    MATRIX matrix;
    VECTOR translation;
    SnoboPoseWork* work = (SnoboPoseWork*)0x1F800000;
    SnoboJoint* joint;
    SnoboJoint* hierarchy;
    SnoboJoint* chain;
    SnoboRotation* jointRotation;
    MATRIX* viewMatrix;
    MATRIX* jointMatrix;
    u16 ySine;
    u16 yCosine;
    SnoboRotation* rotation;
    s16* pose;
    SnoboSinCos* angle;
    u16 sine;
    u16 cosine;
    s32 rotationCount;
    s32 jointCount;
    s32 positionCount;
    s32 pointCount;
    SnoboModelPart* pointPart;
    s32 partCount;
    s16* first;
    s16* second;
    s32 rotationParent;
    s32 positionParent;
    s32 pointParent;
    SVECTOR* position;
    SVECTOR* accumulatedPosition;
    SVECTOR* point;
    SVECTOR* modelPoint;
    SnoboModelPart* part;
    SnoboRotation* source;
    SnoboTmdEntry* entry;
    s16 index;

    rotation = work->rotations;
    pose = D_80102860;
    joint = D_800DB504;
    for (rotationCount = 18; rotationCount != -1; rotationCount--) {
        first = (s16*)&LIBGTE_CSTBL_rcossin_tbl[pose[2] & 0xFFF];
        sine = first[0];
        cosine = first[1];
        work->rotation.m[0][2] = 0;
        work->rotation.m[1][2] = 0;
        work->rotation.m[2][0] = 0;
        work->rotation.m[2][1] = 0;
        work->rotation.m[2][2] = 0x1000;
        work->rotation.m[0][0] = cosine;
        work->rotation.m[0][1] = -sine;
        work->rotation.m[1][0] = sine;
        work->rotation.m[1][1] = cosine;
        second = (s16*)&LIBGTE_CSTBL_rcossin_tbl[pose[0] & 0xFFF];
        first = (s16*)&work->rotation;
        sine = second[0];
        cosine = second[1];
        second = (s16*)&work->axis;
        work->axis.m[0][0] = 0x1000;
        work->axis.m[0][1] = 0;
        work->axis.m[0][2] = 0;
        work->axis.m[1][0] = 0;
        work->axis.m[2][0] = 0;
        work->axis.m[1][1] = cosine;
        work->axis.m[1][2] = -sine;
        work->axis.m[2][1] = sine;
        work->axis.m[2][2] = cosine;
        gte_SetRotMatrix(first);
        gte_ldclmv(second);
        gte_rtir();
        gte_stclmv(first);
        gte_ldclmv(&work->axis.m[0][1]);
        gte_rtir();
        gte_stclmv(&work->rotation.m[0][1]);
        gte_ldclmv(&work->axis.m[0][2]);
        gte_rtir();
        gte_stclmv(&work->rotation.m[0][2]);
        angle = &LIBGTE_CSTBL_rcossin_tbl[pose[1] & 0xFFF];
        ySine = angle->sin;
        yCosine = angle->cos;
        work->axis.m[0][1] = 0;
        work->axis.m[1][0] = 0;
        work->axis.m[1][1] = 0x1000;
        work->axis.m[1][2] = 0;
        work->axis.m[2][1] = 0;
        work->axis.m[0][2] = ySine;
        work->axis.m[0][0] = yCosine;
        work->axis.m[2][0] = -ySine;
        work->axis.m[2][2] = yCosine;
        gte_SetRotMatrix(first);
        gte_ldclmv(second);
        gte_rtir();
        gte_stclmv(first);
        gte_ldclmv(&work->axis.m[0][1]);
        gte_rtir();
        gte_stclmv(&work->rotation.m[0][1]);
        gte_ldclmv(&work->axis.m[0][2]);
        gte_rtir();
        gte_stclmv(&work->rotation.m[0][2]);
        gte_SetRotMatrix(&joint->unk14);
        gte_ldclmv(first);
        gte_rtir();
        gte_stclmv(first);
        gte_ldclmv(&work->rotation.m[0][1]);
        gte_rtir();
        gte_stclmv(&work->rotation.m[0][1]);
        gte_ldclmv(&work->rotation.m[0][2]);
        gte_rtir();
        gte_stclmv(&work->rotation.m[0][2]);
        gte_SetRotMatrix(first);
        gte_ldclmv(&joint->unk28);
        gte_rtir();
        gte_stclmv(rotation);
        gte_ldclmv(&joint->unk28.m[0][1]);
        gte_rtir();
        gte_stclmv(&rotation->m[0][1]);
        gte_ldclmv(&joint->unk28.m[0][2]);
        gte_rtir();
        gte_stclmv(&rotation->m[0][2]);
        rotation++;
        pose += 3;
        joint++;
    }
    hierarchy = D_800DB504;
    jointRotation = work->rotations;
    position = work->positions;
    work->offset.vy = 0;
    work->offset.vx = 0;
    work->view.t[2] = 0;
    work->view.t[1] = 0;
    work->view.t[0] = 0;
    gte_SetTransMatrix(&work->view);
    jointCount = 18;
    jointMatrix = &work->view;
    for (; jointCount != -1; jointCount--) {
        rotationParent = hierarchy->unk14.unk12;
        if (rotationParent >= 0) {
            gte_SetRotMatrix(&work->rotations[rotationParent]);
            gte_ldclmv(jointRotation);
            gte_rtir();
            gte_stclmv(jointRotation);
            gte_ldclmv(&jointRotation->m[0][1]);
            gte_rtir();
            gte_stclmv(&jointRotation->m[0][1]);
            gte_ldclmv(&jointRotation->m[0][2]);
            gte_rtir();
            gte_stclmv(&jointRotation->m[0][2]);
        }
        if (!hierarchy->unk3C) {
            gte_SetRotMatrix(jointRotation);
            gte_ldclmv(hierarchy);
            gte_rtir();
            gte_stclmv(jointMatrix);
            gte_ldclmv(&hierarchy->unk0.m[0][1]);
            gte_rtir();
            gte_stclmv(&work->view.m[0][1]);
            gte_ldclmv(&hierarchy->unk0.m[0][2]);
            gte_rtir();
            gte_stclmv(&work->view.m[0][2]);
            gte_SetRotMatrix(jointMatrix);
            work->offset.vz = hierarchy->unk28.unk12;
            gte_ldv0(&work->offset);
            gte_rt();
            gte_stlvnl(&work->vector);
            position->vx = work->vector.vx >> 3;
            position->vy = work->vector.vy >> 3;
            position->vz = work->vector.vz >> 3;
        }
        hierarchy++;
        jointRotation++;
        position++;
    }
    chain = D_800DB504;
    accumulatedPosition = work->positions;
    for (positionCount = 18; positionCount != -1; positionCount--) {
        positionParent = chain->unk0.unk12;
        if (positionParent >= 0) {
            SVECTOR* parentPosition = &work->positions[positionParent];
            accumulatedPosition->vx += parentPosition->vx;
            accumulatedPosition->vy += parentPosition->vy;
            accumulatedPosition->vz += parentPosition->vz;
        }
        chain++;
        accumulatedPosition++;
    }
    gte_SetRotMatrix(model);
    gte_ldv0(&D_80102840);
    gte_rtv0();
    gte_stlvnl(&work->vector);
    work->vector.vy -= 0x371;
    work->rotation.m[0][0] = model->m[0][0];
    work->rotation.m[1][0] = model->m[1][0];
    work->rotation.m[2][0] = model->m[2][0];
    work->rotation.m[0][1] = -model->m[0][1];
    work->rotation.m[1][1] = -model->m[1][1];
    work->rotation.m[2][1] = -model->m[2][1];
    work->rotation.m[0][2] = -model->m[0][2];
    work->rotation.m[1][2] = -model->m[1][2];
    work->rotation.m[2][2] = -model->m[2][2];
    gte_SetRotMatrix(&work->rotation);
    work->view.t[0] = (work->vector.vx >> 4) + model->t[0];
    work->view.t[1] = (work->vector.vy >> 4) + model->t[1];
    work->view.t[2] = (work->vector.vz >> 4) + model->t[2];
    gte_SetTransMatrix(&work->view);
    point = work->points;
    pointPart = D_800DB9C4;
    for (pointCount = 14; pointCount != -1; pointCount--) {
        pointParent = pointPart->unk6;
        if (pointParent >= 0) {
            gte_ldv0(&work->positions[pointParent]);
            gte_rt();
            gte_stlvnl(&work->vector);
            point->vx = work->vector.vx;
            point->vy = work->vector.vy;
            point->vz = work->vector.vz;
        } else {
            point->vx = work->view.t[0];
            point->vy = work->view.t[1];
            point->vz = work->view.t[2];
        }
        pointPart++;
        point++;
    }
    modelPoint = work->points;
    part = D_800DB9C4;
    work->view = *view;
    gte_SetRotMatrix(&work->view);
    gte_ldclmv(model);
    gte_rtir();
    gte_stclmv(&work->modelView);
    gte_ldclmv(&model->m[0][1]);
    gte_rtir();
    gte_stclmv(&work->modelView.m[0][1]);
    gte_ldclmv(&model->m[0][2]);
    gte_rtir();
    gte_stclmv(&work->modelView.m[0][2]);
    partCount = 14;
    viewMatrix = &work->view;
    for (; partCount != -1; partCount--) {
        gte_SetRotMatrix(viewMatrix);
        gte_SetTransMatrix(viewMatrix);
        gte_ldv0(modelPoint);
        gte_rt();
        gte_stlvnl(work->result.t);
        source = &work->rotations[part->unk4];
        work->result.m[0][0] = source->m[0][0];
        work->result.m[0][1] = -source->m[0][1];
        work->result.m[0][2] = -source->m[0][2];
        work->result.m[1][0] = -source->m[1][0];
        work->result.m[1][1] = source->m[1][1];
        work->result.m[1][2] = source->m[1][2];
        work->result.m[2][0] = -source->m[2][0];
        work->result.m[2][1] = source->m[2][1];
        work->result.m[2][2] = source->m[2][2];
        gte_SetRotMatrix(&work->modelView);
        gte_ldclmv(&work->result);
        gte_rtir();
        gte_stclmv(&work->result);
        gte_ldclmv(&work->result.m[0][1]);
        gte_rtir();
        gte_stclmv(&work->result.m[0][1]);
        gte_ldclmv(&work->result.m[0][2]);
        gte_rtir();
        gte_stclmv(&work->result.m[0][2]);
        modelPoint++;
        index = D_80102954++;
        entry = &D_80101194[index];
        entry->unk0 = work->result;
        entry->unk20 = 0;
        entry->unk22 = part->unk0;
        entry->unk24 = part->unk2;
        entry->unk28 = 0;
        part++;
    }
}

void func_800A9DB4(void) { SetDrawMode(&D_800FFC34, 1, 0, GetTPage(0, 0, 0x180, 0x100), NULL); }

SnoboClock func_800A9DFC(SnoboClock clock) {
    u32 digit;
    u32 carry;

    digit = clock.digits.digit0 + 7;
    if (digit >= 10) {
        digit -= 10;
        carry = 7;
    } else {
        carry = 6;
    }
    clock.digits.digit0 = digit;
    digit = clock.digits.digit1 + carry;
    if (digit >= 10) {
        digit -= 10;
        carry = 2;
    } else {
        carry = 1;
    }
    clock.digits.digit1 = digit;
    clock.digits.digit2 += carry;
    if (clock.digits.digit2 >= 10) {
        clock.digits.digit2 -= 10;
        clock.digits.digit3++;
        if (clock.digits.digit3 >= 10) {
            clock.digits.digit3 -= 10;
            clock.digits.digit4++;
            if (clock.digits.digit4 >= 10) {
                clock.digits.digit4 -= 10;
                clock.digits.digit5++;
                if (clock.digits.digit5 >= 6) {
                    clock.digits.digit5 -= 6;
                    clock.digits.digit6++;
                    if (clock.digits.digit6 >= 10) {
                        clock.digits.digit6 -= 10;
                        clock.digits.digit7++;
                        if (clock.digits.digit7 >= 10) {
                            clock.digits.digit7 = 0;
                        }
                    }
                }
            }
        }
    }
    return clock;
}

void func_800A9FF8(SnoboClock clock, s32 x, s32 y) {
    u8* packet = D_80102798;
    s32 xy = (y << 16) | (x & 0xFFFF);
    s32 i;
    s32 digits;
    s32 uv;
    u32 size;
    s32 offset;

    for (i = 0; i < 3; i++) {
        u_long* sprite = (u_long*)packet;
        packet += sizeof(SPRT);
        uv = D_800DBA48[i];
        size = D_800DBA50[i];
        offset = D_800DBA5C[i];
        func_800AA15C(sprite, uv, size, xy + offset);
    }
    for (i = 0, digits = clock.unk0 >> 8; i < 6; i++, digits >>= 4) {
        u_long* sprite = (u_long*)packet;
        packet += sizeof(SPRT);
        uv = (digits & 0xF) << 3;
        func_800AA15C(sprite, uv, 8, xy + D_800DBA3C[i]);
    }
    *(DR_MODE*)packet = D_800FFC34;
    addPrim(&D_80102794[1], packet);
    D_80102798 = packet + sizeof(DR_MODE);
}

inline void func_800AA15C(u_long* packet, s32 uv, s32 size, s32 xy) {
    SNOBO_TAG(packet, 0x04000000);
    packet[SNOBO_W(1)] = 0x65000000;
    packet[SNOBO_W(2)] = xy;
    packet[SNOBO_W(3)] = uv | 0x78400000;
    packet[SNOBO_W(4)] = (u16)size | 0xB0000;
    addPrim(&D_80102794[1], packet);
}

void func_800AA1D0(u16 value, s32 x, s32 y) {
    s32 xy = (y << 16) | (x & 0xFFFF);
    u_long* next = (u_long*)D_80102798;
    u16 started = 0;
    s16 shift;
    u16 digit;

    for (shift = 8; shift > 0; shift -= 4) {
        digit = (value >> shift) & 0xF;
        if (started || digit) {
            u_long* packet = next;
            next += SNOBO_N(5);
            func_800AA15C(packet, digit * 8, 8, xy);
            started = 1;
        }
        xy += 8;
    }
    {
        u_long* units = next;
        next += SNOBO_N(5);
        func_800AA15C(units, (value & 0xF) * 8, 8, xy);
    }
    {
        u_long* suffix = next;
        next += SNOBO_N(5);
        func_800AA15C(suffix, 0xC00, 0x1E, xy + 10);
    }
    {
        u_long* label = next;
        next += SNOBO_N(5);
        func_800AA15C(label, 0xC20, 0x24, xy - 0x38);
    }
    *(DR_MODE*)next = D_800FFC34;
    addPrim(&D_80102794[1], next);
    D_80102798 = (u8*)next + sizeof(DR_MODE);
}

static inline void SnoboDrawPulseSprite(u_long* sprite, u32 intensity, s32 xy, s32 uv, s32 size) {
    intensity &= 0xFF;
    SNOBO_TAG(sprite, 0x04000000);
    sprite[SNOBO_W(1)] = 0x64000000 | (intensity << 16) | (intensity << 8) | intensity;
    sprite[SNOBO_W(2)] = xy;
    sprite[SNOBO_W(3)] = uv;
    sprite[SNOBO_W(4)] = size;
    AddPrim(D_80102794, sprite);
}

static inline void SnoboDrawPulseTile(u_long* tile, s32 xy, s32 size) {
    SNOBO_TAG(tile, 0x03000000);
    tile[SNOBO_W(1)] = 0x62000000;
    tile[SNOBO_W(2)] = xy;
    tile[SNOBO_W(3)] = size;
    AddPrim(D_80102794, tile);
}

void func_800AA44C(void) {
    s32 frame = (u8)D_80102958 & 0x1F;
    u16 pulse = frame;
    s32 intensity = pulse;
    u8* packet = D_80102798;

    if (pulse > 0x10) {
        intensity = 0x20 - frame;
    }
    intensity = intensity * 2 + 0x40;
    SnoboDrawPulseSprite((u_long*)packet, intensity, 0xFFFAFFE5, 0x78400C44, 0x000D0036);
    packet += sizeof(SPRT);
    SnoboDrawPulseTile((u_long*)packet, 0xFF88FF60, 0x00F00140);
    packet += sizeof(TILE);
    *(DR_MODE*)packet = D_800FFC34;
    AddPrim(D_80102794, packet);
    packet += sizeof(DR_MODE);
    D_80102798 = packet;
}

u16 func_800AA574(u16 value) {
    u16 result = 0;
    u16* table = D_800DBA64;

    while (value != 0) {
        if (value & 1) {
            result = func_800AA5E4(result, *table);
        }
        value >>= 1;
        table++;
    }
    return result;
}

u16 func_800AA5E4(u16 a, u16 b) {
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

void func_800AA66C(void) {
    SnoboSlot* slot;
    s32 i;

    D_800FFD40 = 0;
    slot = D_800FFC40;
    for (i = 7; i != -1; i--) {
        slot->unk0 = 0;
        slot++;
    }
}

void func_800AA69C(SnoboPlayer* player) {
    SnoboSlot* slot;
    s32 idx;
    s32 i;
    s32 x;

    if (player->unk14 >= 0x80) {
        idx = D_800FFD40;
        i = 8;
        while (D_800FFC40[idx].unk0 != 0 && --i != 0) {
            idx = (idx + 1) & 7;
        }
        slot = &D_800FFC40[idx];
        slot->unk0 = 1;
        D_800FFD40 = (idx + 1) & 7;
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

void func_800AA7FC(SnoboPlayer* player, MATRIX* matrix, SnoboView* view, s32 update) {
    SnoboSlot* slot;
    POLY_FT4* prim;
    s32 i;
    u16 left;
    u16 right;
    s16 bottom;
    s16 top;
    s32 brightness;
    s32 screenY;

    view->unk40 = *matrix;
    view->unk60.m[0][0] = 0x1000;
    view->unk60.m[0][1] = 0;
    view->unk60.m[0][2] = 0;
    view->unk60.m[1][0] = 0;
    view->unk60.m[1][1] = 0x1000;
    view->unk60.m[1][2] = 0;
    view->unk60.m[2][0] = 0;
    view->unk60.m[2][1] = 0;
    view->unk60.m[2][2] = 0x1000;
    view->unk60.t[0] = (player->unk24.vx >> 12) - D_8010284C.vx;
    view->unk60.t[1] = (player->unk24.vy >> 12) - D_8010284C.vy;
    view->unk60.t[2] = (player->unk24.vz >> 12) - D_8010284C.vz;
    CompMatrix(&view->unk40, &view->unk60, &view->unk60);
    SetRotMatrix(&view->unk60);
    SetTransMatrix(&view->unk60);
    prim = (POLY_FT4*)D_80102798;
    slot = D_800FFC40;
    for (i = 7; i != -1; i--) {
        if (slot->unk0 != 0) {
            gte_ldv0(&slot->unk4);
            gte_rtps();
            gte_stsxy(&view->unk4);
            gte_stszotz(&view->unk0);
            left = view->unk4.vx - slot->unk18;
            right = view->unk4.vx + slot->unk18;
            screenY = view->unk4.vy;
            bottom = screenY + (u16)slot->unkA;
            top = (s16)(bottom - slot->unk1C);
            if (top < -0x78 || (s16)bottom > 0x78) {
                slot->unk0 = 0;
            } else {
                *(u32*)&prim->x0 = (top << 16) | (left & 0xFFFF);
                *(u32*)&prim->x1 = (top << 16) | (right & 0xFFFF);
                *(u32*)&prim->x2 = (bottom << 16) | (left & 0xFFFF);
                *(u32*)&prim->x3 = (bottom << 16) | (right & 0xFFFF);
                prim->tag = 0x09000000;
                PSYZ_TAG_WORD(prim, 0x09000000);
                brightness = slot->unk14;
                *(u32*)&prim->u0 = 0x78C08000;
                *(u32*)&prim->r0 = 0x2E000000 | (brightness << 16) | (brightness << 8) | brightness;
                *(u32*)&prim->u1 = (GetGraphType() == 1 || GetGraphType() == 2) ? 0x00A5801F : 0x0035801F;
                *(u32*)&prim->u2 = 0x8F00;
                *(u32*)&prim->u3 = 0x8F1F;
                addPrim(D_80102794 + 1, prim);
                prim++;
                if (update != 0) {
                    slot->unk14 -= slot->unk16;
                    if (slot->unk14 < 8) {
                        slot->unk0 = 0;
                    } else {
                        slot->unk4 += slot->unkC;
                        slot->unk6 += slot->unkE;
                        slot->unk8 += slot->unk10;
                        slot->unk18 += slot->unk1A;
                        slot->unk1C += slot->unk1E;
                        slot->unkA += 4;
                    }
                }
            }
        }
        slot++;
    }
    D_80102798 = (u8*)prim;
}

extern u16 D_800DBA84;

void func_800AAB88(SnoboPlayer* player, MATRIX* matrix, SnoboView* view, s32 update) {
    u32* prim;
    u32 brightness;
    s32 x;
    s32 left, top, bottom;
    u32 uv;
    s32 textureV;
    u32 packedV;
    u32 bottomUV;

    if (update != 0) {
        D_800DBA84++;
    }
    if (player->unk12 < 3 && !(D_801028EC & 4)) {
        prim = (u32*)D_80102798;
        SNOBO_TAG(prim, 0x09000000);
        brightness = (s16)(u16)player->unk14 >> 3;
        if (brightness > 0xF0) {
            brightness = 0xF0;
        }
        prim[SNOBO_W(1)] = (brightness << 16) | 0x2E000000 | (brightness << 8) | brightness;
        view->unk10.vx = (player->unk24.vx >> 12) - (u16)D_8010284C.vx;
        view->unk10.vy = (player->unk24.vy >> 12) - (u16)D_8010284C.vy;
        view->unk10.vz = (player->unk24.vz >> 12) - (u16)D_8010284C.vz;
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
        textureV = ((D_800DBA84 << 4) & 0x60) + 0x80;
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
        AddPrim(D_80102794 + 1, prim);
        D_80102798 = (u8*)(prim + SNOBO_N(10));
    }
}

void func_800AAE1C(void* arg) {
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

extern void (*D_800DBA88[])(SnoboTmdWork* work, void* prims, u32 count);

void func_800AAFE8(SnoboTmdWork* work);

// func_800AAE98 to func_800AB5A0 draw the TMD models. The splitter marks some
// of them handwritten, but they are C with the old GTE macros (the `move $12`
// forms of inline_o.h).
u8* func_800AAE98(void* tmd, OT_TYPE* ot, u8* prim) {
    SnoboTmdWork* work = (SnoboTmdWork*)0x1F800000;
    SnoboTmdEntry* entry;
    s32 i;

    gte_SetFarColor(0xFF, 0xFF, 0xFF);
    entry = D_80101194;
    i = D_80102954;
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
        func_800AAFE8(work);
        entry++;
    }
    D_80102954 = 0;
    return (u8*)work->unk2CC;
}

// Transforms the points of one object of the model, three at a time, then
// calls the drawing function for the object's kind of primitive.
void func_800AAFE8(SnoboTmdWork* work) {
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
        D_800DBA88[work->unkC & 0xFFFF](work, (void*)obj->primitive_top, obj->n_primitive);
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

void func_800AB154(SnoboTmdWork* work, SnoboTmdG3* src, u32 count) {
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

void func_800AB350(SnoboTmdWork* work, SnoboTmdG3* src, u32 count) {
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

void func_800AB5A0(SnoboTmdWork* work, SnoboTmdFT3* src, u32 count) {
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

void func_800AB7E4(SnoboTmdWork* work, SnoboTmdG3* src, u32 count) {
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

void func_800ABA64(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        D_80101190 = obj->unk2;
        if (obj->unk1 & 2) {
            obj->unk70 = -0x28000;
            obj->unk6C = obj->unk7C;
            obj->unk74 = obj->unk80;
            func_800A1300(3, 0xF0, 0);
            obj->unk14 = 0;
            obj->unk38 = func_800ABAFC;
        } else {
            obj->unk38 = func_800ABB94;
        }
    }
}

void func_800ABAFC(SnoboObject* obj) {
    if (obj->unk2C > obj->unk34) {
        obj->unk0 = 0;
        return;
    }
    obj->unk24 = 0;
    obj->unk2 = D_8010281C;
    obj->unk28 += obj->unk6C;
    obj->unk2C += obj->unk70;
    obj->unk30 += obj->unk74;
    obj->unk70 += 0x1000;
    obj->unk1E -= 0x20;
    if (obj->unk70 > 0) {
        obj->unk8A++;
    }
}

void func_800ABB94(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

void func_800ABBE0(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        D_80101190 = obj->unk2;
        if (obj->unk1 & 2) {
            obj->unk70 = -0x28000;
            obj->unk6C = obj->unk7C;
            obj->unk74 = obj->unk80;
            func_800A1300(3, 0xF0, 0);
            obj->unk14 = 0;
            obj->unk38 = func_800ABAFC;
        } else {
            obj->unk38 = func_800ABB94;
        }
    } else {
        if (obj->unk84-- < 0) {
            obj->unk70 = -0x8000;
            obj->unk84 = (rand() & 0x1F) + 0x20;
        }
        obj->unk2C += obj->unk70;
        obj->unk70 += 0x1000;
        if (obj->unk2C > obj->unk34) {
            obj->unk2C = obj->unk34;
            obj->unk70 = 0;
        }
    }
}

void func_800ABD74(SnoboObject* obj);
void func_800ABDFC(SnoboObject* obj);
void func_800ABE74(SnoboObject* obj);
void func_800ABCE4(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1300(3, 0xF0, 0);
            obj->unk38 = func_800ABD74;
        } else {
            obj->unk38 = func_800ABDFC;
        }
    }
    if (obj->unk4 - 0xEA == 2) {
        func_800ABE74(obj);
    }
}

void func_800ABD74(SnoboObject* obj) {
    obj->unk1E = -rsin(rsin(obj->unk84 << 5) >> 4) >> 3;
    obj->unk24 = 0;
    if (obj->unk84++ >= 0x79 && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

void func_800ABE74(SnoboObject* obj);
void func_800ABDFC(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
    if (obj->unk4 - 0xEA == 2) {
        func_800ABE74(obj);
    }
}

void func_800ABE74(SnoboObject* obj) {
    obj->unk22 = rsin(rsin(obj->unk86++ << 5) >> 4) >> 3;
    obj->unk24 = 0;
}

void func_800ABEC8(SnoboObject* obj) {
    if (obj->unk84 != 0) {
        if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
            obj->unk0 = 0;
        }
    } else if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1300(2, 0x10C, 0);
        }
        obj->unk84 = 1;
    }
}

// The 32 objects of the course. A search for a free one starts at D_80100F30.
extern SnoboObject D_800FFDB0[32];
extern s16 D_80100F30;

// Returns a free object of the 32, or NULL. The search starts after the
// object it returned last.
static inline SnoboObject* SnoboFindFreeObject(void) {
    SnoboObject* obj;
    s32 idx = D_80100F30;
    s32 i;

    for (i = 0x1F; i != -1; i--) {
        obj = &D_800FFDB0[idx];
        if (obj->unk0 == 0) {
            D_80100F30 = (idx + 1) & 0x1F;
            return obj;
        }
        idx = (idx + 1) & 0x1F;
    }
    return NULL;
}

void func_800AC218(SnoboObject* obj);
void func_800AC2A8(SnoboObject* obj);
void func_800AD2C0(s16 node, s32 angle, SnoboPoint* point, SnoboPoint* speed);

void func_800ABF74(SnoboObject* obj) {
    SnoboObject* copy;

    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1300(3, 0xF0, 0);
            obj->unk6C = -0x24C0;
            obj->unk74 = -0x3480;
            obj->unk70 = -0x24000;
            obj->unk14 = 0;
            obj->unk38 = func_800AC218;
            obj->unk4++;
            copy = SnoboFindFreeObject();
            if (!copy) {
                return;
            }
            *copy = *obj;
            copy->unk6C = -obj->unk74;
            obj->unk70 = -0x24800;
            copy->unk74 = obj->unk6C;
            copy->unk4 = obj->unk4 + 1;
            copy = SnoboFindFreeObject();
            if (!copy) {
                return;
            }
            *copy = *obj;
            copy->unk6C = obj->unk74;
            obj->unk70 = -0x23800;
            copy->unk74 = -obj->unk6C;
            copy->unk4 = obj->unk4 + 2;
            if ((D_801028D8.unk0 & 0xF0000) == 0x70000) {
                func_800AD2C0(obj->unk2, D_800DB1D4.unk76 + 0x800, (SnoboPoint*)&obj->unk28, (SnoboPoint*)&obj->unk6C);
            }
        } else {
            obj->unk38 = func_800AC2A8;
        }
    }
}

void func_800AC218(SnoboObject* obj) {
    if (obj->unk84++ >= 0x29 && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk28 += obj->unk6C;
    obj->unk2C += obj->unk70;
    obj->unk30 += obj->unk74;
    obj->unk70 += 0x1000;
}

void func_800AC2A8(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

void func_800AC458(SnoboObject* obj);
void func_800AC518(SnoboObject* obj);
void func_800AC598(SnoboObject* src, s16 turn, s32 angle, SnoboView* view);

void func_800AC2F4(SnoboObject* obj) {
    SnoboObject* copy;
    SnoboView* view;
    s32 phase = obj->unk86++ & 0x1F;

    if (phase > 0x10) {
        phase = 0x20 - phase;
    }
    obj->unk10 = phase << 7;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1300(3, 0x189, 0);
            copy = (SnoboObject*)0x1F800098;
            obj->unk70 = -0x20000;
            obj->unk38 = func_800AC458;
            obj->unk6C = obj->unk7C >> 1;
            obj->unk74 = obj->unk80 >> 1;
            obj->unk4++;
            *copy = *obj;
            view = (SnoboView*)(copy + 1);
            copy->unk4++;
            func_800AC598(copy, 0, -0x300, view);
            func_800AC598(copy, 0x800, 0x300, view);
        } else {
            obj->unk38 = func_800AC518;
        }
    }
}

void func_800AC458(SnoboObject* obj) {
    s32 phase = obj->unk86++ & 0x1F;
    if (phase > 0x10) {
        phase = 0x20 - phase;
    }
    obj->unk10 = phase << 7;
    obj->unk2C += obj->unk70;
    if (obj->unk2C > obj->unk34) {
        obj->unk0 = 0;
        return;
    }
    obj->unk24 = 0;
    obj->unk70 += 0x1000;
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk1E += 0x20;
    if (obj->unk70 > 0x8000) {
        obj->unk8A++;
    }
}

void func_800AC518(SnoboObject* obj) {
    s32 phase;
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    phase = obj->unk86++ & 0x1F;
    if (phase > 0x10) {
        phase = 0x20 - phase;
    }
    obj->unk10 = phase << 7;
}

// Makes a copy of src that turns by turn and moves along the speed of src
// turned by angle.
void func_800AC598(SnoboObject* src, s16 turn, s32 angle, SnoboView* view) {
    SnoboObject* obj = SnoboFindFreeObject();
    SnoboSinCos* entry;
    s16 sin;
    s16 cos;

    if (obj != NULL) {
        *obj = *src;
        obj->unk24 = 0;
        obj->unk20 = turn + obj->unk20;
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
        ApplyMatrixLV(&view->unk40, (VECTOR*)&src->unk6C, &view->unk20);
        obj->unk6C = view->unk20.vx;
        obj->unk74 = view->unk20.vz;
    }
}

void func_800AC704(SnoboObject* obj) {
    s32 phase = obj->unk86++ & 0x1F;
    if (phase > 0x10) {
        phase = 0x20 - phase;
    }
    obj->unk10 = phase << 7;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1300(3, 0x189, 0);
            obj->unk70 = -0x20000;
            obj->unk38 = func_800AC458;
            obj->unk6C = obj->unk7C >> 1;
            obj->unk74 = obj->unk80 >> 1;
        } else {
            obj->unk38 = func_800AC518;
        }
    }
}

void func_800AC7BC(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            func_800A1300(2, 0x10C, 0);
        }
        obj->unk38 = func_800AC820;
    }
}

void func_800AC820(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

extern s16 D_800DBD20[];
void func_800AC950(SnoboObject* obj);
void func_800AC86C(SnoboObject* obj) {
    s16 frame;
    s32 distance;

    if (obj->unk1 != 0) {
        obj->unk0 = 0;
        func_800A1300(3, 0xF9, 0);
        D_801027C0 += D_800DBD20[(s32)obj->unk3C];
    } else {
        frame = obj->unk84++;
        obj->unk4 = ((frame >> 3) & 3) + 0xF0;
        obj->unk2C += rsin(frame << 5) * 2;
        distance = D_80101190 - obj->unk2;
        if ((distance < 0 ? -distance : distance) < 2) {
            obj->unk38 = func_800AC950;
        }
    }
}

void func_800AC950(SnoboObject* obj) {
    if (obj->unk88++ >= 0x79 && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
        return;
    }
    obj->unk4 = ((obj->unk84++ >> 3) & 3) + 0xF0;
    obj->unk2C += obj->unk70;
    obj->unk70 -= 0x800;
}

void func_800AC9DC(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACA48;
            func_800A1300(1, 0x10C, 0x7F);
        } else {
            obj->unk38 = func_800ACAB8;
        }
    }
}

void func_800ACA48(SnoboObject* obj) {
    obj->unk1E += rsin(obj->unk84++ >> 1) >> 2;
    obj->unk24 = 0;
    if (obj->unk1E > 0x480) {
        obj->unk38 = func_800ACAB8;
    }
}

void func_800ACAB8(SnoboObject* obj) {
    if (obj->unk86++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

extern s16 D_800DBDBC[];
void func_800ACCFC(SnoboObject* obj);
void func_800ACDE4(SnoboObject* obj);
void func_800ACC24(SnoboObject* obj);
void func_800ACB04(SnoboObject* obj) {
    s32 distance;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACCFC;
        } else {
            obj->unk38 = func_800ACDE4;
        }
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk6 = D_800DBDBC[(obj->unk48++ >> 1) % 6];
    distance = (s32)(&obj->unk3C)[obj->unk78] - obj->unk28;
    distance = distance < 0 ? -distance : distance;
    if (distance < 0x8000) {
        obj->unk78 ^= 1;
        obj->unk44 = (SnoboObject*)0x10;
        obj->unk38 = func_800ACC24;
        obj->unk6C = -obj->unk6C;
        obj->unk74 = -obj->unk74;
    }
}

void func_800ACDE4(SnoboObject* obj);
void func_800ACCFC(SnoboObject* obj);
void func_800ACB04(SnoboObject* obj);
void func_800ACC24(SnoboObject* obj) {
    s32 angle;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACCFC;
        } else {
            obj->unk38 = func_800ACDE4;
        }
    }
    angle = obj->unk20;
    if (obj->unk78 != 0) {
        angle -= 0x80;
    } else {
        angle += 0x80;
    }
    obj->unk20 = angle;
    obj->unk24 = 0;
    obj->unk6 = D_800DBDBC[(obj->unk48++ >> 1) % 6];
    obj->unk44 = (SnoboObject*)((s32)obj->unk44 - 1);
    if (obj->unk44 == NULL) {
        obj->unk38 = func_800ACB04;
    }
}

void func_800ACCFC(SnoboObject* obj) {
    if (obj->unk1 & 2) {
        obj->unk1 = 0;
        obj->unk70 = -0x20000;
        obj->unk6C = obj->unk7C;
        obj->unk74 = obj->unk80;
        func_800A1300(3, 0x135, 0);
        obj->unk4 = 0x105;
        obj->unk6 = 0x10B;
        D_80101190 = obj->unk2;
    }
    obj->unk2C += obj->unk70;
    if (obj->unk2C > obj->unk34) {
        obj->unk0 = 0;
        return;
    }
    obj->unk70 += 0x1000;
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk20 += 0x100;
    obj->unk24 = 0;
    obj->unk2 = D_8010281C;
}

void func_800ACDE4(SnoboObject* obj) {
    if (obj->unk84++ >= 0x3D && obj->unk8A++ >= 0x1F) {
        obj->unk0 = 0;
    }
}

void func_800ACE88(SnoboObject* obj);
void func_800AD174(SnoboObject* obj);
void func_800ACE30(SnoboObject* obj) {
    if (D_800DB1D4.unk24.vz < (s32)obj->unk40) {
        if (D_800DB1D4.unk14 > 0x200) {
            obj->unk38 = func_800ACE88;
        } else {
            obj->unk38 = func_800AD174;
        }
    }
}

void func_800ACDE4(SnoboObject* obj);
void func_800ACCFC(SnoboObject* obj);
void func_800ACF80(SnoboObject* obj);
void func_800ACE88(SnoboObject* obj) {
    s32 distance;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACCFC;
        } else {
            obj->unk38 = func_800ACDE4;
        }
    }
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    distance = (s32)obj->unk3C - obj->unk28;
    obj->unk6 = D_800DBDBC[(obj->unk48++ >> 1) % 6];
    if ((distance < 0 ? -distance : distance) < 0x10000) {
        obj->unk6 = 0x106;
        obj->unk38 = func_800ACF80;
        obj->unk44 = (SnoboObject*)8;
    }
}

void func_800ACDE4(SnoboObject* obj);
void func_800ACCFC(SnoboObject* obj);
void func_800AD068(SnoboObject* obj);
void func_800ACF80(SnoboObject* obj) {
    s32 angle;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACCFC;
        } else {
            obj->unk38 = func_800ACDE4;
        }
    }
    angle = obj->unk20;
    if (obj->unk6C > 0) {
        angle -= 0x80;
    } else {
        angle += 0x80;
    }
    obj->unk20 = angle;
    obj->unk24 = 0;
    obj->unk6 = D_800DBDBC[(obj->unk48++ >> 1) % 6];
    obj->unk44 = (SnoboObject*)((s32)obj->unk44 - 1);
    if (obj->unk44 == NULL) {
        obj->unk38 = func_800AD068;
        obj->unk48 = 8;
        obj->unk44 = (SnoboObject*)obj->unk2C;
    }
}

void func_800AD1BC(SnoboObject* obj);
void func_800AD068(SnoboObject* obj) {
    if (obj->unk1 & 2) {
        obj->unk14 = 0;
        obj->unk38 = func_800ACCFC;
        return;
    }
    if (obj->unk48 > 0) {
        obj->unk6 = 0x106;
        if (obj->unk1 & 1) {
            obj->unk38 = func_800ACDE4;
            return;
        }
    } else if (obj->unk48 < 0) {
        obj->unk6 = 0x10B;
        obj->unk2C += obj->unk70;
        obj->unk70 += 0x1000;
        if (obj->unk70 > 0 && obj->unk2C >= (s32)obj->unk44) {
            obj->unk2C = (s32)obj->unk44;
            obj->unk48 = 0x10;
        }
    } else if (D_80101190 == obj->unk2) {
        obj->unk38 = func_800AD1BC;
        obj->unk44 = (SnoboObject*)0xE;
        obj->unk48 = 0;
        D_80101190 = 0;
    } else {
        obj->unk70 = -0x8000;
    }
    obj->unk48--;
}

void func_800ACCFC(SnoboObject* obj);
void func_800AD174(SnoboObject* obj) {
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACCFC;
        } else {
            obj->unk38 = func_800ACDE4;
        }
    }
}

void func_800ACDE4(SnoboObject* obj);
void func_800ACCFC(SnoboObject* obj);
void func_800AD1BC(SnoboObject* obj) {
    s32 angle;
    s32 count;
    if (obj->unk1 != 0) {
        if (obj->unk1 & 2) {
            obj->unk14 = 0;
            obj->unk38 = func_800ACCFC;
        } else {
            obj->unk38 = func_800ACDE4;
        }
    }
    count = (s32)obj->unk44;
    obj->unk44 = (SnoboObject*)(count - 1);
    if (count > 0) {
        angle = obj->unk20;
        if (obj->unk6C > 0) {
            angle += 0x80;
        } else {
            angle -= 0x80;
        }
        obj->unk20 = angle;
        obj->unk24 = 0;
        obj->unk6 = D_800DBDBC[(obj->unk48++ >> 1) % 6];
    } else if (count >= -0xB3) {
        obj->unk6 = 0x106;
    } else {
        obj->unk4 = 0x105;
        obj->unk44 = (SnoboObject*)0xC;
        obj->unk38 = func_800ACF80;
    }
}

// Makes a new object from init. Retail inlines this in every caller. The
// state of the new object is always 1: SNOBO2 passes it as a parameter, and
// this version loads the constant at the store.
static inline SnoboObject* SnoboSpawnObject(u16 node, SnoboObjectInit* init) {
    SnoboObject* obj = SnoboFindFreeObject();

    if (obj != NULL) {
        obj->unk0 = 1;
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

extern SnoboObjectInit D_800DBE10;
void func_800AD2C0(s16 node, s32 angle, SnoboPoint* point, SnoboPoint* speed) {
    SnoboObject* obj;
    D_800DBE10.unk1C = angle;
    D_800DBE10.unk24.vx = point->vx;
    D_800DBE10.unk24.vy = point->vy;
    D_800DBE10.unk24.vz = point->vz;
    obj = SnoboSpawnObject(node, &D_800DBE10);
    obj->unk6C = speed->vx;
    obj->unk70 = speed->vy - 0x1000;
    obj->unk74 = speed->vz;
}

void func_800AD4FC(SnoboObject* obj);
void func_800AD3F8(SnoboObject* obj) {
    if (obj->unk84++ < 8) {
        obj->unkC = 1;
        obj->unk10 = (8 - obj->unk84) << 7;
    } else {
        obj->unkC = 0;
    }
    obj->unk70 += 0x1000;
    obj->unk2C += obj->unk70;
    if (obj->unk2C > obj->unk34) {
        obj->unk38 = func_800AD4FC;
        obj->unk84 = 0x3C;
    }
    if (obj->unk86 == 0 && obj->unk2C > obj->unk34 - 0x20000) {
        func_800A1300(3, 0x1AB, 0);
        obj->unk86 = 1;
    }
    if (obj->unk1 & 2) {
        func_800A1300(2, 0xF0, 0);
        obj->unk1 = 0;
        obj->unk14 = 0;
    }
}

void func_800AD4FC(SnoboObject* obj) {
    if (obj->unk84 != 0) {
        obj->unk84--;
        if (obj->unk1 & 2) {
            func_800A1300(2, 0xF0, 0);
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

void func_800AD584(s16 id, s16 angle, s16 flags, VECTOR* pos) {
    if (flags & 2) {
        D_800DBE58.unk34 = NULL;
        D_800DBE58.unk10 = 0;
    } else {
        D_800DBE58.unk34 = func_800BCD30;
    }
    D_800DBE58.unk0 = (flags & 1) + 0x10C;
    D_800DBE58.unk1C = angle;
    D_800DBE58.unk24.vx = pos->vx;
    D_800DBE58.unk24.vy = pos->vy - pos->pad;
    D_800DBE58.unk24.pad = pos->vy + 0x20000;
    D_800DBE58.unk24.vz = pos->vz;
    D_800DBE58.unk38 = flags;
    SnoboSpawnObject(id, &D_800DBE58);
}

void func_800AD70C(SnoboObject* obj) {
    s16 count = obj->unk84--;
    s16 volume;

    if (count == 0) {
        if (obj->unk86 != 0) {
            obj->unk0 = 0;
        } else {
            obj->unk14 = 0;
            obj->unk84 = (rand() & 0x1F) + 8;
            obj->unk38 = func_800BCE0C;
            obj->unk8A = -1;
        }
        return;
    }
    if (count < 0x10) {
        obj->unk8A++;
    }
    if (obj->unk1 != 0) {
        obj->unk1 = 0;
        obj->unk14 = 0;
        obj->unk86 = 1;
        func_800A1300(2, 0xF0, 0);
    }
    obj->unk24 = 0;
    obj->unk28 += obj->unk6C;
    obj->unk30 += obj->unk74;
    obj->unk2C += obj->unk70;
    obj->unk70 += 0x1000;
    obj->unk22 += -obj->unk6C >> 11;
    if (obj->unk2C > obj->unk34) {
        obj->unk2C = obj->unk34;
        obj->unk70 = -obj->unk70 >> 1;
        if (obj->unk88++ < 3) {
            volume = (7 - ((u16)obj->unk2 - (u16)D_8010281C)) << 4;
            if (volume >= D_800DBEA2 || (s16)D_80102958 - D_800DBEA0 >= 0xB) {
                D_800DBEA2 = volume;
                D_800DBEA0 = D_80102958;
                func_800A1300(4, 0x1AB, volume);
            }
        }
    }
}

void func_800AD8F0(s16 id, s16 angle, s16 flags, SnoboPoint* pos) {
    SnoboObject* obj;
    s32 offset = 0xC0000;

    if (flags & 1) {
        offset = -0xC0000;
    }
    D_800DBEA8.unk1C = angle;
    D_800DBEA8.unk38 = offset + pos->vx;
    D_800DBEA8.unk3C = pos->vy - 0x400000;
    D_800DBEA8.unk40 = offset + pos->vz;
    D_800DBEA8.unk24.pad = pos->vy - 0x80000;
    if (flags & 2) {
        D_800DBEA8.unk44 = 0x68;
    } else {
        D_800DBEA8.unk44 = 0x90;
    }
    obj = SnoboSpawnObject(id, &D_800DBEA8);
    offset = D_800DBEF0[(s16)flags] << 12;
    obj->unk8A = -1;
    obj->unk6C = offset;
    obj->unk74 = offset;
}

void func_800ADA8C(s16 id, s16 kind, SnoboPoint* point) {
    SnoboObject* obj;

    // Save the position for func_800ADC20 to restore when its timer expires.
    D_800DBEF8.unk1C = D_800DBF70[kind];
    D_800DBEF8.unk38 = point->vx;
    D_800DBEF8.unk3C = point->vy - 0x80000;
    D_800DBEF8.unk40 = point->vz;
    D_800DBEF8.unk44 = kind;
    obj = SnoboSpawnObject(id, &D_800DBEF8);
    obj->unk6C = D_800DBF40[kind].vx;
    obj->unk70 = D_800DBF40[kind].vy;
    obj->unk74 = D_800DBF40[kind].vz;
    obj->unk8A = -1;
}

extern s16 D_800DBF78[];
void func_800ADCC0(SnoboObject* obj);
void func_800ADC20(SnoboObject* obj) {
    s16 count;
    if (obj->unk2 - D_8010281C < 4) {
        if (--obj->unk84 != -1) {
            obj->unk8A = -1;
        } else {
            obj->unk14 = 0xA0;
            obj->unk28 = (s32)obj->unk3C;
            obj->unk2C = (s32)obj->unk40;
            obj->unk30 = (s32)obj->unk44;
            count = D_800DBF78[obj->unk48 >> 1];
            obj->unk8A = 0;
            obj->unk38 = func_800ADCC0;
            obj->unk84 = count;
        }
    }
}

void func_800ADC20(SnoboObject* obj);
extern s16 D_800DBF7C[];
void func_800ADCC0(SnoboObject* obj) {
    s16 count;
    if (obj->unk1 != 0) {
        obj->unk1 = 0;
        obj->unk14 = 0;
        obj->unk86 = 1;
        func_800A1300(2, 0xF0, 0);
    }
    count = obj->unk84--;
    if (count == 0) {
        if (obj->unk86 != 0) {
            obj->unk0 = 0;
        } else {
            obj->unk1 = 0;
            obj->unk38 = func_800ADC20;
            obj->unk84 = (rand() & 0x1F) + 8;
        }
    } else if (count < 0x10) {
        obj->unk8A++;
    }
    obj->unk28 += obj->unk6C;
    obj->unk2C += obj->unk70;
    obj->unk30 += obj->unk74;
    obj->unk1E += D_800DBF7C[obj->unk48];
    obj->unk24 = 0;
}

extern SnoboObjectInit D_800DBCD8;
extern SnoboPoint D_800DC15C;

// Makes an object from D_800DBCD8 at a position. kind goes to unk38 and into
// bits 6 and 7 of unkC. Retail inlines this and the functions like it in
// every caller.
static inline void SnoboSpawnDBCD8(u16 node, s32 kind, s32 angle, SnoboPoint* point) {
    D_800DBCD8.unk38 = kind;
    D_800DBCD8.unk0 = 0xF0;
    D_800DBCD8.unkC = 0x2007C00 + (kind << 6);
    D_800DBCD8.unk1C = angle;
    D_800DBCD8.unk24.vx = point->vx;
    D_800DBCD8.unk24.vy = point->vy - 0xA0000;
    D_800DBCD8.unk24.vz = point->vz;
    SnoboSpawnObject(node, &D_800DBCD8);
}

extern SnoboPoint D_800DBFD0;

void func_800ADDD8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x800, &D_800DBFD0);
    }
}

extern SnoboPoint D_800DBFE8;

void func_800ADF34(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xB42, &D_800DBFE8);
    }
}

extern SnoboPoint D_800DBFF4;

void func_800AE090(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xB73, &D_800DBFF4);
    }
}

extern SnoboPoint D_800DC000;

void func_800AE1EC(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x772, &D_800DC000);
    }
}

void func_800AE348(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEA;
        D_800DBA98.unk1C = 0x43A;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC00C[0].vx;
        D_800DBA98.unk24.pad = D_800DC00C[0].vy;
        D_800DBA98.unk24.vy = D_800DC00C[0].vy;
        D_800DBA98.unk24.vz = D_800DC00C[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEA;
        D_800DBA98.unk1C = 0x43A;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC00C[1].vx;
        D_800DBA98.unk24.pad = D_800DC00C[1].vy;
        D_800DBA98.unk24.vy = D_800DC00C[1].vy;
        D_800DBA98.unk24.vz = D_800DC00C[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

extern SnoboPoint D_800DC024;

void func_800AE5E4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x41C, &D_800DC024);
    }
}

void func_800AE740(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x41D, &D_800DC048[0]);
        D_800DBA98.unk0 = 0xEA;
        D_800DBA98.unk1C = 0x41D;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC048[1].vx;
        D_800DBA98.unk24.pad = D_800DC048[1].vy;
        D_800DBA98.unk24.vy = D_800DC048[1].vy;
        D_800DBA98.unk24.vz = D_800DC048[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEA;
        D_800DBA98.unk1C = 0x41D;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC048[2].vx;
        D_800DBA98.unk24.pad = D_800DC048[2].vy;
        D_800DBA98.unk24.vy = D_800DC048[2].vy;
        D_800DBA98.unk24.vz = D_800DC048[2].vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

void func_800AEB2C(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEA;
        D_800DBA98.unk1C = 0x48D;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC06C[0].vx;
        D_800DBA98.unk24.pad = D_800DC06C[0].vy;
        D_800DBA98.unk24.vy = D_800DC06C[0].vy;
        D_800DBA98.unk24.vz = D_800DC06C[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEA;
        D_800DBA98.unk1C = 0x48D;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC06C[1].vx;
        D_800DBA98.unk24.pad = D_800DC06C[1].vy;
        D_800DBA98.unk24.vy = D_800DC06C[1].vy;
        D_800DBA98.unk24.vz = D_800DC06C[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        SnoboSpawnDBCD8(id, 0, 0x48D, &D_800DC06C[2]);
    }
}

extern SnoboPoint D_800DC09C;

void func_800AEF18(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x8C4, &D_800DC09C);
    }
}

extern SnoboPoint D_800DC0A8;

void func_800AF074(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xC00, &D_800DC0A8);
    }
}

extern SnoboPoint D_800DC0CC;

void func_800AF1D0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x858, &D_800DC0CC);
    }
}

extern SnoboPoint D_800DC0D8;
extern SnoboPoint D_800DC0E4;

void func_800AF32C(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEB;
        D_800DBA98.unk1C = 0xE3A;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC0D8.vx;
        D_800DBA98.unk24.pad = D_800DC0D8.vy;
        D_800DBA98.unk24.vy = D_800DC0D8.vy;
        D_800DBA98.unk24.vz = D_800DC0D8.vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

void func_800AF480(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEB;
        D_800DBA98.unk1C = 0xD1C;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC0E4.vx;
        D_800DBA98.unk24.pad = D_800DC0E4.vy;
        D_800DBA98.unk24.vy = D_800DC0E4.vy;
        D_800DBA98.unk24.vz = D_800DC0E4.vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

extern SnoboPoint D_800DC0F0;

void func_800AF5D4(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEB;
        D_800DBA98.unk1C = 0xC00;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC0F0.vx;
        D_800DBA98.unk24.pad = D_800DC0F0.vy;
        D_800DBA98.unk24.vy = D_800DC0F0.vy;
        D_800DBA98.unk24.vz = D_800DC0F0.vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

extern SnoboPoint D_800DC0FC;

void func_800AF728(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEB;
        D_800DBA98.unk1C = 0xAE5;
        D_800DBA98.unk34 = func_800ABA64;
        D_800DBA98.unk24.vx = D_800DC0FC.vx;
        D_800DBA98.unk24.pad = D_800DC0FC.vy;
        D_800DBA98.unk24.vy = D_800DC0FC.vy;
        D_800DBA98.unk24.vz = D_800DC0FC.vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

extern SnoboPoint D_800DC108;

void func_800AF87C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x83A, &D_800DC108);
    }
}

extern SnoboPoint D_800DC114;

void func_800AF9D8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xEE5, &D_800DC114);
    }
}

extern SnoboPoint D_800DC12C[2];

void func_800AFB34(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800DC12C[0]);
        SnoboSpawnDBCD8(id, 1, 0xA00, &D_800DC12C[1]);
    }
}

extern SnoboPoint D_800DC144;

void func_800AFDE4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 2, 0xA00, &D_800DC144);
    }
}

extern SnoboPoint D_800DC150;

void func_800AFF44(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800DC150);
    }
}

void func_800B00A0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800DC15C);
    }
}

extern SnoboPoint D_800DC168;

void func_800B01FC(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 1, 0xA00, &D_800DC168);
    }
}

extern SnoboPoint D_800DC174;

void func_800B035C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800DC174);
    }
}

// The position of each course point, in whole units.
extern SnoboPoint D_800D123C[];
extern SnoboObjectInit D_800DBF84;
extern u16 D_800DBFCC;

static inline void SnoboSpawnDBF84(u16 node, s32 angle, SnoboPoint* point) {
    D_800DBF84.unk0 = D_800DBFCC;
    D_800DBF84.unk1C = angle;
    D_800DBF84.unk24.vx = point->vx;
    D_800DBF84.unk24.vy = point->vy;
    D_800DBF84.unk24.vz = point->vz;
    SnoboSpawnObject(node, &D_800DBF84);
}

void func_800B04B8(s32 id, s32 first) {
    if (first) {
        SnoboSpawnDBF84(id, 0xA00, &D_800DC180);
        SnoboSpawnDBF84(id, 0xA00, &D_800DC18C);
    }
}

extern SnoboPoint D_800DC198;

void func_800B072C(s32 id, s32 first) {
    s32 dist;

    if (first != 0) {
        SnoboSpawnDBCD8(id, 2, 0xA00, &D_800DC198);
    }
    if (id == D_8010281C && D_801027C8 >= 0x18 && D_801027C8 < 0x30 && (u8)D_800DB1D4.unkC != 0xA &&
        (u8)D_800DB1D4.unkC != 0xC) {
        dist = (D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12;
        if (dist >= 0x50) {
            if (dist < 0x1C0) {
                D_800DB1D4.unkC = 0xC;
            } else if (dist < 0x1C8) {
                D_800DB1D4.unkC = 0xA;
            } else {
                return;
            }
            func_800A1300(2, 0xF0, 0);
        }
    }
}

extern SnoboPoint D_800FFD44;

void func_800B0948(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD44.vx = (point->vx - 0x25A) << 12;
        D_800FFD44.vy = (point->vy + 0x2) << 12;
        D_800FFD44.vz = (point->vz - 0x1BA) << 12;
        SnoboSpawnDBF84(id, 0xA00, &D_800FFD44);
    }
}

extern SnoboPoint D_800FFD50;

void func_800B0ACC(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD50.vx = (point->vx + 0x6C1) << 12;
        D_800FFD50.vy = (point->vy + 0x2) << 12;
        D_800FFD50.vz = (point->vz - 0xADB) << 12;
        SnoboSpawnDBF84(id, 0xA00, &D_800FFD50);
    }
}

extern SnoboPoint D_800FFD5C;

void func_800B0C50(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD5C.vx = (point->vx + 0xF) << 12;
        D_800FFD5C.vy = (point->vy - 0x13D) << 12;
        D_800FFD5C.vz = (point->vz - 0x2C8) << 12;
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800FFD5C);
    }
}

extern SnoboPoint D_800FFD68;

void func_800B0DF0(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD68.vx = (point->vx + 0x5B7) << 12;
        D_800FFD68.vy = (point->vy - 0x13D) << 12;
        D_800FFD68.vz = (point->vz - 0x870) << 12;
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800FFD68);
    }
}

extern SnoboPoint D_800FFD74;

void func_800B0F90(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD74.vx = (point->vx - 0xA1) << 12;
        D_800FFD74.vy = (point->vy - 0x17A) << 12;
        D_800FFD74.vz = (point->vz - 0x377) << 12;
        SnoboSpawnDBCD8(id, 1, 0xA00, &D_800FFD74);
    }
}

extern SnoboPoint D_800FFD80;

void func_800B1134(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD80.vx = (point->vx + 0x507) << 12;
        D_800FFD80.vy = (point->vy - 0x17A) << 12;
        D_800FFD80.vz = (point->vz - 0x91F) << 12;
        SnoboSpawnDBCD8(id, 1, 0xA00, &D_800FFD80);
    }
}

extern SnoboObjectInit D_800DBAE0;

static inline void SnoboSpawnDBAE0(u16 node, s32 kind, s32 angle, SnoboPoint* point) {
    D_800DBAE0.unk0 = kind;
    D_800DBAE0.unk1C = angle;
    D_800DBAE0.unk24.vx = point->vx;
    D_800DBAE0.unk24.vy = point->vy;
    D_800DBAE0.unk24.vz = point->vz;
    SnoboSpawnObject(node, &D_800DBAE0);
}

extern SnoboPoint D_800FFD8C;

void func_800B12D8(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD8C.vx = (point->vx + 0xD0) << 12;
        D_800FFD8C.vy = (point->vy - 0x133) << 12;
        D_800FFD8C.vz = (point->vz - 0x7AC) << 12;
        SnoboSpawnDBCD8(id, 1, 0xA00, &D_800FFD8C);
        D_800FFD8C.vy = (point->vy + 0x14D) << 12;
        SnoboSpawnDBAE0(id, 0xEB, 0xA00, &D_800FFD8C);
    }
}

extern SnoboPoint D_800FFD98;

void func_800B15C4(s32 id, s32 first) {
    SnoboPoint* point;

    if (first != 0) {
        point = &D_800D123C[id];
        D_800FFD98.vx = (point->vx + 0xD0) << 12;
        D_800FFD98.vy = (point->vy - 0x173) << 12;
        D_800FFD98.vz = (point->vz - 0x7AC) << 12;
        SnoboSpawnDBCD8(id, 2, 0xA00, &D_800FFD98);
        D_800FFD98.vy = (point->vy + 0x14D) << 12;
        SnoboSpawnDBAE0(id, 0xEB, 0xA00, &D_800FFD98);
    }
}

// An offset from a course point, in whole units.
typedef struct {
    /* 0x0 */ s16 vx;
    /* 0x2 */ s16 vy;
    /* 0x4 */ s16 vz;
} SnoboOffset; // size:0x6

// Each course point selects one row of four offsets.
extern SnoboOffset D_800DC1A4[4][4];
extern s16 D_800DC204[5];
extern s16 D_800DC20E;
extern SnoboPoint D_800FFDA4;
extern SnoboObjectInit D_800DBD2C;

static inline void SnoboInitDBD2C(u16 node, SnoboObjectInit* init) {
    typedef struct {
        u32 words[4];
    } SnoboInitBlock;
    typedef struct {
        u32 words[2];
    } SnoboInitTail;
    SnoboInitBlock* source;
    SnoboInitBlock* destination;
    SnoboInitBlock* end;
    SnoboObject* obj = SnoboFindFreeObject();
    if (!obj) {
        return;
    }
    obj->unk0 = 1;
    obj->unk1 = 0;
    obj->unk2 = node;
    destination = (SnoboInitBlock*)&obj->unk4;
    source = (SnoboInitBlock*)init;
    end = source + 4;
    do {
        *destination++ = *source++;
    } while (source != end);
    *(SnoboInitTail*)destination = *(SnoboInitTail*)source;
    // The do-while-zero wrapper preserves the retail register allocation.
    do {
        obj->unk6C = 0;
        obj->unk70 = 0;
        obj->unk74 = 0;
        obj->unk78 = 0;
        obj->unk84 = 0;
        obj->unk86 = 0;
        obj->unk88 = 0;
        obj->unk8A = 0;
    } while (0);
}

static inline void SnoboSpawnDBD2C(u16 node, s32 angle, SnoboPoint* point) {
    D_800DBD2C.unk0 = 0xE7;
    D_800DBD2C.unk1C = angle;
    D_800DBD2C.unk24.vx = point->vx;
    D_800DBD2C.unk24.vy = point->vy;
    D_800DBD2C.unk24.vz = point->vz;
    SnoboInitDBD2C(node, &D_800DBD2C);
}

// Makes a row of four objects at a course point.
void func_800B18B0(s32 id) {
    SnoboPoint* point = &D_800D123C[id];
    SnoboOffset* offset = D_800DC1A4[id & 3];
    s32 i;
    s32 shift;

    for (i = 3; i != -1; i--) {
        shift = D_800DC204[D_800DC20E];
        D_800FFDA4.vx = (offset->vx + point->vx + shift) << 12;
        D_800FFDA4.vy = (offset->vy + point->vy) << 12;
        D_800FFDA4.vz = (offset->vz + point->vz + shift) << 12;
        SnoboSpawnDBD2C(id, (i & 1) ? 0xD80 : 0xE80, &D_800FFDA4);
        D_800DC20E++;
        if (D_800DC20E >= 4) {
            D_800DC20E = 0;
        }
        offset++;
    }
}

void func_800B18B0(s32 id);

extern SnoboPoint D_800DC210;

void func_800B1AE4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x600, &D_800DC210);
        func_800B18B0(id);
    }
}

extern SnoboPoint D_800DC21C;

void func_800B1C5C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x600, &D_800DC21C);
        func_800B18B0(id);
    }
}

extern SnoboPoint D_800DC228;

void func_800B1DD4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x600, &D_800DC228);
        func_800B18B0(id);
    }
}

extern SnoboPoint D_800DC234;

void func_800B1F4C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x600, &D_800DC234);
        func_800B18B0(id);
    }
}

extern SnoboPoint D_800DC240;

void func_800B20C4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x600, &D_800DC240);
        func_800B18B0(id);
    }
}

extern SnoboPoint D_800DC24C;

void func_800B223C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBCD8(id, 0, 0x600, &D_800DC24C);
        func_800B18B0(id);
    }
}

void func_800B23B4(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0xA00;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DC258[0].vx;
        D_800DBA98.unk24.pad = D_800DC258[0].vy;
        D_800DBA98.unk24.vy = D_800DC258[0].vy;
        D_800DBA98.unk24.vz = D_800DC258[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0xA00;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DC258[1].vx;
        D_800DBA98.unk24.pad = D_800DC258[1].vy;
        D_800DBA98.unk24.vy = D_800DC258[1].vy;
        D_800DBA98.unk24.vz = D_800DC258[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        SnoboSpawnDBCD8(id, 0, 0xA00, &D_800DC258[2]);
    }
}

extern SnoboPoint D_800DC27C;
void func_800ABBE0(SnoboObject* obj);

void func_800B27A0(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0xDC5;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DC27C.vx;
        D_800DBA98.unk24.pad = D_800DC27C.vy;
        D_800DBA98.unk24.vy = D_800DC27C.vy;
        D_800DBA98.unk24.vz = D_800DC27C.vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

void func_800B28F4(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0xE45;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DC288[0].vx;
        D_800DBA98.unk24.pad = D_800DC288[0].vy;
        D_800DBA98.unk24.vy = D_800DC288[0].vy;
        D_800DBA98.unk24.vz = D_800DC288[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0xE45;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DC288[1].vx;
        D_800DBA98.unk24.pad = D_800DC288[1].vy;
        D_800DBA98.unk24.vy = D_800DC288[1].vy;
        D_800DBA98.unk24.vz = D_800DC288[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        SnoboSpawnDBCD8(id, 1, 0xE28, &D_800DC288[2]);
    }
}

extern s16 D_801027A2;
extern SnoboPoint D_800DC2B8;

void func_800B2CE4(s32 id, s32 first) {
    if (first != 0 && D_801027A2 >= 0x3D) {
        SnoboSpawnDBCD8(id, 3, 0xBE3, &D_800DC2B8);
    }
}

extern SnoboObjectInit D_800DBC90;

static inline void SnoboSpawnDBC90(u16 node, s32 angle, SnoboPoint* point) {
    D_800DBC90.unk1C = angle;
    D_800DBC90.unk24.vx = point->vx;
    D_800DBC90.unk24.vy = point->vy;
    D_800DBC90.unk24.vz = point->vz;
    SnoboSpawnObject(node, &D_800DBC90);
}

extern SnoboPoint D_800DC2C4[2];

void func_800B2E5C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC2C4[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC2C4[1]);
    }
}

extern SnoboPoint D_800DC390[2];

void func_800B30B0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC390[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC390[1]);
    }
}

extern SnoboPoint D_800DC3A8[2];

void func_800B3304(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC3A8[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC3A8[1]);
    }
}

extern SnoboPoint D_800DC3C0[2];

void func_800B3558(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC3C0[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC3C0[1]);
    }
}

void func_800B37AC(s32 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 3, &D_800DC3FC);
        SnoboSpawnDBC90(id, 0x238, &D_800DC3E4[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC3E4[1]);
    }
}

extern SnoboPoint D_800DC480[2];

void func_800B3A38(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC480[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC480[1]);
    }
}

extern SnoboPoint D_800DC498[2];

void func_800B3C8C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC498[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC498[1]);
    }
}

void func_800ADA8C(s16 id, s16 kind, SnoboPoint* point);
extern SnoboPoint D_800DC4B0;
extern SnoboPoint D_800DC4BC[2];

void func_800B3EE0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC4B0);
        func_800ADA8C(id, 3, &D_800DC4BC[0]);
        func_800ADA8C(id, 2, &D_800DC4BC[1]);
    }
}

extern SnoboPoint D_800DC4D4[2];

void func_800B4064(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC4D4[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC4D4[1]);
    }
}

extern SnoboPoint D_800DC4EC[2];

void func_800B42B8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC4EC[0]);
        SnoboSpawnDBC90(id, 0x238, &D_800DC4EC[1]);
    }
}

extern SnoboObjectInit D_800DBD74;

// Makes an object from D_800DBD74. args holds eight words: a position (x, y,
// z), two values for the template and three for the new object (its speed).
// Retail reads them as a plain array, like SnoboSpawnDBDC8.
static inline void SnoboSpawnDBD74(u16 node, s32 angle, s32* args) {
    SnoboObject* obj;

    D_800DBD74.unk1C = angle;
    D_800DBD74.unk24.vx = args[0];
    D_800DBD74.unk24.vy = args[1];
    D_800DBD74.unk24.pad = args[1] + 0x600000;
    D_800DBD74.unk24.vz = args[2];
    D_800DBD74.unk38 = args[3];
    D_800DBD74.unk3C = args[4];
    obj = SnoboSpawnObject(node, &D_800DBD74);
    obj->unk6C = args[5];
    obj->unk74 = args[6];
    obj->unk78 = args[7];
}

extern s32 D_800DC504[8];

void func_800B450C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBD74(id, 0xA38, D_800DC504);
    }
}

extern s32 D_800DC524[8];

void func_800B469C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBD74(id, 0x1238, D_800DC524);
    }
}

extern s32 D_800DC544[8];

void func_800B482C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBD74(id, 0xA38, D_800DC544);
    }
}

extern s32 D_800DC564[8];

void func_800B49BC(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBD74(id, 0x1238, D_800DC564);
    }
}

extern s32 D_800DC584[8];

void func_800B4B4C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBD74(id, 0xA38, D_800DC584);
    }
}

extern s32 D_800DC5A4[2][8];

void func_800B4CDC(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBD74(id, 0xA38, D_800DC5A4[0]);
        SnoboSpawnDBD74(id, 0x1238, D_800DC5A4[1]);
    }
}

extern SnoboObjectInit D_800DBDC8;

// Makes an object from D_800DBDC8. args holds seven words: the position (x,
// y, z), the values for unk38 and unk3C, then the new object's unk6C and
// unk74. Retail reads them as a plain array: args[0] is not a struct member,
// so the scheduler moves it above the stores to the previous object.
static inline void SnoboSpawnDBDC8(u16 node, s32 angle, s32* args) {
    SnoboObject* obj;

    D_800DBDC8.unk1C = angle;
    D_800DBDC8.unk24.vx = args[0];
    D_800DBDC8.unk24.vy = args[1];
    D_800DBDC8.unk24.pad = args[1] + 0x600000;
    D_800DBDC8.unk24.vz = args[2];
    D_800DBDC8.unk38 = args[3];
    D_800DBDC8.unk3C = args[4];
    obj = SnoboSpawnObject(node, &D_800DBDC8);
    obj->unk6C = args[5];
    obj->unk74 = args[6];
}

extern s32 D_800DC5FC[7];

void func_800B4FE4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBDC8(id, 0xD8E, D_800DC5FC);
    }
}

extern s32 D_800DC624[7];

void func_800B5164(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBDC8(id, 0x58E, D_800DC624);
    }
}

extern s32 D_800DC658[2][7];

void func_800B52E4(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBDC8(id, 0xD8E, D_800DC658[0]);
        SnoboSpawnDBDC8(id, 0xD8E, D_800DC658[1]);
    }
}

extern SnoboObjectInit D_800DBB70;

static inline void SnoboSpawnDBB70(u16 node, s32 angle, SnoboPoint* point) {
    D_800DBB70.unk1C = angle;
    D_800DBB70.unk24.vx = point->vx;
    D_800DBB70.unk24.vy = point->vy;
    D_800DBB70.unk24.vz = point->vz;
    SnoboSpawnObject(node, &D_800DBB70);
}

extern SnoboPoint D_800DC69C[2];

void func_800B55D0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBB70(id, 0x98E, &D_800DC69C[0]);
        SnoboSpawnDBB70(id, 0x98E, &D_800DC69C[1]);
    }
}

extern s32 D_800DC6B4[2][7];

void func_800B5824(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBDC8(id, 0x58E, D_800DC6B4[0]);
        SnoboSpawnDBDC8(id, 0xD8E, D_800DC6B4[1]);
    }
}

extern SnoboPoint D_800DC71C[2];

void func_800B5B10(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBB70(id, 0x98E, &D_800DC71C[0]);
        SnoboSpawnDBB70(id, 0x98E, &D_800DC71C[1]);
    }
}

extern s32 D_800DC734[2][7];

void func_800B5D64(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBDC8(id, 0xD8E, D_800DC734[0]);
        SnoboSpawnDBDC8(id, 0x58E, D_800DC734[1]);
    }
}

extern SnoboPoint D_800DC76C;

void func_800B6050(s32 id, s32 first) {
    if (first != 0 && D_801027A2 >= 0x51) {
        SnoboSpawnDBCD8(id, 3, 0x955, &D_800DC76C);
    }
}

void func_800B61C8(void) {
    s32 speed;

    D_800DB1D4.unkC = 0xB;
    speed = D_800DB1D4.unk34.vy;
    if (speed < 0) {
        speed = -speed;
    }
    if (speed < 0x40000) {
        speed = 0x40000;
    }
    D_800DB1D4.unk34.vy = speed;
    func_800A1300(2, 0x10C, 0);
}

extern SnoboObjectInit D_800DBBB8;

static inline void SnoboSpawnDBBB8(u16 node, s32 angle, SnoboPoint* point) {
    D_800DBBB8.unk0 = 0xF8;
    D_800DBBB8.unk1C = angle;
    D_800DBBB8.unk24.vx = point->vx;
    D_800DBBB8.unk24.vz = point->vz;
    D_800DBBB8.unk24.vy = point->vy;
    D_800DBBB8.unk24.pad = point->vy + 0x400000;
    SnoboSpawnObject(node, &D_800DBBB8);
}

extern SnoboPoint D_800DC778;

void func_800B6228(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0xD1C, &D_800DC778);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

static inline void SnoboSpawnDBBB8Kind(u16 node, s32 kind, s32 angle, SnoboPoint* point) {
    D_800DBBB8.unk0 = kind;
    D_800DBBB8.unk1C = angle;
    D_800DBBB8.unk24.vx = point->vx;
    D_800DBBB8.unk24.vz = point->vz;
    D_800DBBB8.unk24.vy = point->vy;
    D_800DBBB8.unk24.pad = point->vy + 0x400000;
    SnoboSpawnObject(node, &D_800DBBB8);
}

void func_800B63E0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0xD1C, &D_800DC784[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0xD1C, &D_800DC784[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

static inline void SnoboSpawnDBC00(u16 node, s32 kind, s32 angle, SnoboPoint* point) {
    D_800DBC00.unk0 = kind;
    D_800DBC00.unk1C = angle;
    D_800DBC00.unk24.vx = point->vx;
    D_800DBC00.unk24.vy = point->vy;
    D_800DBC00.unk24.vz = point->vz;
    D_800DBC00.unk24.pad = point->vy + 0x400000;
    SnoboSpawnObject(node, &D_800DBC00);
}

void func_800B66D8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0xD1C, &D_800DC79C[0]);
        SnoboSpawnDBC00(id, 0xF9, 0xD1C, &D_800DC79C[1]);
        SnoboSpawnDBC00(id, 0xFC, 0x151C, &D_800DC79C[2]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B6B10(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0x51C, &D_800DC7C0[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0x51C, &D_800DC7C0[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

extern SnoboPoint D_800DC7D8;

void func_800B6E08(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0x51C, &D_800DC7D8);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B6FC0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0x51C, &D_800DC7E4[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0x51C, &D_800DC7E4[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B72B8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0x51C, &D_800DC7FC[0]);
        SnoboSpawnDBC00(id, 0xFF, 0x51C, &D_800DC7FC[1]);
        SnoboSpawnDBC00(id, 0xF9, 0xD1C, &D_800DC7FC[2]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B76F0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0x51C, &D_800DC820[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0x51C, &D_800DC820[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B79E8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0x51C, &D_800DC838[0]);
        SnoboSpawnDBC00(id, 0xFC, 0x51C, &D_800DC838[1]);
        SnoboSpawnDBC00(id, 0xFF, 0xD1C, &D_800DC838[2]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B7E20(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0x51C, &D_800DC85C[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0x51C, &D_800DC85C[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B8118(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0x51C, &D_800DC874[0]);
        SnoboSpawnDBC00(id, 0xFC, 0x51C, &D_800DC874[1]);
        SnoboSpawnDBC00(id, 0xFF, 0xD1C, &D_800DC874[2]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

extern SnoboPoint D_800DC898[4];

void func_800B8550(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0x51C, &D_800DC898[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0x51C, &D_800DC898[1]);
        SnoboSpawnDBC00(id, 0xF9, 0x51C, &D_800DC898[2]);
        SnoboSpawnDBC00(id, 0xFC, 0xD1C, &D_800DC898[3]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

extern SnoboPoint D_800DC8C8;

void func_800B8AC8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0xD1C, &D_800DC8C8);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B8C80(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0xD1C, &D_800DC8D4[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0xD1C, &D_800DC8D4[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

extern SnoboPoint D_800DC8EC[5];

void func_800B8F78(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8(id, 0xD1C, &D_800DC8EC[0]);
        SnoboSpawnDBC00(id, 0xFF, 0x151C, &D_800DC8EC[1]);
        SnoboSpawnDBC00(id, 0xFC, 0x151C, &D_800DC8EC[2]);
        SnoboSpawnDBC00(id, 0xFC, 0xD1C, &D_800DC8EC[3]);
        SnoboSpawnDBC00(id, 0xFF, 0xD1C, &D_800DC8EC[4]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

void func_800B9630(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBBB8Kind(id, 0xFB, 0xD1C, &D_800DC928[0]);
        SnoboSpawnDBBB8Kind(id, 0xFE, 0xD1C, &D_800DC928[1]);
    }
    if (D_8010281C == id && (u8)D_800DB1D4.unkC != 0xB && ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > 0x240) {
        func_800B61C8();
    }
}

extern SnoboObjectInit D_800DBC48;

static inline void SnoboSpawnDBC48(u16 node, s32 kind, s32 angle, SnoboPoint* point) {
    D_800DBC48.unk0 = kind;
    D_800DBC48.unk1C = angle;
    D_800DBC48.unk24.vx = point->vx;
    D_800DBC48.unk24.vy = point->vy;
    D_800DBC48.unk24.vz = point->vz;
    SnoboSpawnObject(node, &D_800DBC48);
}

extern SnoboPoint D_800DC940[2];

void func_800B9928(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DC940[0]);
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DC940[1]);
    }
}

extern SnoboPoint D_800DC958[2];

void func_800B9B94(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DC958[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DC958[1]);
    }
}

extern SnoboPoint D_800DC988[2];

void func_800B9E00(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DC988[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DC988[1]);
    }
}

extern SnoboPoint D_800DC9B8[2];

void func_800BA06C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DC9B8[0]);
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DC9B8[1]);
    }
}

extern SnoboPoint D_800DC9D0[2];

void func_800BA2D8(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DC9D0[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DC9D0[1]);
    }
}

extern SnoboPoint D_800DC9E8[2];

void func_800BA544(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DC9E8[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DC9E8[1]);
    }
}

extern SnoboPoint D_800DCA18[2];

void func_800BA7B0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DCA18[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DCA18[1]);
    }
}

extern SnoboPoint D_800DCA30[2];

void func_800BAA1C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DCA30[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DCA30[1]);
    }
}

extern SnoboPoint D_800DCA6C[3];

void func_800BAC88(s32 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 2, &D_800DCA6C[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DCA6C[1]);
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DCA6C[2]);
    }
}

extern SnoboPoint D_800DCAB4[2];

void func_800BAF30(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DCAB4[0]);
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DCAB4[1]);
    }
}

extern SnoboPoint D_800DCAE4[2];

void func_800BB19C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC48(id, 0x101, 0xE00, &D_800DCAE4[0]);
        SnoboSpawnDBC48(id, 0x102, 0xE00, &D_800DCAE4[1]);
    }
}

extern SnoboPoint D_800DCAFC;

void func_800BB408(s32 id, s32 first) {
    if (first != 0 && D_801027A2 >= 0x51) {
        SnoboSpawnDBCD8(id, 3, 0x785, &D_800DCAFC);
    }
}

void func_800BB580(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD38[0].vx;
        D_800DBA98.unk24.pad = D_800DCD38[0].vy;
        D_800DBA98.unk24.vy = D_800DCD38[0].vy;
        D_800DBA98.unk24.vz = D_800DCD38[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD38[1].vx;
        D_800DBA98.unk24.pad = D_800DCD38[1].vy;
        D_800DBA98.unk24.vy = D_800DCD38[1].vy;
        D_800DBA98.unk24.vz = D_800DCD38[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD38[2].vx;
        D_800DBA98.unk24.pad = D_800DCD38[2].vy;
        D_800DBA98.unk24.vy = D_800DCD38[2].vy;
        D_800DBA98.unk24.vz = D_800DCD38[2].vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

void func_800BB964(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD5C[0].vx;
        D_800DBA98.unk24.pad = D_800DCD5C[0].vy;
        D_800DBA98.unk24.vy = D_800DCD5C[0].vy;
        D_800DBA98.unk24.vz = D_800DCD5C[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD5C[1].vx;
        D_800DBA98.unk24.pad = D_800DCD5C[1].vy;
        D_800DBA98.unk24.vy = D_800DCD5C[1].vy;
        D_800DBA98.unk24.vz = D_800DCD5C[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

void func_800BBC00(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD74[0].vx;
        D_800DBA98.unk24.pad = D_800DCD74[0].vy;
        D_800DBA98.unk24.vy = D_800DCD74[0].vy;
        D_800DBA98.unk24.vz = D_800DCD74[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD74[1].vx;
        D_800DBA98.unk24.pad = D_800DCD74[1].vy;
        D_800DBA98.unk24.vy = D_800DCD74[1].vy;
        D_800DBA98.unk24.vz = D_800DCD74[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD74[2].vx;
        D_800DBA98.unk24.pad = D_800DCD74[2].vy;
        D_800DBA98.unk24.vy = D_800DCD74[2].vy;
        D_800DBA98.unk24.vz = D_800DCD74[2].vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

void func_800BBFE4(s32 id, s32 first) {
    if (first != 0) {
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD98[0].vx;
        D_800DBA98.unk24.pad = D_800DCD98[0].vy;
        D_800DBA98.unk24.vy = D_800DCD98[0].vy;
        D_800DBA98.unk24.vz = D_800DCD98[0].vz;
        SnoboSpawnObject(id, &D_800DBA98);
        D_800DBA98.unk0 = 0xEC;
        D_800DBA98.unk1C = 0x12AB;
        D_800DBA98.unk34 = func_800ABBE0;
        D_800DBA98.unk24.vx = D_800DCD98[1].vx;
        D_800DBA98.unk24.pad = D_800DCD98[1].vy;
        D_800DBA98.unk24.vy = D_800DCD98[1].vy;
        D_800DBA98.unk24.vz = D_800DCD98[1].vz;
        SnoboSpawnObject(id, &D_800DBA98);
    }
}

extern SnoboPoint D_800DCDB0[2];

void func_800BC280(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBAE0(id, 0xEC, 0x2AB, &D_800DCDB0[0]);
        SnoboSpawnDBAE0(id, 0xEC, 0x2AB, &D_800DCDB0[1]);
    }
}

void func_800BC4EC(void) {
    s32* flags = (s32*)D_80100F34;
    s32 i;

    for (i = 0x96; i != -1; i--) {
        *flags++ = 0;
    }
    D_80101190 = 0;
}

void func_800BC51C(s32 point) {
    s16 id = point;
    s32 first = 0;

    if (D_80100F34[id] == 0) {
        first = 1;
        D_80100F34[id] = 1;
    }
    if (D_800DCDC8[id] != NULL) {
        D_800DCDC8[id](id, first);
    }
}

void func_800BC58C(void) {
    SnoboObject* obj = D_800FFDB0;
    s32 i;

    for (i = 0x1F; i != -1; i--) {
        obj->unk0 = 0;
        obj++;
    }
    D_80100F30 = 0;
}

void func_800BC5BC(SnoboDrawList* list) {
    SnoboPoint* playerPos = (SnoboPoint*)list->unk29C;
    s32 i = 0;
    SnoboObject* obj = D_800FFDB0;
    MATRIX* matrix = (MATRIX*)&list->unk44;
    MATRIX* view = &list->unk84;
    SnoboTmdEntry* entry;
    s16* element;
    s32 value;
    s32 radius;
    s32 side;
    s32 work;
    s16 drawIndex;
    s32 playerY;
    s32 state;

    list->unk24 = D_8010281C;
    list->unk2 = (u8)D_801028F4;
    playerPos->vx = D_800DB1D4.unk24.vx >> 12;
    playerPos->vy = D_800DB1D4.unk24.vy >> 12;
    playerPos->vz = D_800DB1D4.unk24.vz >> 12;
    for (; i < 32; i++, obj++) {
        if (!obj->unk0) {
            continue;
        }
        if (obj->unk2 < list->unk24) {
            obj->unk0 = 0;
            D_80100F30 = i;
            continue;
        }
        if (list->unk2 && obj->unk38 != NULL) {
            obj->unk38(obj);
            if (!obj->unk0) {
                continue;
            }
        }
        if (obj->unk8A & 1) {
            continue;
        }
        if (!obj->unk24) {
            RotMatrixYXZ((SVECTOR*)&obj->unk1E, matrix);
            value = obj->unk8;
            if (value) {
                element = (s16*)matrix;
                for (work = 8; work != -1; work--) {
                    *element <<= value;
                    element++;
                }
            }
            obj->unk4C = *(MATRIX*)&list->unk44;
            obj->unk24 = 1;
        } else {
            *(MATRIX*)&list->unk44 = obj->unk4C;
        }
        list->unk54.vy = (obj->unk28 >> 12) - list->unk18.vx;
        list->unk54.vz = (obj->unk2C >> 12) - list->unk18.vy;
        list->unk54.pad = (obj->unk30 >> 12) - list->unk18.vz;
        gte_SetRotMatrix(view);
        gte_ldclmv(matrix);
        gte_rtir();
        gte_stclmv(matrix);
        gte_ldclmv((s16*)&list->unk44 + 1);
        gte_rtir();
        gte_stclmv((s16*)&list->unk44 + 1);
        gte_ldclmv((s16*)&list->unk44 + 2);
        gte_rtir();
        gte_stclmv((s16*)&list->unk44 + 2);
        gte_SetTransMatrix(view);
        gte_ldlv0(&list->unk54.vy);
        gte_rt();
        gte_stlvl(&list->unk54.vy);
        drawIndex = D_80102954;
        D_80102954 = drawIndex + 1;
        entry = &D_80101194[drawIndex];
        entry->unk0 = *(MATRIX*)&list->unk44;
        entry->unk20 = 0;
        entry->unk22 = obj->unk4;
        entry->unk24 = obj->unkC;
        entry->unk28 = obj->unk10;
        if (obj->unk6) {
            SnoboTmdEntry* secondEntry;
            s16 secondIndex;
            secondIndex = D_80102954++;
            secondEntry = &D_80101194[secondIndex];
            secondEntry->unk20 = 2;
            secondEntry->unk22 = obj->unk6;
            secondEntry->unk24 = obj->unkC;
            secondEntry->unk28 = obj->unk10;
        }
        if (!obj->unk14 || obj->unk2 != list->unk24) {
            continue;
        }
        switch ((u8)D_800DB1D4.unkC) {
        case 10:
        case 12:
        case 14:
            if (D_800DB1D4.unkE < 8) {
                continue;
            }
            break;
        }
        value = obj->unk2C >> 12;
        work = value - obj->unk16;
        playerY = playerPos->vy;
        if (playerY < work) {
            continue;
        }
        work = value + 0x100;
        if (work < playerY) {
            continue;
        }
        work = value - obj->unk18;
        side = playerY < work;
        radius = obj->unk14;
        value = playerPos->vx - (obj->unk28 >> 12);
        work = value < 0 ? -value : value;
        if (radius < work) {
            continue;
        }
        value = playerPos->vz - (obj->unk30 >> 12);
        value = value < 0 ? -value : value;
        if (radius < value) {
            continue;
        }
        if (radius < SquareRoot0(work * work + value * value)) {
            continue;
        }
        obj->unk1 |= 1;
        if (obj->unk1A == 0xFF) {
            continue;
        }
        func_800A180C();
        if (D_800DB1D4.unk14 > 0x100) {
            obj->unk1 |= 2;
            obj->unk7C = D_800DB1D4.unk34.vx;
            obj->unk80 = D_800DB1D4.unk34.vz;
            side += 2;
        }
        // Select a response byte from unk1A through unk1D.
        state = *((u8*)obj + side + 0x1A);
        if (state) {
            work = state;
            if (work == 0x80) {
                if ((u8)D_800DB1D4.unkC == 11) {
                    work = 12;
                } else {
                    work = D_800DB1D4.unk14 > 0x280 ? 8 : 12;
                }
            }
            if (work == 8) {
                if ((s16)(D_801027C8 % 12) >= 6) {
                    work = 9;
                }
                D_800DB1D4.unk34.vx -= D_800DB1D4.unk34.vx >> 1;
                D_800DB1D4.unk34.vz -= D_800DB1D4.unk34.vz >> 1;
            }
            D_800DB1D4.unkC = work;
        } else {
            D_800DB1D4.unk34.vz = 0;
            D_800DB1D4.unk34.vx = 0;
        }
    }
}

void func_800AD3F8(SnoboObject* obj);

void func_800BCD30(SnoboObject* obj) {
    s32 dx;
    s32 dz;

    obj->unk8A = (obj->unk2 - D_8010281C < 3) ? 0 : -1;
    dx = (D_800DB1D4.unk24.vx - obj->unk28) >> 12;
    dz = (D_800DB1D4.unk24.vz - obj->unk30) >> 12;
    if (SquareRoot0(dx * dx + dz * dz) < D_800DB1D4.unk14 + 0x400) {
        obj->unk38 = func_800AD3F8;
        if ((s32)obj->unk3C & 1) {
            obj->unk14 = 0x60;
        } else {
            obj->unk14 = 0x40;
        }
        obj->unk16 = 0x100;
        obj->unk18 = 0x100;
    }
}

void func_800AD70C(SnoboObject* obj);

void func_800BCE0C(SnoboObject* obj) {
    if (obj->unk2 - D_8010281C < 4) {
        if (--obj->unk84 != -1) {
            obj->unk8A = -1;
        } else {
            obj->unk14 = 0xA0;
            obj->unk8A = 0;
            obj->unk70 = 0x8000;
            obj->unk88 = 0;
            obj->unk84 = obj->unk48;
            obj->unk28 = (s32)obj->unk3C;
            obj->unk2C = ((rand() & 0xF) << 16) + (s32)obj->unk40;
            obj->unk30 = (s32)obj->unk44;
            obj->unk38 = func_800AD70C;
        }
    }
}

extern SnoboPoint D_800DBFDC;
extern SnoboObjectInit D_800DBB28;

void func_800BCECC(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB28.unk0 = 0xED;
        D_800DBB28.unk1C = 0xADC;
        D_800DBB28.unk24.vx = D_800DBFDC.vx;
        D_800DBB28.unk24.vy = D_800DBFDC.vy;
        D_800DBB28.unk24.vz = D_800DBFDC.vz;
        SnoboSpawnObject(id, &D_800DBB28);
    }
}

extern SnoboPoint D_800DC090;

void func_800BD008(s32 id, s32 first) {
    if (first != 0) {
        D_800DBAE0.unk0 = 0xEA;
        D_800DBAE0.unk1C = 0x726;
        D_800DBAE0.unk24.vx = D_800DC090.vx;
        D_800DBAE0.unk24.vy = D_800DC090.vy;
        D_800DBAE0.unk24.vz = D_800DC090.vz;
        SnoboSpawnObject(id, &D_800DBAE0);
    }
}

extern SnoboPoint D_800DC0B4;

void func_800BD144(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB28.unk0 = 0xED;
        D_800DBB28.unk1C = 0xF1E;
        D_800DBB28.unk24.vx = D_800DC0B4.vx;
        D_800DBB28.unk24.vy = D_800DC0B4.vy;
        D_800DBB28.unk24.vz = D_800DC0B4.vz;
        SnoboSpawnObject(id, &D_800DBB28);
    }
}

void func_800BD280(void) {}

extern SnoboPoint D_800DC0C0;

void func_800BD288(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB28.unk0 = 0xEF;
        D_800DBB28.unk1C = 0xB90;
        D_800DBB28.unk24.vx = D_800DC0C0.vx;
        D_800DBB28.unk24.vy = D_800DC0C0.vy;
        D_800DBB28.unk24.vz = D_800DC0C0.vz;
        SnoboSpawnObject(id, &D_800DBB28);
    }
}

void func_800BD3C4(void) {}

extern SnoboPoint D_800DC120;

void func_800BD3CC(s32 id, s32 first) {
    if (first != 0) {
        D_800DBAE0.unk0 = 0xEA;
        D_800DBAE0.unk1C = 0xE00;
        D_800DBAE0.unk24.vx = D_800DC120.vx;
        D_800DBAE0.unk24.vy = D_800DC120.vy;
        D_800DBAE0.unk24.vz = D_800DC120.vz;
        SnoboSpawnObject(id, &D_800DBAE0);
    }
}

void func_800BD508(void) {}

void func_800BD510(void) {}

void func_800B18B0(s32 id);

void func_800BD518(s32 id, s32 first) {
    if (first != 0) {
        func_800B18B0(id);
    }
}

extern SnoboPoint D_800DC2AC;

void func_800BD53C(s32 id, s32 first) {
    if (first != 0) {
        D_800DBAE0.unk0 = 0xEC;
        D_800DBAE0.unk1C = 0xF55;
        D_800DBAE0.unk24.vx = D_800DC2AC.vx;
        D_800DBAE0.unk24.vy = D_800DC2AC.vy;
        D_800DBAE0.unk24.vz = D_800DC2AC.vz;
        SnoboSpawnObject(id, &D_800DBAE0);
    }
}

extern SnoboPoint D_800DC2DC;
extern SnoboObjectInit D_800DBC90;

void func_800BD678(s32 id, s32 first) {
    if (first != 0) {
        D_800DBC90.unk1C = 0x238;
        D_800DBC90.unk24.vx = D_800DC2DC.vx;
        D_800DBC90.unk24.vy = D_800DC2DC.vy;
        D_800DBC90.unk24.vz = D_800DC2DC.vz;
        SnoboSpawnObject(id, &D_800DBC90);
    }
}

extern SnoboPoint D_800DC2E8;
extern SnoboPoint D_800DC2F4;

void func_800BD7A8(s32 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 0, &D_800DC2F4);
        SnoboSpawnDBC90(id, 0x238, &D_800DC2E8);
    }
}

extern SnoboPoint D_800DC300;
extern SnoboPoint D_800DC30C;

void func_800BD908(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC300);
        func_800ADA8C(id, 1, &D_800DC30C);
    }
}

extern SnoboPoint D_800DC318;
extern SnoboPoint D_800DC324;

void func_800BDA64(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC318);
        func_800ADA8C(id, 0, &D_800DC324);
    }
}

extern SnoboPoint D_800DC330;
extern SnoboPoint D_800DC33C;

void func_800BDBC0(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC330);
        func_800ADA8C(id, 1, &D_800DC33C);
    }
}

extern SnoboPoint D_800DC348;
extern SnoboPoint D_800DC354;

void func_800BDD1C(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC348);
        func_800ADA8C(id, 0, &D_800DC354);
    }
}

extern SnoboPoint D_800DC360;
extern SnoboPoint D_800DC36C;

void func_800BDE78(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC360);
        func_800ADA8C(id, 1, &D_800DC36C);
    }
}

extern SnoboPoint D_800DC378;

void func_800BDFD4(s16 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 0, &D_800DC378);
    }
}

extern SnoboPoint D_800DC384;

void func_800BE008(s32 id, s32 first) {
    if (first != 0) {
        D_800DBC90.unk1C = 0x238;
        D_800DBC90.unk24.vx = D_800DC384.vx;
        D_800DBC90.unk24.vy = D_800DC384.vy;
        D_800DBC90.unk24.vz = D_800DC384.vz;
        SnoboSpawnObject(id, &D_800DBC90);
    }
}

extern SnoboPoint D_800DC3D8;

void func_800BE138(s16 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 2, &D_800DC3D8);
    }
}

extern SnoboPoint D_800DC408[2];

void func_800BE16C(s16 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 3, &D_800DC408[0]);
        func_800ADA8C(id, 0, &D_800DC408[1]);
    }
}

extern SnoboPoint D_800DC420;

void func_800BE1C8(s32 id, s32 first) {
    if (first != 0) {
        D_800DBC90.unk1C = 0x238;
        D_800DBC90.unk24.vx = D_800DC420.vx;
        D_800DBC90.unk24.vy = D_800DC420.vy;
        D_800DBC90.unk24.vz = D_800DC420.vz;
        SnoboSpawnObject(id, &D_800DBC90);
    }
}

extern SnoboPoint D_800DC42C;
extern SnoboPoint D_800DC438;

void func_800BE2F8(s32 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 1, &D_800DC438);
        SnoboSpawnDBC90(id, 0x238, &D_800DC42C);
    }
}

extern SnoboPoint D_800DC450;
extern SnoboPoint D_800DC444;

void func_800BE458(s32 id, s32 first) {
    if (first != 0) {
        SnoboSpawnDBC90(id, 0x238, &D_800DC450);
        func_800ADA8C(id, 0, &D_800DC444);
    }
}

extern SnoboPoint D_800DC45C[2];

void func_800BE5B4(s16 id, s32 first) {
    if (first != 0) {
        func_800ADA8C(id, 2, &D_800DC45C[0]);
        func_800ADA8C(id, 1, &D_800DC45C[1]);
    }
}

extern SnoboPoint D_800DC474;

void func_800BE610(s32 id, s32 first) {
    if (first != 0) {
        D_800DBC90.unk1C = 0x238;
        D_800DBC90.unk24.vx = D_800DC474.vx;
        D_800DBC90.unk24.vy = D_800DC474.vy;
        D_800DBC90.unk24.vz = D_800DC474.vz;
        SnoboSpawnObject(id, &D_800DBC90);
    }
}

extern SnoboPoint D_800DC5E4;
extern SnoboObjectInit D_800DBB70;

void func_800BE740(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC5E4.vx;
        D_800DBB70.unk24.vy = D_800DC5E4.vy;
        D_800DBB70.unk24.vz = D_800DC5E4.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC5F0;

void func_800BE870(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC5F0.vx;
        D_800DBB70.unk24.vy = D_800DC5F0.vy;
        D_800DBB70.unk24.vz = D_800DC5F0.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC618;

void func_800BE9A0(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC618.vx;
        D_800DBB70.unk24.vy = D_800DC618.vy;
        D_800DBB70.unk24.vz = D_800DC618.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC640;

void func_800BEAD0(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC640.vx;
        D_800DBB70.unk24.vy = D_800DC640.vy;
        D_800DBB70.unk24.vz = D_800DC640.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC64C;

void func_800BEC00(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC64C.vx;
        D_800DBB70.unk24.vy = D_800DC64C.vy;
        D_800DBB70.unk24.vz = D_800DC64C.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC690;

void func_800BED30(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC690.vx;
        D_800DBB70.unk24.vy = D_800DC690.vy;
        D_800DBB70.unk24.vz = D_800DC690.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC6EC;

void func_800BEE60(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC6EC.vx;
        D_800DBB70.unk24.vy = D_800DC6EC.vy;
        D_800DBB70.unk24.vz = D_800DC6EC.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC6F8;

void func_800BEF90(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC6F8.vx;
        D_800DBB70.unk24.vy = D_800DC6F8.vy;
        D_800DBB70.unk24.vz = D_800DC6F8.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC704;

void func_800BF0C0(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC704.vx;
        D_800DBB70.unk24.vy = D_800DC704.vy;
        D_800DBB70.unk24.vz = D_800DC704.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

extern SnoboPoint D_800DC710;

void func_800BF1F0(s32 id, s32 first) {
    if (first != 0) {
        D_800DBB70.unk1C = 0x98E;
        D_800DBB70.unk24.vx = D_800DC710.vx;
        D_800DBB70.unk24.vy = D_800DC710.vy;
        D_800DBB70.unk24.vz = D_800DC710.vz;
        SnoboSpawnObject(id, &D_800DBB70);
    }
}

void func_800AD8F0(s16 id, s16 angle, s16 flags, SnoboPoint* pos);

extern SnoboPoint D_800DC970[2];

void func_800BF320(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 0, &D_800DC970[0]);
        func_800AD8F0(id, 0x600, 1, &D_800DC970[1]);
    }
}

extern SnoboPoint D_800DC9A0[2];

void func_800BF384(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 0, &D_800DC9A0[0]);
        func_800AD8F0(id, 0x600, 1, &D_800DC9A0[1]);
    }
}

extern SnoboPoint D_800DCA00;

void func_800BF3E8(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 3, &D_800DCA00);
    }
}

extern SnoboPoint D_800DCA0C;

void func_800BF420(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 2, &D_800DCA0C);
    }
}

extern SnoboPoint D_800DCA48[2];

void func_800BF458(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 1, &D_800DCA48[0]);
        func_800AD8F0(id, 0x600, 0, &D_800DCA48[1]);
    }
}

extern SnoboPoint D_800DCA60;

void func_800BF4BC(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 3, &D_800DCA60);
    }
}

extern SnoboPoint D_800DCA90;

void func_800BF4F4(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 3, &D_800DCA90);
    }
}

extern SnoboPoint D_800DCA9C;

void func_800BF52C(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 2, &D_800DCA9C);
    }
}

extern SnoboPoint D_800DCAA8;

void func_800BF564(s16 id, s32 first) {
    if (first != 0) {
        func_800AD8F0(id, 0x600, 1, &D_800DCAA8);
    }
}

extern s16 D_800DCACC[];

void func_800BF59C(s32 id, s32 first) {
    s32 idx;
    s32 speed;

    if (id == D_8010281C) {
        idx = (D_801027C8 - 0x3C) >> 1;
        if (idx >= 0 && (u8)D_800DB1D4.unkC != 0xB &&
            ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > D_800DCACC[idx]) {
            D_800DB1D4.unkC = 0xB;
            speed = D_800DB1D4.unk34.vy;
            if (speed < 0) {
                speed = -speed;
            }
            if (speed < 0x40000) {
                speed = 0x40000;
            }
            D_800DB1D4.unk34.vy = speed;
            func_800A1300(2, 0x10C, 0);
        }
    }
}

void func_800BF670(s32 id, s32 first) {
    s32 idx;
    s32 speed;

    if (id == D_8010281C) {
        idx = (D_801027C8 - 0x30) >> 1;
        if (idx >= 0 && (u8)D_800DB1D4.unkC != 0xB &&
            ((D_800DB1D4.unk18 - D_800DB1D4.unk24.vy) >> 12) > D_800DCACC[idx]) {
            D_800DB1D4.unkC = 0xB;
            speed = D_800DB1D4.unk34.vy;
            if (speed < 0) {
                speed = -speed;
            }
            if (speed < 0x40000) {
                speed = 0x40000;
            }
            D_800DB1D4.unk34.vy = speed;
            func_800A1300(2, 0x10C, 0);
        }
    }
}

void func_800BF744(s32 id, s32 first) {
    if (first != 0) {
        func_800A1300(4, 0xCD, 0);
    }
}

void func_800AD584(s16 id, s16 angle, s16 flags, VECTOR* pos);

extern VECTOR D_800DCB08[3];

void func_800BF770(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 0, &D_800DCB08[0]);
        func_800AD584(id, 0xA00, 2, &D_800DCB08[1]);
        func_800AD584(id, 0x400, 3, &D_800DCB08[2]);
    }
}

extern VECTOR D_800DCB38[2];

void func_800BF7E8(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0x800, 0, &D_800DCB38[0]);
        func_800AD584(id, 0x300, 2, &D_800DCB38[1]);
    }
}

extern VECTOR D_800DCB58[3];

void func_800BF84C(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0xC00, 2, &D_800DCB58[0]);
        func_800AD584(id, 0, 1, &D_800DCB58[1]);
        func_800AD584(id, 0x700, 2, &D_800DCB58[2]);
    }
}

extern VECTOR D_800DCB88[2];

void func_800BF8C4(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0x600, 2, &D_800DCB88[0]);
        func_800AD584(id, 0xC00, 2, &D_800DCB88[1]);
    }
}

extern VECTOR D_800DCBA8[2];

void func_800BF928(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0x600, 2, &D_800DCBA8[0]);
        func_800AD584(id, 0xC00, 2, &D_800DCBA8[1]);
    }
}

extern VECTOR D_800DCBC8[4];

// The third call passes an address in the middle of the second record. The
// last record of the table is never read.
void func_800BF98C(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0xE00, 0, &D_800DCBC8[0]);
        func_800AD584(id, 0x700, 0, &D_800DCBC8[1]);
        func_800AD584(id, 0x100, 0, (VECTOR*)&D_800DCBC8[1].vz);
        func_800AD584(id, 0x300, 0, &D_800DCBC8[2]);
    }
}

extern VECTOR D_800DCC08[3];

void func_800BFA18(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 2, &D_800DCC08[0]);
        func_800AD584(id, 0x800, 2, &D_800DCC08[1]);
        func_800AD584(id, 0x400, 3, &D_800DCC08[2]);
    }
}

extern VECTOR D_800DCC38[2];

void func_800BFA90(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 0, &D_800DCC38[0]);
        func_800AD584(id, 0x100, 2, &D_800DCC38[1]);
    }
}

extern VECTOR D_800DCC58[2];

void func_800BFAF4(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 0, &D_800DCC58[0]);
        func_800AD584(id, 0x500, 2, &D_800DCC58[1]);
    }
}

extern VECTOR D_800DCC78[2];

void func_800BFB58(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 0, &D_800DCC78[0]);
        func_800AD584(id, 0, 3, &D_800DCC78[1]);
    }
}

extern VECTOR D_800DCC98[2];

void func_800BFBBC(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 2, &D_800DCC98[0]);
        func_800AD584(id, 0xC00, 0, &D_800DCC98[1]);
    }
}

extern VECTOR D_800DCCB8[2];

void func_800BFC20(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0x300, 2, &D_800DCCB8[0]);
        func_800AD584(id, 0xF00, 3, &D_800DCCB8[1]);
    }
}

extern VECTOR D_800DCCD8[4];

void func_800BFC84(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 0, &D_800DCCD8[0]);
        func_800AD584(id, 0x400, 0, &D_800DCCD8[1]);
        func_800AD584(id, 0x800, 2, &D_800DCCD8[2]);
        func_800AD584(id, 0xC00, 2, &D_800DCCD8[3]);
    }
}

extern VECTOR D_800DCD18[2];

void func_800BFD10(s16 id, s32 first) {
    if (first != 0) {
        func_800AD584(id, 0, 1, &D_800DCD18[0]);
        func_800AD584(id, 0x200, 2, &D_800DCD18[1]);
    }
}

INCLUDE_RODATA("asm/us/mini/snobo/nonmatchings/snobo", D_800A0000);
