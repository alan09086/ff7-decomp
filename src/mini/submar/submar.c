//! PSYQ=3.3 CC1=2.7.2 FORCE_ADDR=true
#include <game.h>
#include <psxsdk/inline_c.h>
#define INLINE_O_WORK_ONLY // the fixed GTE work-register block only
#include <psxsdk/inline_o.h>

// The PS1 links a primitive into an ordering-table entry by hand: the length
// in the top byte of its tag word, and 24-bit links. Natively an entry and a
// tag are two words each, and the links are full pointers.
#ifdef PLATFORM_PSYZ
#define SUBMAR_ADD_PRIM(entry, prim, len) (setlen(prim, len), addPrim(entry, prim))
#endif

typedef struct {
    VECTOR pos;
    s32 unk10;
} SubmarTarget;

typedef struct {
    /* 0x00 */ VECTOR pos; // 20.12 fixed point
    /* 0x10 */ VECTOR unk10;
    /* 0x20 */ SVECTOR unk20;
    /* 0x28 */ u8 unk28[0x10];
    /* 0x38 */ SVECTOR unk38;
    /* 0x40 */ SVECTOR unk40;
    /* 0x48 */ SVECTOR unk48;
    /* 0x50 */ SVECTOR unk50; // from D_800AE8D0.unk0 to the object
    /* 0x58 */ s32 unk58;     // the length of unk50
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60; // an angle, 0x1000 to the full turn
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ SubmarTarget* unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ SVECTOR* trail[5];       // the last positions, newest first
    /* 0xA0 */ SVECTOR trailStorage[5]; // what trail points to
} SubmarObject;                         // size 0xC8

typedef struct Unk800B265C {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 z;
    /* 0x0C */ s32 unkC[3];
    /* 0x18 */ struct Unk800B265C* next;
    /* 0x1C */ s32 unk1C;
} Unk800B265C; // size 0x20

// A run of primitives that is linked into the ordering table in one step.
typedef struct {
    /* 0x0 */ void* first;
    /* 0x4 */ void* last;
} SubmarPrimRun; // size 0x8

// A file on the disc: the first sector and the size in bytes.
typedef struct {
    /* 0x0 */ s32 sector;
    /* 0x4 */ s32 size;
} SubmarFile; // size 0x8

// One cell of the 64 by 64 sea-floor grid.
typedef struct {
    /* 0x0 */ s16 height;
    /* 0x2 */ s16 unk2; // the height of the cell one row down
    /* 0x4 */ s16 unk4; // the height of the cell to the left
    /* 0x6 */ s16 unk6; // the height of the cell to the right
    /* 0x8 */ s16 unk8; // the height of the cell one row up
    /* 0xA */ u16 flags;
    /* 0xC */ s16 unkC;
    /* 0xE */ s16 unkE;
} SubmarCell; // size 0x10

// The scratchpad while func_800A1F9C draws the terrain.
typedef struct {
    /* 0x000 */ SVECTOR vertex[4];
    /* 0x020 */ u8 pad20[0x20];
    /* 0x040 */ u32 xy[4];
    /* 0x050 */ u8 pad50[0x10];
    /* 0x060 */ u32 depthPair[2];
    /* 0x068 */ u8 pad68[0x18];
    /* 0x080 */ s32 clip;
    /* 0x084 */ s32 pad84;
    /* 0x088 */ s32 depth;
    /* 0x08C */ u32 command;
    /* 0x090 */ SVECTOR normal;
    /* 0x098 */ u8 pad98[0x14];
    /* 0x0AC */ s16 x;
    /* 0x0AE */ s16 z;
    /* 0x0B0 */ SVECTOR camera;
    /* 0x0B8 */ SVECTOR light;
    /* 0x0C0 */ CVECTOR fog;
    /* 0x0C4 */ s32 farDistance;
    /* 0x0C8 */ s32 shadeThreshold;
    /* 0x0CC */ SubmarCell cell;
    /* 0x0DC */ u32 ot;
    /* 0x0E0 */ s32 padE0;
    /* 0x0E4 */ s16 maxX;
    /* 0x0E6 */ s16 minX;
    /* 0x0E8 */ s16 maxZ;
    /* 0x0EA */ s16 minZ;
    /* 0x0EC */ u8 padEC[8];
    /* 0x0F4 */ s32 distance;
    /* 0x0F8 */ s32 padF8;
    /* 0x0FC */ u32 side;
    /* 0x100 */ s32 drawSide;
    /* 0x104 */ u32 palette[17];
} SubmarTerrainWork;

u8* func_800A1F9C(void);

// The buttons of one controller.
typedef struct {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 prev;
    /* 0x4 */ u16 pressed;
    /* 0x6 */ u16 repeat; // pressed, plus the auto-repeat of a held button
} SubmarPad;              // size 0x8

typedef struct {
    /* 0x00 */ SVECTOR from;
    /* 0x08 */ SVECTOR to;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
} Unk801BA30C; // size 0x3C

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} Unk800AD95C; // size 0x20

// What func_800A1444 keeps of a TIM file.
typedef struct {
    /* 0x00 */ s32 mode;   // the pixel mode: the low three bits of the flags
    /* 0x04 */ RECT image; // where the pixels went in VRAM
    /* 0x0C */ RECT clut;  // where the palette went
    /* 0x14 */ u16 tpage;
    /* 0x16 */ u16 clutId;
} SubmarTexture; // size 0x18

// A sprite with the draw mode that goes before it.
typedef struct {
    /* 0x00 */ DR_MODE mode;
    /* 0x0C */ SPRT sprt;
} SubmarSprite; // size 0x20

// One block of a TIM file: the palette or the pixels.
typedef struct {
    /* 0x0 */ u32 size;  // of the block, with this header
    /* 0x4 */ RECT rect; // where the block goes in VRAM
    /* 0xC */ u_long data[1];
} SubmarTimBlock;

typedef struct {
    /* 0x00 */ s32 unk0; // 20.12 fixed point, as unk4 and unk8
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ SVECTOR unk14;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ SVECTOR unk24;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34; // flags
    /* 0x38 */ s32 unk38; // state
    /* 0x3C */ s32 unk3C; // timer
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44; // an angle, 0x1000 to the full turn
    /* 0x48 */ s32 unk48;
    /* 0x4C */ SVECTOR unk4C;
    /* 0x54 */ u8* unk54; // an entry of D_800AEAA0
    /* 0x58 */ Unk800B265C* unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ u32 timers[4];
    /* 0x70 */ s32 unk70; // a cell of the grid, as row * 64 + column
} Unk800B08EC;            // size 0x74

// What the level file holds for one Unk800B08EC.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24; // flags
    /* 0x28 */ s32 unk28; // index into D_800AEAA0
    /* 0x2C */ s32 unk2C; // index into D_800B265C
} Unk800B1EB0;            // size 0x30

// A level file (INITDAT0.BIN to INITDAT5.BIN), as loaded at D_800B0E5C.
typedef struct {
    /* 0x0000 */ u8 grid[0x1000]; // one height per cell of the grid
    /* 0x1000 */ s32 unk1000;
    /* 0x1004 */ s32 unk1004; // added to each height of the grid
    /* 0x1008 */ s32 unk1008;
    /* 0x100C */ s32 unk100C;
    /* 0x1010 */ s32 unk1010;
    /* 0x1014 */ s32 unk1014;
    /* 0x1018 */ s32 unk1018;
    /* 0x101C */ s32 unk101C;
    /* 0x1020 */ s32 unk1020;
    /* 0x1024 */ s32 unk1024;
    /* 0x1028 */ s32 unk1028;
    /* 0x102C */ u8 unk102C[0x1C];
    /* 0x1048 */ s32 unk1048;
    /* 0x104C */ u8 unk104C[8];
    /* 0x1054 */ Unk800B1EB0 objs[12];
} SubmarLevel; // size 0x1294

// One entry of D_800AE7E0: the targets that func_800A7D60 moves to, and the
// values it copies out.
typedef struct {
    /* 0x00 */ SVECTOR to;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
} Unk800AE7E0; // size 0x30

// What the game keeps from D_800AE8D0 on. func_800A7468 reaches the flags
// through the address of the whole object, so the members belong to it. Only
// the members that C code reads have a type.
typedef struct {
    /* 0x00 */ VECTOR unk0; // a position, 20.12 fixed point
    /* 0x10 */ s32 unk10;
    /* 0x14 */ SVECTOR unk14;
    /* 0x1C */ SVECTOR unk1C;
    /* 0x24 */ SVECTOR unk24;
    /* 0x2C */ SVECTOR unk2C;
    /* 0x34 */ SVECTOR unk34;
    /* 0x3C */ SVECTOR unk3C; // three angles, added to unk44 for the view
    /* 0x44 */ SVECTOR unk44; // three angles
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ u8 unk52[0xA];
    /* 0x5C */ SVECTOR unk5C;
    /* 0x64 */ SVECTOR unk64;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ u8 unk78[0x10];
    /* 0x88 */ SVECTOR unk88;
    /* 0x90 */ s32 unk90; // a cell of the grid, as row * 64 + column
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98; // picks the entry of D_800AE7E0 whose unk14 differs
    /* 0x9C */ s32 unk9C; // flags
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8; // an index into D_800AE684
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ u8* unkB0; // an entry of D_800AEAA0
    /* 0xB4 */ s32 unkB4[4];
} SubmarState; // size 0xC4, or more

// The level selection and the result returned to the game.
typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u16 unk2;
} SubmarResult;

// Frame counters, elapsed time and the delay before returning to the game.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
} SubmarTime;

typedef struct {
    /* 0x0 */ s16 x[2];
    /* 0x4 */ s16 y[2];
    /* 0x8 */ DVECTOR offset;
} SubmarScreenOffset;

typedef struct {
    DR_MODE mode;
    POLY_G4 poly;
    SubmarSprite tail;
} SubmarGauge;

typedef struct {
    SPRT sprt[2];
    POLY_GT4 poly;
    SPRT tail;
} SubmarAnimatedPanel;

// A draw mode followed by a chain of seven sprites.
typedef struct {
    DR_MODE mode;
    SPRT sprt[7];
} SubmarSpriteChain;

typedef struct {
    SubmarSprite first;
    SubmarSpriteChain chain;
} SubmarPanel;

typedef struct {
    DR_MODE mode;
    TILE tile;
} SubmarFade;

extern SubmarPanel D_800AD9FC;
extern SubmarPanel D_800ADAB4;
extern SubmarAnimatedPanel D_800ADD1C;
extern DR_MODE D_800ADF28;
extern SubmarFade D_800ADF34;
extern SPRT D_800ADF50[15];
extern SPRT D_800AE07C[17];
extern SPRT D_800AE1D0[9];
extern SPRT D_800AE2FC[5];
extern SPRT D_800AE360[8];
extern SPRT D_800AE400[11];
extern SPRT D_800AE4DC[10];

extern s32 D_800AD934;
typedef struct {
    s32 tick;
    s32 frame;
} SubmarAnimation;
extern s32 D_800AD944;
extern SubmarAnimation D_800AD948;
extern s32 D_800AD950;
extern s32 D_800AD954;
extern s32 D_800AD958;
extern SPRT D_800ADB6C[4];
extern SPRT D_800ADBBC[5];
extern SPRT D_800ADC20[5];
extern SPRT D_800ADC84[3];
extern SubmarGauge D_800ADCC0;
extern u16 D_800ADD10[6];
extern SubmarAnimatedPanel D_800ADD8C;
extern SPRT D_800ADDFC[2];
extern SPRT D_800ADE24[2];
extern SPRT D_800ADE4C[2];
extern SPRT D_800ADE74[8];
extern SPRT D_800ADF14;
extern SPRT D_800AE284[6];

extern s16 LIBGTE_CSTBL_rcossin_tbl[];
extern SubmarFile D_800AD330[4];
extern s32 D_800AD350[12]; // sector and size of the six level files
extern s32 D_800AD3B4;
extern s16 D_800AD3B8; // the frame, 0 or 1
extern s16 D_800AD3BA;
extern s16 D_800AD3BC;
extern u16 D_800AD440[5]; // auto-repeat timers
extern u16 D_800AD44C[5]; // the buttons that repeat
extern MATRIX D_800AD3EC;
extern u16 D_800AD40C[]; // arctangent table; its first word is read as data
extern VECTOR D_800AD420;
extern SubmarPad D_800AD458[2];
extern Unk800AD95C D_800AD95C;
extern SubmarSprite D_800AD97C[4];
extern s32 D_800AD8DC;
extern s32 D_800AD8E0;
extern s32 D_800AD8E4;
extern s32 D_800AD8E8;
extern SubmarTexture D_800AD904;
extern SubmarTexture D_800AD91C;
extern s32 D_800AD93C;
extern SubmarPrimRun D_800AE5A4[20];
extern Unk800AE7E0 D_800AE7E0[];
extern SubmarState D_800AE8D0;
extern s32 D_800AE9FC;
extern s32 D_800AEA00;
extern s32 D_800AEA04;
extern s32 D_800AEA08;
extern s32 D_800AEA10;
extern s32 D_800AEA14;
extern s32 D_800AEA18;
extern SubmarPrimRun D_800AE644[];
extern SVECTOR D_800AEA90;
extern SVECTOR D_800AEA98;
extern u8 D_800AEAA0[][0x10];
extern Unk800B08EC D_800B08EC[12];
extern SubmarLevel D_800B0E5C;
extern Unk800B265C D_800B265C[0x80];
extern u8 D_800B365C[0x2000];
extern u8 D_800B565C[0x800];  // a file of D_800AD330 is loaded here
extern DRAWENV D_800B5E5C[2]; // one per frame
extern DISPENV D_800B5F14[2];
extern VECTOR D_800B5F3C;
extern SubmarCell D_800B5F4C[0x1000];
extern MATRIX D_800F5F4C;
extern SubmarObject D_800F5F6C[0x20];
extern u8 D_8013660C[][0x10680]; // one buffer per frame
// One ordering table per frame. Entry 0 ends the chain.
extern OT_TYPE D_801B730C[2][0x600];
extern Unk801BA30C D_801BA30C;
extern OT_TYPE D_801BCF08[20];
extern OT_TYPE D_801BCF58[8]; // a second ordering table, up to D_801BCF78
extern SVECTOR D_801BCF78[];

void func_800A4D90(void);
void func_800A96C8(void);
void func_800A9CB0(SubmarObject* obj);
void func_800A9FD0(SubmarObject* obj);

u8* func_800ABD4C(u8* arg0, u8* arg1);

extern SubmarResult D_800AD380;
extern s32 D_800AD384;
extern s32 D_800AD388;
extern SubmarTime D_800AD38C;
extern SubmarScreenOffset D_800AD3C0;
extern s32 D_800AD8F0;
extern s32 D_800AD944;
extern s32 D_800AEA0C;
extern s32 D_800AEB30;
extern u8 D_801BA348[2][0x15E0];
extern LINE_F3 D_801C5700[2][24];

void func_800A10E0(void);
void func_800A11C4(void);
void func_800A12EC(u8 level);
void func_800A162C(void);
void func_800A16BC(u8 level);
void func_800A1814(void);
void func_800A1AD8(void);
void func_800A1BE8(void);
void func_800A2E7C(void);
void func_800A2FB8(s16 count);
void func_800A3188(void);
void func_800A435C(void);
void func_800A44A4(void);
void func_800A1DA0(SVECTOR* rot, MATRIX* m);
void func_800A4624(void);
void func_800A4914(void);
void func_800A6158(void);
void func_800A6384(void);
void func_800A63E4(s32 arg0);
void func_800A6420(s32 slot, s32 arg1);
void func_800A64C0(s32 arg0);
void func_800A6548(s32 arg0);
void func_800A65D0(void);
void func_800A6778(void);
void func_800A7060(void);
void func_800A71B4(void);
void func_800A7468(void);
void func_800A76C8(void);
void func_800A9130(void);
void func_800A93B4(Unk800B1EB0* src);
void func_800AA1D0(void);
void func_800AAFF0(void);
void func_800AB484(s32 max);

u16 func_800A00BC(u8 level) {
    DRAWENV* draw;
    s16 frame;
    s32 elapsed;
    s32 remaining;
    s32 paused;
    s32 finished;
    s32 menuState;
    s32 ticks;
    s32 now;
    s32 startSound;
    u32 slot;
    s32 duration;
    s32 delta;
    s32 pauseMenu;
    s32 quitMenu;
    s32 result;
    s32 showPause;
    s32 fade;
    u16 sound;

    SetDispMask(0);
    if (level >= 6) {
        D_800AD380.unk0 = 5;
    } else {
        D_800AD380.unk0 = level;
    }
    D_800AD380.unk2 = 0;
    D_800AD388 = 0;
    func_800A162C();
    func_800A12EC(D_800AD380.unk0);
    if (D_800AD380.unk0 == 0) {
        g_AkaoCmd.opcode = 0xC2;
        g_AkaoCmd.params[0] = 0x3FC;
        g_AkaoCmd.params[1] = 0x7E;
        g_AkaoCmd.params[2] = 1;
        AkaoExec();
        g_AkaoCmd.opcode = 0x10;
        g_AkaoCmd.params[0] = (u32)D_800B365C;
    } else {
        g_AkaoCmd.opcode = 0x10;
        g_AkaoCmd.params[0] = (u32)D_800B565C;
    }
    AkaoExec();
    func_800A1814();
    func_800A16BC(D_800AD380.unk0);
    func_800A93B4(D_800B0E5C.unk102C);
    func_800A4D90();
    D_800AD3B8 = 0;
    func_800A2E7C();
    if (D_800B0E5C.unk100C >= 0x1F5) {
        D_800B0E5C.unk100C = 0x1F4;
    }
    func_800A2FB8((s16)D_800B0E5C.unk100C);
    func_800AAFF0();
    func_800AB484(D_800B0E5C.unk100C);
    PutDispEnv(&D_800B5F14[D_800AD3B8]);
    PutDrawEnv(&D_800B5E5C[D_800AD3B8]);
    ClearOTagR(D_801B730C[D_800AD3B8], 0x600);
    func_800A832C();
    func_800A8944();
    func_800A1BE8();
    func_800A32C8();
    func_800A36F4();
    D_801C5700[D_800AD3B8][0].tag = 0xFFFFFF;
#ifdef PLATFORM_PSYZ
    setlen(&D_801C5700[D_800AD3B8][0], 0); // an empty packet that ends the chain
#endif
    func_800A6778();
    D_800AD8F0 = 0;
    ticks = VSync(-1);
    D_800AD38C.unk0 = ticks;
    D_800AD38C.unk4 = ticks;
    D_800AD38C.unk20 = D_800B0E5C.unk1000;
    duration = 0x384;
    if (D_800AD380.unk0 != 0) {
        duration = 0x4B0;
    }
    D_800AD38C.unk24 = duration;
    while (1) {
        DrawOTag(&D_801B730C[D_800AD3B8][D_800AD3BA]);
        DrawOTag((u_long*)D_801C5700[D_800AD3B8]);
        DrawOTag(D_801BCF58);
        DrawOTag(D_801BCF08);
        frame = ((u16)D_800AD3B8 ^ 1) & 1;
        D_800AD3B8 = frame;
        ClearOTagR(D_801B730C[frame], 0x600);
        func_800A1AD8();
        if (D_800AD388 & 2) {
            D_800AD458[0].prev = 0;
            D_800AD458[0].repeat = 0;
            D_800AD458[0].held = 0;
            D_800AD458[0].pressed = 0;
        } else {
            startSound = 0;
            if (!(D_800AD388 & 1)) {
                startSound = D_800AEA0C == 0;
            }
            if ((D_800B0E5C.unk1010 == 0) && !(D_800AD458[0].held & 0x20)) {
                startSound = 0;
            }
            if (startSound != 0) {
                D_800AEA0C = 1;
                g_AkaoCmd.opcode = 0x28;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 0x195;
                AkaoExec();
                D_800AD944 = 0x10;
            }
            if (D_800AD458[0].pressed & 0x800) {
                pauseMenu = 4;
                sound = 0x99;
                D_800AD388 ^= 1;
                paused = D_800AD388 & 1;
                if (paused == 0) {
                    sound = 0x98;
                    pauseMenu = 0;
                }
                func_800A6420(0xF, paused);
                func_800A64C0(pauseMenu);
                g_AkaoCmd.opcode = sound;
                AkaoExec();
                D_800AD388 &= ~0xC;
            }
        }
        if ((D_800AD380.unk0 != 0) && (D_800AD388 & 1)) {
            showPause = 0;
            if (D_800AD458[0].pressed & 0x100) {
                D_800AD388 = (D_800AD388 ^ 4) & ~8;
                func_800A63E4(0);
                quitMenu = 5;
                if (!(D_800AD388 & 4)) {
                    showPause = 1;
                    quitMenu = 4;
                }
                func_800A6420(0xF, showPause);
                func_800A64C0(quitMenu);
            }
        }
        menuState = D_800AD388 & 5;
        if (menuState == 5 && (D_800AD458[0].pressed & 0xA020)) {
            g_AkaoCmd.opcode = 0x30;
            g_AkaoCmd.params[0] = 1;
            AkaoExec();
            if (D_800AD458[0].pressed & 0x8000) {
                D_800AD388 |= 8;
            } else if (D_800AD458[0].pressed & 0x2000) {
                D_800AD388 &= ~8;
            } else if (D_800AD458[0].pressed & 0x20) {
                if (D_800AD388 & 8) {
                    D_800AD384 = menuState;
                    break;
                }
                D_800AD388 &= ~0xC;
                func_800A6420(0xF, 1);
                func_800A64C0(4);
            }
            func_800A63E4(D_800AD388 & 8);
        }
        if (!(D_800AD388 & 1)) {
            func_800A76C8();
        }
        func_800A1BE8();
        gte_SetGeomScreen(*(s32*)D_800AD40C);
        func_800A9130();
        D_800AEA90.vx = D_800AE8D0.unk0.vx >> 12;
        D_800AEA90.vy = D_800AE8D0.unk0.vy >> 12;
        D_800AEA90.vz = D_800AE8D0.unk0.vz >> 12;
        D_800AEA98.vx = D_800AE8D0.unk14.vx;
        D_800AEA98.vy = D_800AE8D0.unk14.vy;
        D_800AEA98.vz = D_800AE8D0.unk14.vz;
        func_800ABD4C(D_801BA348[D_800AD3B8], D_800AE8D0.unkB0);
        if (!(D_800AD388 & 3)) {
            func_800A832C();
            func_800A8944();
        }
        gte_SetRotMatrix(&D_800F5F4C);
        gte_SetTransMatrix(&D_800F5F4C);
        if (!(D_800AD388 & 1)) {
            func_800A3188();
        }
        func_800A1F9C();
        func_800AB518();
        func_800A32C8();
        gte_SetRotMatrix(&D_800F5F4C);
        gte_SetTransMatrix(&D_800F5F4C);
        if (!(D_800AD388 & 3)) {
            func_800A36F4();
        }
        func_800A435C();
        func_800A4624();
        func_800A44A4();
        D_801C5700[D_800AD3B8][0].tag = 0xFFFFFF;
#ifdef PLATFORM_PSYZ
        setlen(&D_801C5700[D_800AD3B8][0], 0); // an empty packet that ends the chain
#endif
        if (!(D_800AD388 & 2)) {
            func_800A4914();
        }
        if (!(D_800AD388 & 3)) {
            func_800AA1D0();
        }
        func_800AA714();
        func_800AC2FC();
        func_800A11C4();
        if (!(D_800AD388 & 1)) {
            func_800A7060();
        }
        D_800AD3C0.offset.vx = D_800AD95C.unk1C;
        D_800AD3C0.offset.vy = D_800AD95C.unk1E;
        draw = &D_800B5E5C[D_800AD3B8];
        draw->ofs[0] = D_800AD3C0.x[D_800AD3B8] + D_800AD95C.unk1C;
        draw->ofs[1] = D_800AD3C0.y[D_800AD3B8] + D_800AD3C0.offset.vy;
        if (!(D_800AD388 & 1)) {
            if (!(D_800AD388 & 2)) {
                func_800A71B4();
                func_800A7468();
            }
            func_800A6778();
        }
        ClearOTag(D_801BCF58, 8);
        if (!(D_800AD388 & 2)) {
            func_800A65D0();
        }
        if (D_800AD380.unk0 == 0) {
            if (D_800AD38C.unk10 == 0x10) {
                g_AkaoCmd.opcode = 0xC1;
                g_AkaoCmd.params[0] = 0x1E;
                g_AkaoCmd.params[1] = 1;
                AkaoExec();
            }
            if (D_800AD38C.unk10 == 0x11) {
                g_AkaoCmd.opcode = 0x10;
                g_AkaoCmd.params[0] = (u32)D_800B565C;
                AkaoExec();
            }
        }
        if (!(D_800AD388 & 2) && (D_800AD38C.unk10 >= 0x12)) {
            g_AkaoCmd.opcode = 0xC1;
            g_AkaoCmd.params[0] = 8;
            g_AkaoCmd.params[1] = (u32)D_800AD93C;
            AkaoExec();
        }
        if (D_800AD38C.unk10 == 0x11) {
            D_800AD8F0 = 1;
        }
        if ((u32)D_800AD38C.unk18 < 0xF0) {
            slot = D_800AD38C.unk18 / 16;
            if ((u32)slot < 0xEU) {
                func_800A6420(slot, 1);
            }
        }
        if (DrawSync(1) != 0) {
            DrawSync(0);
        }
        VSync(2);
        PutDispEnv(&D_800B5F14[D_800AD3B8]);
        PutDrawEnv(&D_800B5E5C[D_800AD3B8]);
        SetDispMask(1);
        delta = VSync(-1);
        D_800AD38C.unk8 = delta;
        now = delta;
        delta -= D_800AD38C.unk4;
        if (D_800AD388 & 1) {
            delta = 0;
        }
        finished = D_800AD388 & 2;
        D_800AD38C.unkC = delta;
        elapsed = D_800AD38C.unk18 + delta;
        D_800AD38C.unk18 = elapsed;
        if (finished == 0) {
            D_800AD38C.unk1C = D_800AD38C.unk20 - elapsed;
        }
        D_800AD38C.unk4 = now;
        D_800AD38C.unk10 = elapsed / 60;
        D_800AD38C.unk14 = elapsed / 3600;
        if (finished == 0) {
            result = 0;
            if (D_800AD380.unk0 == 0) {
                result = (D_800AE8D0.unk10 < 1) * 2;
                if (D_800AD38C.unk20 < elapsed) {
                    result = 3;
                }
                if (!(D_800B08EC[0].unk34 & 3)) {
                    result = 1;
                }
                if ((D_800AD8E0 + D_800AD8E4) >= D_800AD8DC) {
                    result = 1;
                }
                if (D_800AD8E0 >= D_800AD8DC) {
                    result = 1;
                }
            } else {
                if (D_800AE8D0.unk10 <= 0) {
                    result = 2;
                }
                if (D_800AD38C.unk20 < elapsed) {
                    result = 3;
                }
                if ((D_800AD8E0 + D_800AD8E4) >= D_800AD8DC) {
                    result = 1;
                }
            }
            D_800AD384 = result;
            if (result == 1) {
                D_800AD3B4 = D_800AD38C.unk1C;
            } else {
                D_800AD3B4 = 0;
            }
            switch (result) {
            case 2:
                D_800AD95C.unkC = -0x10;
                D_800AD95C.unk18 += D_800AD95C.unk8 * 2;
                // fallthrough
            case 3:
                D_800ADF34.tile.r0 = 0;
                func_800A6420(0x13, 1);
                // fallthrough
            case 1:
                func_800A64C0(result);
                func_800A10E0();
                D_800AD8F0 = 0;
                D_800AEB30 = 1;
                g_AkaoCmd.opcode = 0xB9;
                g_AkaoCmd.params[0] = 0x12C;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                g_AkaoCmd.opcode = 0xC1;
                g_AkaoCmd.params[0] = 0x12C;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                D_800AD388 |= 2;
                break;
            }
            continue;
        }
        remaining = D_800AD38C.unk24 - delta;
        D_800AD38C.unk24 = remaining;
        if (D_800AD380.unk0 == 0) {
            if ((D_800AD384 == 3) && (remaining < 0x1C3)) {
                func_800A64C0(2);
            }
        } else {
            if (remaining < 0x259) {
                func_800A6384();
                func_800A64C0(7);
            }
            if (D_800AD38C.unk24 < 0x1C3) {
                func_800A6158();
                func_800A6548(6);
            }
        }
        if (D_800AD380.unk0 != 0) {
            fade = 0x4B0 - D_800AD38C.unk24;
            fade /= 15;
        } else {
            fade = 0x384 - D_800AD38C.unk24;
            fade = fade * 0x50 / 900;
        }
        D_800ADF34.tile.r0 = fade;
        D_800ADF34.tile.x0 = -0xA0 - D_800AD3C0.offset.vx;
        D_800ADF34.tile.y0 = -0x96 - D_800AD3C0.offset.vy;
        if (D_800AD38C.unk24 <= 0) {
            break;
        }
    }
    SetDispMask(0);
    if (D_800AD384 == 5) {
        VSync(0x1E);
        g_AkaoCmd.opcode = 0xB8;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = 0xC0;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = 0x98;
        AkaoExec();
        VSync(0x1E);
    }
    g_AkaoCmd.opcode = 0xF1;
    AkaoExec();
    g_AkaoCmd.opcode = 0xF0;
    AkaoExec();
    g_AkaoCmd.opcode = 0xB8;
    g_AkaoCmd.params[0] = 0x7F;
    AkaoExec();
    g_AkaoCmd.opcode = 0xBA;
    g_AkaoCmd.params[0] = 0x40;
    AkaoExec();
    g_AkaoCmd.opcode = 0xC0;
    g_AkaoCmd.params[0] = 0x7F;
    AkaoExec();
    VSync(0xF);
    if (D_800AD380.unk0 == 0) {
        if (D_800AD384 == 1) {
            D_800AD380.unk2 = 1;
        } else {
            D_800AD380.unk2 = 0;
        }
    } else {
        if (D_800AD384 == 1) {
            D_800AD380.unk2 = 1;
        } else {
            D_800AD380.unk2 = 0;
        }
    }
    return D_800AD380.unk2;
}

// Sets up three moves, each as a start, a target and the distance between
// them: the x position, and the values at 0x18 and 0x24.
void func_800A10E0(void) {
    s32 value;
    s32 target = 0x2800;

    value = D_800AE8D0.unk44.vx;
    D_801BA30C.to.vx = -0x200;
    D_801BA30C.from.vx = value;
    D_801BA30C.unk10 = D_801BA30C.to.vx - value;
    value = D_800AE8D0.unk44.vy;
    D_801BA30C.from.vy = value;
    D_801BA30C.to.vy = value;
    value = D_800AE8D0.unk44.vz;
    D_801BA30C.from.vz = value;
    D_801BA30C.to.vz = value;
    D_801BA30C.unk12 = 0x1000;
    D_801BA30C.unk14 = 0;
    value = D_800AE8D0.unk74;
    D_801BA30C.unk18 = value;
    D_801BA30C.unk1C = target;
    D_801BA30C.unk20 = target - value;
    target = 0x200;
    value = *(s32*)D_800AD40C;
    D_801BA30C.unk24 = value;
    D_801BA30C.unk28 = target;
    D_801BA30C.unk2C = target - value;
    D_801BA30C.unk30 = 0;
    D_801BA30C.unk34 = 0x10;
    D_801BA30C.unk38 = 1;
}

// Finds the highest and the lowest entry in use of the frame's ordering table.
// An empty entry holds the address of the entry below it. The entries under
// the lowest one in use are cut out of the chain.
#ifdef PLATFORM_PSYZ
// Natively an entry is an OT_TYPE and its link a full pointer; the PS1 body
// below compares 24-bit links of word entries.
void func_800A11C4(void) {
    OT_TYPE* ot = D_801B730C[D_800AD3B8];
    s32 i;
    s32 top = 0;
    s32 bottom = 0;

    for (i = 0x5FF; i > 0; i--) {
        if (getaddr(&ot[i]) != (u_long)&ot[i - 1]) {
            top = i;
            break;
        }
    }
    if (getaddr(&ot[1]) == (u_long)&ot[0]) {
        for (i = 2; i < 0x5FF; i++) {
            if (getaddr(&ot[i]) != (u_long)&ot[i - 1]) {
                bottom = i;
                setaddr(&ot[i - 1], &ot[0]);
                break;
            }
        }
    }
    D_800AD3BC = bottom;
    D_800AD3BA = top;
}
#else
void func_800A11C4(void) {
    u_long* entry;
    u_long* end;
    s32 i;
    s32 top;
    s32 bottom;

    top = 0;
    entry = &D_801B730C[D_800AD3B8][0x5FF];
    end = &D_801B730C[D_800AD3B8][0];
    for (i = 0x5FF; end < entry; entry--, i--) {
        if (*entry != ((u32)entry << 8 >> 8) - 4) {
            top = i;
            break;
        }
    }
    bottom = 0;
    entry = &D_801B730C[D_800AD3B8][1];
    if (*entry == (u32)end << 8 >> 8) {
        i = 2;
        end = &D_801B730C[D_800AD3B8][0x5FF];
        for (entry++; entry < end; entry++, i++) {
            if (*entry != ((u32)entry << 8 >> 8) - 4) {
                bottom = i;
                entry[-1] = (u32)&D_801B730C[D_800AD3B8][0] << 8 >> 8;
                break;
            }
        }
    }
    D_800AD3BC = bottom;
    D_800AD3BA = top;
}
#endif

void func_800A12EC(u8 level) {
    SystemLoadFileBySector(D_800AD330[0].sector, D_800AD330[0].size, (u_long*)D_800B365C, NULL);
    while (SystemCdromReadChain() != 0) {
    }
    SystemLoadFileBySector(D_800AD330[1].sector, D_800AD330[1].size, (u_long*)D_800B565C, NULL);
    while (SystemCdromReadChain() != 0) {
    }
    g_AkaoCmd.opcode = 0xC0;
    g_AkaoCmd.params[0] = 1;
    AkaoExec();
    g_AkaoCmd.opcode = 0xA0;
    g_AkaoCmd.params[0] = 0x7E;
    AkaoExec();
    g_AkaoCmd.opcode = 0xA1;
    g_AkaoCmd.params[0] = 1;
    AkaoExec();
    g_AkaoCmd.opcode = 0xA2;
    g_AkaoCmd.params[0] = 1;
    AkaoExec();
    g_AkaoCmd.opcode = 0xA3;
    g_AkaoCmd.params[0] = 0x7E;
    AkaoExec();
    g_AkaoCmd.opcode = 0x29;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0x238;
    AkaoExec();
    g_AkaoCmd.opcode = 0x2A;
    g_AkaoCmd.params[0] = 0x40;
    g_AkaoCmd.params[1] = 0x230;
    AkaoExec();
}

// Loads a TIM file into VRAM and fills in where it went.
void func_800A1444(u_long* tim, SubmarTexture* tex) {
    RECT rect;
    s32 mode;

    if (*(u16*)tim != 0x10) {
        return;
    }
    mode = tim[1] & 7;
    tex->mode = mode;
    if (tim[1] & 8) {
        tim += 2;
        if (((SubmarTimBlock*)tim)->size > 4) {
            rect.x = ((SubmarTimBlock*)tim)->rect.x;
            rect.y = ((SubmarTimBlock*)tim)->rect.y;
            rect.w = 0x100;
            rect.h = 1;
            LoadImage(&rect, ((SubmarTimBlock*)tim)->data);
            tex->clutId = getClut(((SubmarTimBlock*)tim)->rect.x, ((SubmarTimBlock*)tim)->rect.y);
            tex->clut.x = rect.x;
            tex->clut.y = rect.y;
            tex->clut.w = rect.w;
            tex->clut.h = rect.h;
        }
        tim = (u_long*)((u8*)tim + ((SubmarTimBlock*)tim)->size);
    } else {
        tim += 2;
    }
    if (((SubmarTimBlock*)tim)->size > 4) {
        LoadImage(&((SubmarTimBlock*)tim)->rect, ((SubmarTimBlock*)tim)->data);
        tex->tpage = getTPage(mode, 1, ((SubmarTimBlock*)tim)->rect.x, ((SubmarTimBlock*)tim)->rect.y);
        tex->image.x = ((SubmarTimBlock*)tim)->rect.x;
        tex->image.y = ((SubmarTimBlock*)tim)->rect.y;
        tex->image.w = ((SubmarTimBlock*)tim)->rect.w;
        tex->image.h = ((SubmarTimBlock*)tim)->rect.h;
    }
}

void func_800A162C(void) {
    SysCdromStartLoadLzs(D_800AD330[2].sector, D_800AD330[2].size, (u_long*)0x80100000, NULL);
    while (SystemCdromReadChain() != 0) {
    }
    func_800A1444((u_long*)0x80100000, &D_800AD91C);
    SysCdromStartLoadLzs(D_800AD330[3].sector, D_800AD330[3].size, (u_long*)0x80100000, NULL);
    while (SystemCdromReadChain() != 0) {
    }
    func_800A1444((u_long*)0x80100000, &D_800AD904);
}

void func_800A4B50(Unk800B265C* node);
void func_800A4BBC(Unk800B1EB0* src);

// Loads level file `level` (0 to 5) and sets up what hangs on it. Two words of
// the file are set to 0 when they are 0x10 or more.
void func_800A16BC(u8 level) {
    u32 unk1008;
    u32 unk1004;

    if (level < 6) {
        SystemLoadFileBySector(D_800AD350[level * 2], D_800AD350[level * 2 + 1], (u_long*)&D_800B0E5C, NULL);
        while (SystemCdromReadChain() != 0) {
        }
    }
    func_800A4B50(D_800B265C);
    func_800A4BBC(D_800B0E5C.objs);
    unk1008 = D_800B0E5C.unk1008;
    if (unk1008 >= 0x10) {
        unk1008 = 0;
    }
    unk1008 <<= 18;
    D_800B0E5C.unk1008 = unk1008;
    unk1004 = D_800B0E5C.unk1004;
    if (unk1004 >= 0x10) {
        unk1004 = 0;
    }
    D_800B0E5C.unk1004 = unk1004;
    D_800B0E5C.unk101C = (D_800B0E5C.unk1014 << 12) / D_800B0E5C.unk1018;
    D_800B0E5C.unk1028 = (D_800B0E5C.unk1020 << 12) / D_800B0E5C.unk1024;
}

// Sets up the two frames (display and drawing areas of 320 by 240, one above the other) and
// the GTE: the matrix D_800AD3EC as rotation, light and colour matrix, black as back and far
// colour.
void func_800A1814(void) {
    RECT rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
    SetDefDispEnv(&D_800B5F14[0], 0, 0, 0x140, 0xF0);
    SetDefDrawEnv(&D_800B5E5C[0], 0, 0xF0, 0x140, 0xF0);
    SetDefDispEnv(&D_800B5F14[1], 0, 0xF0, 0x140, 0xF0);
    SetDefDrawEnv(&D_800B5E5C[1], 0, 0, 0x140, 0xF0);
    D_800B5E5C[0].ofs[0] = 0xA0;
    D_800B5E5C[1].ofs[0] = 0xA0;
    D_800B5E5C[0].ofs[1] = 0x186;
    D_800B5E5C[1].ofs[1] = 0x96;
    D_800B5E5C[1].tpage = D_800B5E5C[0].tpage = getTPage(0, 1, 0x200, 0);
    D_800B5E5C[0].tw.w = 0xFF;
    D_800B5E5C[1].tw.w = 0xFF;
    D_800B5E5C[0].tw.h = 0xFF;
    D_800B5E5C[1].tw.h = 0xFF;
    D_800B5E5C[0].tw.x = 0;
    D_800B5E5C[1].tw.x = 0;
    D_800B5E5C[0].tw.y = 0;
    D_800B5E5C[1].tw.y = 0;
    D_800B5E5C[0].dtd = 0;
    D_800B5E5C[1].dtd = 0;
    D_800B5E5C[0].isbg = 1;
    D_800B5E5C[1].isbg = 1;
    D_800B5E5C[0].r0 = 0;
    D_800B5E5C[1].r0 = 0;
    D_800B5E5C[0].g0 = 0;
    D_800B5E5C[1].g0 = 0;
    D_800B5E5C[0].b0 = 0;
    D_800B5E5C[1].b0 = 0;
    srand(rand());
    D_800B5F3C.vx = D_800AD420.vx;
    D_800B5F3C.vy = D_800AD420.vy;
    D_800B5F3C.vz = D_800AD420.vz;
    gte_SetRotMatrix(&D_800AD3EC);
    gte_SetTransMatrix(&D_800AD3EC);
    gte_SetLightMatrix(&D_800AD3EC);
    gte_SetBackColor(0, 0, 0);
    gte_SetColorMatrix(&D_800AD3EC);
    gte_ldfcdir(0, 0, 0);
}

void func_800A1AD8(void) {
    u32 pads;
    u32 pressed;
    u32 prev;
    u32 i;
    s32 timer;
    u16 cur;

    pads = InputReadPadsRaw();
    cur = pads;
    D_800AD458[0].held = cur;
    D_800AD458[1].held = pads >> 16;
    prev = D_800AD458[0].prev;
    D_800AD458[0].prev = cur;
    pressed = pads & ~prev;
    prev &= pads;
    D_800AD458[0].pressed = pressed;
    for (i = 0; i < 5; i++) {
        if (D_800AD44C[i] & pressed) {
            D_800AD440[i] = 10;
        }
        // A button that stays down repeats when its timer runs out.
        if (D_800AD44C[i] & prev) {
            timer = D_800AD440[i];
            if (timer == 0) {
                pressed |= D_800AD44C[i];
                D_800AD440[i] = 1;
            } else {
                D_800AD440[i] = timer - 1;
            }
        }
    }
    cur = D_800AD458[1].held;
    prev = D_800AD458[1].prev;
    D_800AD458[0].repeat = pressed;
    D_800AD458[1].repeat = 0;
    pressed = cur & ~prev;
    D_800AD458[1].prev = cur;
    D_800AD458[1].pressed = pressed;
}

// The scratchpad while func_800A1BE8 builds the view matrix.
typedef struct {
    /* 0x00 */ SVECTOR angles;
    /* 0x08 */ VECTOR pos;
} SubmarViewWork;
#define VIEW_WORK ((SubmarViewWork*)0x1F800000)

// Builds the view matrix D_800F5F4C: the rotation from the angles of D_800AE8D0 with their signs
// turned, then the position turned by that rotation as the translation.
void func_800A1BE8(void) {
    VIEW_WORK->angles.vx = -D_800AE8D0.unk44.vx - D_800AE8D0.unk3C.vx;
    if (D_800AE8D0.unk98 == 0) {
        VIEW_WORK->angles.vx -= D_800AE8D0.unk4C;
    }
    VIEW_WORK->angles.vy = -D_800AE8D0.unk4E - D_800AE8D0.unk44.vy - D_800AE8D0.unk3C.vy;
    VIEW_WORK->angles.vz = -D_800AE8D0.unk50 - D_800AE8D0.unk44.vz - D_800AE8D0.unk3C.vz;
    func_800A1DA0(&VIEW_WORK->angles, &D_800F5F4C);
    VIEW_WORK->pos.vx = D_800AE8D0.unk0.vx >> 12;
    VIEW_WORK->pos.vy = D_800AE8D0.unk0.vy >> 12;
    VIEW_WORK->pos.vz = D_800AE8D0.unk0.vz >> 12;
    gte_SetRotMatrix(&D_800F5F4C);
    gte_ldlvl(&VIEW_WORK->pos);
    gte_rtir();
    gte_stlvnl(&VIEW_WORK->pos);
    D_800F5F4C.t[0] = -VIEW_WORK->pos.vx;
    D_800F5F4C.t[1] = -VIEW_WORK->pos.vy;
    D_800F5F4C.t[2] = -VIEW_WORK->pos.vz + D_800AE8D0.unk74;
    gte_SetTransMatrix(&D_800F5F4C);
}

// The rotation matrix for angles rot, built on the GTE as rz * rx * ry.
void func_800A1DA0(SVECTOR* rot, MATRIX* m) {
    s32 x;
    s32 y;
    s32 z;
    s32 cosX;
    s32 sinX;
    s32 cosY;
    s32 sinY;
    s32 cosZ;
    s32 sinZ;

    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(rot->vx + 0x1000) & 0xFFF];
    cosX = (u32)x >> 16;
    sinX = x & 0xFFFF;
    gte_ldR11R12(0x1000);
    gte_ldctl0(1);
    x = (-sinX << 16) | cosX;
    gte_ldR22R23(x);
    x = sinX << 16;
    gte_ldR31R32(x);
    gte_ldR33(cosX);
    y = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(rot->vy + 0x1000) & 0xFFF];
    cosY = (u32)y >> 16;
    sinY = y & 0xFFFF;
    y = -sinY;
    gte_ldVXY0_VZ0(cosY, y);
    gte_rtv0();
    gte_ldVXY1(0x10000000);
    gte_lddat0(3);
    gte_ldVXY2(sinY);
    gte_ldVZ2(cosY);
    gte_stIR_cmd_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    z = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(rot->vz + 0x1000) & 0xFFF];
    cosZ = (u32)z >> 16;
    sinZ = z & 0xFFFF;
    z = (-sinZ << 16) | cosZ;
    gte_ldR11R12(z);
    z = sinZ << 16;
    gte_ldR13R21(z);
    gte_ldR22R23(cosZ);
    gte_ldctl0(3);
    gte_ldR33(0x1000);
    gte_rtv0();
    gte_stIR_cmd_sh(0x4A48E012, m, 0, 6, 12);
    gte_stIR_cmd_sh(0x4A496012, m, 2, 8, 14);
    gte_stIR_sh(m, 4, 10, 16);
}

// Draws horizontal terrain faces and walls between cells of unequal height.
// Stacked dead code gives the target's register use in this row.
u8* func_800A1F9C(void) {
    extern s16 D_800AD468[4];
    extern SVECTOR D_800AD470, D_800AD478;
    extern s32 D_800AD480, D_800AD484, D_800AD488;
    extern u16 D_800AD58C[];
    extern s16 D_800AD78C[];
    extern u32 D_800AD890[];
    extern POLY_F4 D_8015730C[2][0x2000];
    SubmarTerrainWork* setup = (SubmarTerrainWork*)0x1F800000;
    // The pinned scratch base and its tied asm preserve instruction order.
    GTE_WORK_LOCAL(SubmarTerrainWork*, work, 11);
    s32 bufferTriples = D_800AD3B8 * 3;
#ifdef PLATFORM_PSYZ
    // the frame's buffer: a native POLY_F4 is larger than the PS1 stride
    POLY_F4* packet = D_8015730C[D_800AD3B8];
#else
    POLY_F4* packet = (POLY_F4*)((u32)D_8015730C + ((u32)bufferTriples << 16));
#endif
    SubmarCell* cell;
    s32 i, row, column;
    u32 direction;
    s32 centerRow, centerColumn;
    s16 cellHeight;
    s16 cameraXH, cameraYH, cameraZH, cameraZV;
    u32 cameraXV, cameraYV;
    u8 fogRed, fogGreen, fogBlue;
    u16 faceBottom, faceTop;
    s16 firstRowH, firstLimitH, lastRowH, lastColumnH;
    u32 firstColumnH;
    s16 firstRowV, firstLimitV, lastRowV, firstColumnV, firstColumnLimitV, lastColumnV;
    s32 dx, dy, dz, sum, zeros, shift;
    s32 flags, clip, intensity, alpha;
    s32 result;
    u16 sourceHeight;
    s32 value, height, step;
    u32 savedX, savedY;
    u32* entry;
    // Pinned coordinate base.
    GTE_WORK_LOCAL(u32*, coordinates, 13);

    setup->command = 0x2A000000;
#ifdef PLATFORM_PSYZ
    setup->ot = (u32)D_801B730C[D_800AD3B8]; // an OT_TYPE is larger natively
#else
    setup->ot = (u32)D_801B730C + ((u32)bufferTriples << 11);
#endif
    *(s32*)&setup->camera.vx = *(s32*)&D_800AD470.vx;
    *(s32*)&setup->camera.vz = *(s32*)&D_800AD470.vz;
    *(s32*)&setup->light.vx = *(s32*)&D_800AD478.vx;
    *(s32*)&setup->light.vz = *(s32*)&D_800AD478.vz;
    *(s32*)&setup->fog = D_800AD480;
    setup->farDistance = D_800AD484;
    setup->shadeThreshold = D_800AD488;
    for (i = 0; i < 17; i++) {
        setup->palette[i] = D_800AD890[i];
    }
    *(s32*)&setup->normal.vx = 0x10000000;
    *(s32*)&setup->normal.vz = 0;
    centerRow = (0x800 - D_800AE8D0.unk88.vz) / 64;
    centerColumn = (D_800AE8D0.unk88.vx + 0x800) / 64;
    {
        s32 bound = centerRow;
        bound += (u16)D_800AD468[3];
        if ((s16)(setup->maxZ = bound) >= 64) {
            setup->maxZ = 63;
        }
    }
    if (setup->maxZ < 0) {
        setup->maxZ = 0;
    }
    {
        s32 bound = centerRow;
        bound += (u16)D_800AD468[2];
        if ((s16)(setup->minZ = bound) >= 64) {
            setup->minZ = 63;
        }
    }
    if (setup->minZ < 0) {
        setup->minZ = 0;
    }
    {
        s32 bound = centerColumn;
        bound += (u16)D_800AD468[1];
        if ((s16)(setup->maxX = bound) >= 64) {
            setup->maxX = 63;
        }
    }
    if (setup->maxX < 0) {
        setup->maxX = 0;
    }
    {
        s32 bound = centerColumn;
        bound += (u16)D_800AD468[0];
        if ((s16)(setup->minX = bound) >= 64) {
            setup->minX = 63;
        }
    }
    if (setup->minX < 0) {
        setup->minX = 0;
    }
    {
        s32 blackRG, blackB;
        // Identical zero assignments.
        if (packet) {
            blackB = 0;
            blackRG = 0;
        } else {
            blackB = 0;
            blackRG = 0;
        }
        gte_ldback_pair(blackRG, blackB);
    }

    work = setup;
    __asm__("" : "=r"(work) : "0"(work));
    // Horizontal faces, from the far row and column towards the near ones.
    firstRowH = work->maxZ;
    firstLimitH = work->minZ;
    __asm__("" : "=r"(work) : "0"(work));
    row = firstRowH;
    if (row >= firstLimitH) {
        SubmarCell* grid = D_800B5F4C;
        SVECTOR* horizontalLight = &work->light;
        do {
            result = 0x800 - row * 64;
            flags = result - 64;
            // Identical assignments retain the column load order.
            if (result) {
                firstColumnH = (u16)work->maxX;
            } else {
                firstColumnH = (u16)work->maxX;
            }
            // Wrapper retains the column load order.
            do {
                work->vertex[0].vz = result;
                work->vertex[1].vz = result;
            } while (0);
            lastColumnH = work->minX;
            work->vertex[2].vz = flags;
            work->vertex[3].vz = flags;
            __asm__("" : "=r"(work) : "0"(work));
            firstColumnH <<= 16;
            column = (s32)firstColumnH >> 16;
            // Labelled column loop preserves branch order.
            goto horizontalColumnTest;
        horizontalColumn:
            cell = (SubmarCell*)(((row * 64 + column) << 4) + (u32)grid);
            sourceHeight = cell->height;
            work->cell.height = sourceHeight;
            if (sourceHeight == (u16)cell->unkE) {
                goto horizontalColumnNext;
            }
            result = (u16)cell->unkC;
            // Dead if retains the signed division correction.
            if (result < 0) {
                result += 63;
            }
            result >>= 6;
            gte_ldRGBC(work->command | work->palette[result]);
            result = column * 64;
            clip = result - 0x800;
            result -= 0x7C0;
            work->vertex[0].vx = clip;
            work->vertex[2].vx = clip;
            work->vertex[1].vx = result;
            work->vertex[3].vx = result;
            flags = (u16)work->cell.height;
            work->vertex[0].vy = flags;
            work->vertex[1].vy = flags;
            work->vertex[2].vy = flags;
            work->vertex[3].vy = flags;
            // Wrapper preserves the vertex load order.
            do {
                dx = work->vertex[0].vx;
                dy = work->vertex[0].vy;
                dz = work->vertex[0].vz;
            } while (0);
            {
                cameraXH = work->camera.vx;
                cameraYH = work->camera.vy;
                __asm__("" : "=r"(work) : "0"(work));
                dx -= cameraXH;
                dx += 32;
                {
                    s32 cameraYValue = cameraYH;
                    // Dead if retains the camera load order.
                    if (cameraYValue) {
                        result = 0;
                    }
                    cameraZH = work->camera.vz;
                    __asm__("" : "=r"(work) : "0"(work));
                    dy -= cameraYValue;
                }
                dz -= cameraZH;
                dz -= 32;
            }
            gte_ldIR1(dx);
            gte_ldIR2(dy);
            gte_ldIR3(dz);
            gte_sqr0();
            gte_nop();
            gte_stMAC1(sum);
            gte_stMAC2(shift);
            gte_stMAC3(zeros);
            sum = (u32)sum + (u32)shift;
            sum = (u32)sum + (u32)zeros;
            gte_ldlzc(sum);
            gte_ldIR1(dx);
            gte_ldIR2(dy);
            gte_ldIR3(dz);
            gte_readLZCR(zeros);
            zeros = (zeros >> 1) << 1;
            shift = (31 - zeros) / 2;
            if (zeros == 32) {
                sum = 0;
            }
            if (zeros < 24) {
                sum >>= 24 - zeros;
            } else {
                sum = (u32)sum << (zeros - 24);
            }
            gte_lddp((s32)D_800AD58C[sum]);
            sum = (s32)((u32)D_800AD40C[sum] << shift) >> 12;
            {
                s32 distance;
                s32 farDistance = work->farDistance;
                // Identical assignments retain the distance copy.
                if (farDistance) {
                    distance = sum;
                } else {
                    distance = sum;
                }
                work->distance = sum;
                __asm__("" : "=r"(work) : "0"(work));
                if (farDistance < distance) {
                    goto horizontalColumnNext;
                }
            }
            // Identical assignments retain the shift copy.
            if (shift) {
                sum = shift;
            } else {
                sum = shift;
            }
            gte_gpf0_b();
            gte_ldv3_lw(work, 0, 8, 16);
            gte_stMAC1(dx);
            gte_stMAC2(dy);
            gte_stMAC3(dz);
            gte_rtpt_b();
            dx = (dx >> sum) & 0xFFFF;
            dx |= (u32)(dy >> sum) << 16;
            dz = (dz >> sum) & 0xFFFF;
            gte_ldL11L12(dx);
            gte_ldL13L21(dz);
            gte_stFLAG(result);
            gte_stsxy3_f3(packet);
            gte_nclip_b();
            if (result < 0) {
                goto horizontalColumnNext;
            }
            gte_ldvertex_lw(0, 1, work, 24);
            gte_ldv1(horizontalLight);
            gte_stMAC0(result);
            gte_nop();
            gte_rtps_b();
            if (result <= 0) {
                goto horizontalColumnNext;
            }
            gte_ldctl0(16);
            gte_ldctl0(17);
            gte_ldctl0(19);
            gte_stFLAG(result);
#ifdef PLATFORM_PSYZ
            *(u32*)&packet->x3 = Psyz_GteDataRead(14); // PS1 offset 20
#else
            gte_stdata_sw(14, packet, 20);
#endif
            if (result < 0) {
                goto horizontalColumnNext;
            }
            gte_avsz4_b();
            gte_ldvertex_lw(0, 1, work, 144);
            gte_stOTZ(result);
            gte_stdata_m(7, work->depth);
            if (result >= 0x600) {
                goto horizontalColumnNext;
            }
            gte_llv1_b();
            alpha = 0;
            fogRed = work->fog.r;
            fogBlue = work->fog.b;
            __asm__("" : "=r"(work) : "0"(work));
            dy = fogRed;
            // Dead if preserves the byte conversion order.
            if (dy) {
                result = 0;
            }
            fogGreen = work->fog.g;
            __asm__("" : "=r"(work) : "0"(work));
            dz = fogBlue;
            dx = fogGreen;
            gte_stMAC1(intensity);
            if (intensity >= work->shadeThreshold) {
                alpha = (s32)((u32)(intensity - work->shadeThreshold) << 7) / (0x1000 - work->shadeThreshold);
                if (alpha > 128) {
                    alpha = 128;
                }
                result = (u32)D_800AD78C[alpha] * (u32)(work->farDistance - work->distance);
                alpha = result / work->farDistance;
            }
            if (alpha > 0) {
                gte_ldIR1(dy);
                gte_ldIR2(dx);
                gte_ldIR3(dz);
                gte_lddp(alpha);
                gte_gpf0();
                gte_nop();
                gte_stMAC1(dy);
                gte_stMAC2(dx);
                gte_stMAC3(dz);
                dy >>= 8;
                dx >>= 8;
                dx <<= 16;
                dz >>= 8;
                gte_ldLR1LR2(dy);
                gte_ldLR3LG1(dx);
                gte_ldLB1LB2(dz);
            }
            gte_nccs();
            result = work->depth;
            __asm__("" : "=r"(work) : "0"(work));
            entry = (u32*)work->ot;

            entry += result;
#ifdef PLATFORM_PSYZ
            SUBMAR_ADD_PRIM(OT_ENTRY(work->ot, result), packet, 5);
#else
            packet->tag = ((*entry << 8) >> 8) | 0x05000000;
            *entry = ((u32)packet << 8) >> 8;
#endif
            packet++;
            gte_stdata_sw(22, packet, -20);
        horizontalColumnNext:
            lastColumnH = work->minX;
            column--;
        horizontalColumnTest:
            if (column >= lastColumnH) {
                goto horizontalColumn;
            }

            lastRowH = work->minZ;
            __asm__("" : "=r"(work) : "0"(work));
            row--;
        } while (row >= lastRowH);
    }

    // Vertical faces are split at each 64-unit height boundary.
    firstRowV = work->maxZ;
    firstLimitV = work->minZ;
    __asm__("" : "=r"(work) : "0"(work));
    row = firstRowV;
    zeros = row * 64;
    if (row >= firstLimitV) {
        // Pinned light base.
        GTE_WORK_LOCAL(SVECTOR*, verticalLight, 16);
        // Wrapper preserves the row loop.
        do {
        verticalRowInit:
            // Labelled row loop preserves branch order.
            verticalLight = &work->light;
            // Tie the scratch base after the light address.
            __asm__("" : "=r"(work) : "0"(work));
            do {
                work->z = 0x800 - zeros;
                firstColumnV = work->maxX;
                firstColumnLimitV = work->minX;
                __asm__("" : "=r"(work) : "0"(work));
                column = firstColumnV;
                if (column >= firstColumnLimitV) {
                    s32 black = 0;
                    do {
                        cell = &D_800B5F4C[row * 64 + column];
                        *(u32*)&work->cell.height = *(u32*)&cell->height;
                        *(u32*)&work->cell.unk4 = *(u32*)&cell->unk4;
                        *(u32*)&work->cell.unk8 = *(u32*)&cell->unk8;
                        cellHeight = cell->height;
                        work->cell.height = cellHeight;
                        if ((u16)cellHeight == (u16)cell->unkE) {
                            goto verticalColumnNext;
                        }
                        {
                            u32 command = work->command;
                            u32 color = work->palette[(u16)cell->unkC >> 6];
                            gte_ldRGBC(command | color);
                            // Dead if preserves the command operand.
                            if (command) {
                                result = 0;
                            }
                        }
                        gte_ldback(black);
                        work->x = column * 64 - 0x800;
                        work->side = 0;
                        do {
                            direction = work->side++;
                            work->drawSide = 0;
                            {
                                // Pin the light base to retain the original s3 save.
                                GTE_WORK_LOCAL(SVECTOR*, lightAlias, 19) = &work->light;
                                // Dead if retains the pinned register allocation.
                                if (lightAlias) {
                                    result = 0;
                                }
                            }
                            switch (direction) {
                            case 0: {
                                faceTop = work->cell.unk2;
                                if (faceTop <= (u16)work->cell.height) {
                                    break;
                                }
                                result = (u16)work->x;
                                work->cell.flags = faceTop;
                                // Preserve the coordinate/store order.
                                __asm__("" : "=r"(work) : "0"(work));
                                clip = (u16)work->z;
                                *(s32*)&work->normal.vx = 0;
                                *(s32*)&work->normal.vz = 0x1000;
                                work->drawSide = 1;
                                flags = result + 64;
                                clip -= 64;
                                work->vertex[0].vx = result;
                                work->vertex[2].vx = result;
                                work->vertex[1].vx = flags;
                                work->vertex[3].vx = flags;
                                work->vertex[0].vz = clip;
                                work->vertex[1].vz = clip;
                                work->vertex[2].vz = clip;
                                work->vertex[3].vz = clip;
                                break;
                            }
                            case 1: {
                                faceTop = work->cell.unk8;
                                if (faceTop <= (u16)work->cell.height) {
                                    break;
                                }
                                *(s32*)&work->normal.vz = 0xF000;
                                // Preserve the coordinate/store order.
                                __asm__("" : "=r"(work) : "0"(work));
                                result = (u16)work->x;
                                flags = (u16)work->z;
                                work->cell.flags = faceTop;
                                *(s32*)&work->normal.vx = 0;
                                work->drawSide = 1;
                                clip = result + 64;
                                work->vertex[1].vx = result;
                                work->vertex[3].vx = result;
                                work->vertex[0].vx = clip;
                                work->vertex[2].vx = clip;
                                work->vertex[0].vz = flags;
                                work->vertex[1].vz = flags;
                                work->vertex[2].vz = flags;
                                work->vertex[3].vz = flags;
                                break;
                            }
                            case 2: {
                                faceTop = work->cell.unk4;
                                if (faceTop <= (u16)work->cell.height) {
                                    break;
                                }
                                result = (u16)work->z;
                                work->cell.flags = faceTop;
                                // Preserve the coordinate/store order.
                                __asm__("" : "=r"(work) : "0"(work));
                                clip = (u16)work->x;
                                *(s32*)&work->normal.vx = 0x1000;
                                *(s32*)&work->normal.vz = 0;
                                work->drawSide = 1;
                                flags = result - 64;
                                work->vertex[0].vx = clip;
                                work->vertex[1].vx = clip;
                                work->vertex[2].vx = clip;
                                work->vertex[3].vx = clip;
                                work->vertex[0].vz = result;
                                work->vertex[2].vz = result;
                                work->vertex[1].vz = flags;
                                work->vertex[3].vz = flags;
                                break;
                            }
                            case 3: {
                                faceTop = work->cell.unk6;
                                if (faceTop <= (u16)work->cell.height) {
                                    break;
                                }
                                *(s32*)&work->normal.vx = 0xF000;
                                // Preserve the coordinate/store order.
                                __asm__("" : "=r"(work) : "0"(work));
                                result = (u16)work->x;
                                work->cell.flags = faceTop;
                                // Preserve the coordinate/store order.
                                __asm__("" : "=r"(work) : "0"(work));
                                clip = (u16)work->z;
                                *(s32*)&work->normal.vz = 0;
                                work->drawSide = 1;
                                result += 64;
                                flags = clip - 64;
                                work->vertex[0].vx = result;
                                work->vertex[1].vx = result;
                                work->vertex[2].vx = result;
                                work->vertex[3].vx = result;
                                work->vertex[1].vz = clip;
                                work->vertex[3].vz = clip;
                                work->vertex[0].vz = flags;
                                work->vertex[2].vz = flags;
                                break;
                            }
                            }
                            if (!work->drawSide) {
                                continue;
                            }
                            faceBottom = work->cell.height;
                            __asm__("" : "=r"(work) : "0"(work));
                            height = faceBottom;
                            // Identical copies preserve the height operand.
                            if (height) {
                                flags = height;
                            } else {
                                flags = height;
                            }
                            work->vertex[0].vy = flags;
                            work->vertex[1].vy = flags;
                            gte_ldvertex_lw(0, 1, work, 0);
                            gte_ldvertex_lw(2, 3, work, 8);
                            gte_rtpt();
                            step = 64 - (height & 63);
                            faceTop = work->cell.flags;
                            __asm__("" : "=r"(work) : "0"(work));
                            if ((u32)faceTop < (u32)(height + step)) {
                                step = faceTop - height;
                            }
                            work->vertex[2].vy = flags;
                            work->vertex[0].vy = height + step;
                            work->vertex[1].vy = height + step;
                            gte_stdata_m(12, work->xy[0]);
                            gte_stdata_m(13, work->xy[1]);
                            gte_stdata_m(17, work->depthPair[0]);
                            gte_stdata_m(18, work->depthPair[1]);
                            coordinates = (u32*)&packet->x3;
                            do {
                                // Wrapper preserves the midpoint load order.
                                do {
                                    // Reuse flags for the second vertex coordinate.
                                    dz = work->vertex[0].vx;
                                    flags = work->vertex[1].vx;
                                    dy = work->vertex[0].vy;
                                    dz += flags;
                                    flags = work->vertex[2].vy;
                                    // Dead if preserves the midpoint accumulator.
                                    if (dz) {
                                        result = 0;
                                    }
                                    dz /= 2;
                                    // Wrapper preserves the midpoint load.
                                    do {
                                        dx = work->vertex[0].vz;
                                    } while (0);
                                    dy += flags;
                                    flags = work->vertex[1].vz;
                                    // Dead if preserves the midpoint accumulator.
                                    if (dy) {
                                        result = 0;
                                    }
                                    dy /= 2;
                                    dx += flags;
                                    dx /= 2;
                                } while (0);
                                {
                                    cameraXV = (u16)work->camera.vx;
                                    cameraYV = (u16)work->camera.vy;
                                    // Dead if preserves a conversion operand.
                                    if (cameraYV) {
                                        result = 0;
                                    }
                                    cameraZV = work->camera.vz;
                                    __asm__("" : "=r"(work) : "0"(work));
                                    cameraXV <<= 16;
                                    cameraXV = (s32)cameraXV >> 16;
                                    dz -= (s32)cameraXV;
                                    cameraYV <<= 16;
                                    cameraYV = (s32)cameraYV >> 16;
                                    dy -= (s32)cameraYV;
                                    dx -= cameraZV;
                                }
                                gte_ldIR1(dz);
                                gte_ldIR2(dy);
                                gte_ldIR3(dx);
                                gte_ldvertex_lw(0, 1, work, 0);
                                gte_sqr0_b();
                                gte_ldvertex_lw(2, 3, work, 8);
                                gte_ldvertex_lw(4, 5, work, 8);
                                gte_nop();
                                gte_stMAC1(zeros);
                                gte_stMAC2(shift);
                                gte_stMAC3(sum);
                                zeros = (u32)zeros + (u32)shift;
                                zeros = (u32)zeros + (u32)sum;
                                gte_ldlzc(zeros);
                                gte_ldIR1(dz);
                                gte_ldIR2(dy);
                                gte_ldIR3(dx);
                                gte_readLZCR(sum);
                                sum = (sum >> 1) << 1;
                                shift = (31 - sum) / 2;
                                if (sum == 32) {
                                    zeros = 0;
                                }
                                if (sum < 24) {
                                    zeros >>= 24 - sum;
                                } else {
                                    zeros = (u32)zeros << (sum - 24);
                                }
                                gte_lddp((s32)D_800AD58C[zeros]);
                                gte_gpf0();
                                zeros = (s32)((u32)D_800AD40C[zeros] << shift) >> 12;
                                work->distance = zeros;
                                if (work->farDistance < work->distance) {
                                    height += step;
                                    step = (u32)work->cell.flags - height;
                                    if ((u32)step > 64) {
                                        step = 64;
                                    }
                                    continue;
                                }
                                gte_stMAC1(dz);
                                gte_stMAC2(dy);
                                gte_stMAC3(dx);
                                gte_rtpt_b();
                                dz = (dz >> shift) & 0xFFFF;
                                dz |= (u32)(dy >> shift) << 16;
                                dx = (dx >> shift) & 0xFFFF;
                                gte_ldL11L12(dz);
                                gte_ldL13L21(dx);
                                height += step;
                                savedX = work->depthPair[0];
                                savedY = work->depthPair[1];
                                step = (u32)work->cell.flags - height;
                                if ((u32)step > 64) {
                                    step = 64;
                                }
                                work->vertex[2].vy = height;
                                work->vertex[0].vy = height + step;
                                work->vertex[1].vy = height + step;
                                gte_stFLAG(flags);
                                gte_stdata_m(12, work->xy[2]);
                                gte_stdata_m(13, work->xy[3]);
                                gte_ldSZ0(savedX);
                                gte_ldSZ3(savedY);
                                gte_stdata_m(17, work->depthPair[0]);
                                gte_stdata_m(18, work->depthPair[1]);
                                gte_avsz4_b();
                                savedX = work->xy[0];
                                savedY = work->xy[1];
                                work->xy[0] = work->xy[2];
                                work->xy[1] = work->xy[3];
                                if (flags < 0) {
                                    continue;
                                }
                                gte_nop();
                                gte_ldSXY2(savedX);
                                gte_stOTZ(flags);
                                gte_nop();
                                if (flags >= 0x600) {
                                    continue;
                                }
                                work->depth = flags;
                                gte_nclip_b();
                                coordinates[-3] = savedX;
                                coordinates[-2] = savedY;
                                coordinates[-1] = work->xy[2];
                                coordinates[0] = work->xy[3];
                                gte_stdata_m(24, work->clip);
                                gte_ldSXYP(savedY);
                                gte_nclip();
                                gte_nop();
                                gte_ldv1(verticalLight);
                                gte_readMAC0(clip);
                                if (work->clip >= 0 && clip <= 0) {
                                    continue;
                                }
                                alpha = 0;
                                gte_llv1();
                                fogRed = work->fog.r;
                                fogBlue = work->fog.b;
                                __asm__("" : "=r"(work) : "0"(work));
                                dy = fogRed;
                                // Dead if preserves the byte conversion order.
                                if (dy) {
                                    result = 0;
                                }
                                fogGreen = work->fog.g;
                                __asm__("" : "=r"(work) : "0"(work));
                                dz = fogBlue;
                                dx = fogGreen;
                                gte_ldvertex_lw(0, 1, work, 144);
                                gte_ldctl0(16);
                                gte_ldctl0(17);
                                gte_ldctl0(19);
                                gte_stMAC1(intensity);
                                if (intensity >= work->shadeThreshold) {
                                    alpha = (s32)((u32)(intensity - work->shadeThreshold) << 7) /
                                            (0x1000 - work->shadeThreshold);
                                    if (alpha > 128) {
                                        alpha = 128;
                                    }
                                    value = (u32)D_800AD78C[alpha] * (u32)(D_800AD484 - work->distance);
                                    alpha = value / work->farDistance;
                                }
                                if (alpha > 0) {
                                    gte_ldIR1(dy);
                                    gte_ldIR2(dx);
                                    gte_ldIR3(dz);
                                    gte_lddp(alpha);
                                    gte_gpf0();
                                    gte_stMAC1(dy);
                                    gte_stMAC2(dx);
                                    gte_stMAC3(dz);
                                    dy >>= 8;
                                    dx >>= 8;
                                    dx <<= 16;
                                    dz >>= 8;
                                    gte_ldLR1LR2(dy);
                                    gte_ldLR3LG1(dx);
                                    gte_ldLB1LB2(dz);
                                }
                                gte_nccs();
                                coordinates += sizeof(POLY_F4) / sizeof(u32); // with packet++
                                // Tie the packet coordinate base.
                                __asm__("" : "=r"(coordinates) : "0"(coordinates));
                                // Tie the scratch base.
                                __asm__("" : "=r"(work) : "0"(work));
                                result = work->depth;
                                __asm__("" : "=r"(work) : "0"(work));
                                entry = (u32*)work->ot;

                                entry += result;
#ifdef PLATFORM_PSYZ
                                SUBMAR_ADD_PRIM(OT_ENTRY(work->ot, result), packet, 5);
#else
                                packet->tag = ((*entry << 8) >> 8) | 0x05000000;
                                *entry = ((u32)packet << 8) >> 8;
#endif
                                packet++;
                                gte_stdata_sw(22, packet, -20);
                            } while ((u32)height < work->cell.flags);
                        } while (work->side < 4);
                    verticalColumnNext:
                        lastColumnV = work->minX;
                        __asm__("" : "=r"(work) : "0"(work));
                        column--;
                    } while (column >= lastColumnV);
                }
                lastRowV = work->minZ;
                __asm__("" : "=r"(work) : "0"(work));
                row--;
                zeros = row * 64;
            } while (row >= lastRowV);
            // The inner loop exits only when this condition is false.
            // The dead if retains the row branch.
            if (row >= lastRowV) {
                goto verticalRowInit;
            }
        } while (0);
    }

    return (u8*)packet;
}

void func_800A2E7C(void) {
    u8* src = D_800B0E5C.grid;
    SubmarCell* cell = D_800B5F4C;
    s32 base;
    s32 height;
    s32 i;

    base = D_800B0E5C.unk1004 - 0x30;
    do {
        height = *src++ + base;
        if (height < 0) {
            height = 0;
        }
        if (height > 0x10) {
            height = 0x10;
        }
        cell->unkE = height << 6;
        cell->height = height << 6;
        cell->unkC = height << 6;
        cell->flags = 0;
        cell++;
    } while (cell < &D_800B5F4C[0x1000]);
    cell = D_800B5F4C;
    for (i = 0; i < 0x1000; i++) {
        if (i % 64 != 63) {
            cell->unk6 = cell[1].height;
        } else {
            cell->unk6 = 0x3C0;
        }
        if (i % 64 != 0) {
            cell->unk4 = cell[-1].height;
        } else {
            cell->unk4 = 0x3C0;
        }
        if (i / 64 != 63) {
            cell->unk2 = cell[64].height;
        } else {
            cell->unk2 = 0x3C0;
        }
        if (i / 64 != 0) {
            cell->unk8 = cell[-64].height;
        } else {
            cell->unk8 = 0x3C0;
        }
        cell++;
    }
}

// Gives up to `count` cells (500 at most) the flag 0x2000 and a random value
// at 0xC, not above the value at 0xE. A cell within two rows and two columns
// of cell D_800AE8D0.unk90 is passed over. The grid is scanned again until `count`
// cells are done or no cell is left without the flag.
void func_800A2FB8(s16 count) {
    s32 limit;
    s32 row;
    s32 col;
    s32 found;
    s32 i;
    s32 height;
    s32 dx;
    s32 dy;

    limit = D_800B0E5C.unk1008 / 4096;
    row = D_800AE8D0.unk90 / 64;
    col = D_800AE8D0.unk90 % 64;
    if (count > 0x1F4) {
        count = 0x1F4;
    }
    while (count > 0) {
        found = 0;
        for (i = 0; i < 0x1000; i++) {
            if (D_800B5F4C[i].flags & 0x2000) {
                continue;
            }
            found = 1;
            dy = i / 64 - row;
            dx = i % 64 - col;
            if (dy >= -2 && dy <= 2 && dx >= -2 && dx <= 2) {
                continue;
            }
            if (limit >= (u16)D_800B5F4C[i].unkE) {
                continue;
            }
            if ((s16)rand() >= 0x7F) {
                continue;
            }
            D_800B5F4C[i].flags = 0x2000;
            height = 0x400 - (rand() * 8 / 0x7FFF) * 64;
            if (height < 0) {
                height = 0;
            }
            if ((u16)D_800B5F4C[i].unkE < height) {
                height = (u16)D_800B5F4C[i].unkE;
            }
            D_800B5F4C[i].unkC = height;
            count--;
            if (count <= 0) {
                break;
            }
        }
        if (!found) {
            break;
        }
    }
}

// Moves each cell one step towards its target height and tells the four
// neighbours. A cell with flag 0x8000 counts down in the low byte of its flags.
void func_800A3188(void) {
    SubmarCell* cell;
    SubmarCell* left;
    SubmarCell* right;
    SubmarCell* up;
    SubmarCell* down;
    u32 i;
    s32 height;
    s32 flags;
    s32 target;
    s32 diff;
    s32 state;

    i = 0;
    cell = D_800B5F4C;
    left = cell - 1;
    right = cell + 1;
    up = cell - 64;
    down = cell + 64;
    for (; i < 0x1000; i++) {
        height = (u16)cell->height;
        flags = cell->flags;
        target = (u16)cell->unkE;
        if (flags & 0x1000) {
            target = (u16)cell->unkC;
        }
        if (height != target) {
            if (height < target) {
                if (target - height > 2) {
                    height += 2;
                } else {
                    height += 1;
                }
            } else {
                diff = height - target;
                if (diff > 4) {
                    height -= diff / 4;
                } else {
                    height -= 1;
                }
            }
            cell->height = height;
            if (i % 64 != 0) {
                left->unk6 = height;
            }
            if (i % 64 != 63) {
                right->unk4 = height;
            }
            if (i / 64 != 63) {
                down->unk8 = height;
            }
            if (i / 64 != 0) {
                up->unk2 = height;
            }
        } else {
            cell->flags = flags & ~0x1000;
        }
        // From here `height` holds the countdown.
        state = cell->flags;
        if (state & 0x8000) {
            height = state & 0xFF;
            height--;
            state &= 0xFF00;
            if (height < 0) {
                height = 0;
                cell->unkC = cell->unkE;
                state = 0;
            }
            cell->flags = state | height;
        }
        cell++;
        left++;
        right++;
        down++;
        up++;
    }
}

// As func_800A96C8, for the 12 entries of D_800B08EC whose unk34 has bit 0 or 1 set: the direction
// from the entry to its unk58 point, then two angles of it in unk24.vx and unk24.vy.
void func_800A32C8(void) {
    extern VECTOR D_800AD430;
    extern VECTOR D_800AD410;
    VECTOR* direction = (VECTOR*)0x1F800000;
    s32 horizontal;
    s32 x;
    s32 y;
    Unk800B08EC* obj;

    obj = D_800B08EC;
    do {
        if (obj->unk34 & 3) {
            direction->vx = (s32)((u32)obj->unk58->x - (u32)obj->unk0) >> 12;
            direction->vy = (s32)((u32)obj->unk58->y - (u32)obj->unk4) >> 12;
            direction->vz = (s32)((u32)obj->unk58->z - (u32)obj->unk8) >> 12;
            func_800A35F4(direction);
            // The rotation matrix holds the direction on its diagonal; op12 then crosses it with an
            // axis into direction[1]. y carries vy, then vz.
            x = direction->vx;
            y = direction->vy;
            gte_ldR11R12(x);
            gte_ldR22R23(y);
            y = direction->vz;
            gte_ldR33(y);
            gte_ldlvl_3(&D_800B5F3C);
            gte_op12();
            gte_stlvnl_m(direction + 1);
            if (func_800A35F4(direction + 1) == 0) {
                gte_ldlvl_3(&D_800AD430);
                gte_op12();
                gte_stlvnl_m(direction + 1);
                if (func_800A35F4(direction + 1) == 0) {
                    gte_ldlvl_3(&D_800AD410);
                    gte_op12();
                    gte_stlvnl_m(direction + 1);
                    func_800A35F4(direction + 1);
                }
            }
            {
                // The square root of vx * vx + vz * vz, in the fixed GTE work registers $12 to
                // $14
                GTE_WORK_LOCAL(s32, sum, 12);
                GTE_WORK_LOCAL(s32, shift, 13);
                GTE_WORK_LOCAL(s32, zeros, 14);

                gte_ldIR1_m(direction->vx);
                gte_lddat0(10);
                gte_ldIR3_m(direction->vz);
                gte_sqr0();
                gte_stMAC1(sum);
                gte_readMAC3(shift);
                sum += shift;
                gte_ldlzc(sum);
                gte_readLZCR_w(zeros);
                zeros = (zeros >> 1) << 1;
                shift = (31 - zeros) / 2;
                if (zeros == 32) {
                    sum = 0;
                }
                if (zeros < 24) {
                    sum >>= 24 - zeros;
                } else {
                    sum <<= zeros - 24;
                }
                horizontal = (s32)((u32)D_800AD40C[sum] << shift) >> 12;
            }
            obj->unk24.vx = -func_800A3534(direction->vy, horizontal);
            obj->unk24.vy = -func_800A3534(direction[1].vz, direction[1].vx);
            obj->unk24.vz = 0;
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
}

// Hand-edited assembly: the divide has no zero check and a `nop` sits between
// `div` and `mflo`, which this toolchain never emits (best C:
// 58 instructions against 48, with the checks). The angle of (x, y) from the
// libgte arctangent table; 0x1000 is a full turn.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/submar/nonmatchings/submar", func_800A3534);
#else
s32 func_800A3534(s32 y, s32 x) {
    extern s16 LIBGTE_RATAN_ratan_tbl[];
    s32 absY = y;
    s32 absX = x;
    s32 swapped;
    s32 angle;
    s32 temp;

    if (absY < 0) {
        absY = -absY;
    }
    if (absX < 0) {
        absX = -absX;
    }
    if (absX == 0) {
        if (absY == 0) {
            return 0;
        }
        angle = 0x400;
    } else {
        swapped = 0;
        if (absY >= absX) {
            temp = absX;
            absX = absY;
            absY = temp;
            swapped = 1;
        }
        if (absY > 0x1FFFFF) {
            absX >>= 10;
        } else {
            absY <<= 10;
        }
        angle = LIBGTE_RATAN_ratan_tbl[(absY / absX) & 0x3FF];
        if (swapped == 1) {
            angle = 0x400 - angle;
        }
    }
    if (x < 0) {
        angle = 0x800 - angle;
    }
    if (y < 0) {
        angle = -angle;
    }
    return angle;
}
#endif

// Scales the vector to length 0x1000 in place and returns the old length.
// The GTE takes 16 bits of each component. The tables hold square roots and
// inverse square roots for the top eight bits of the squared length.
s32 func_800A35F4(VECTOR* vec) {
    extern u16 D_800AD40C[];
    extern u16 D_800AD58C[];
    s32 x = vec->vx;
    s32 y = vec->vy;
    s32 z = vec->vz;
    s32 sum;
    s32 squareY;
    s32 squareZ;
    s32 zeros;
    s32 shift;
    s32 scaledX;
    s32 scaledY;
    s32 scaledZ;

    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_sqr0();
    gte_stMAC1(sum);
    gte_stMAC2(squareY);
    gte_stMAC3(squareZ);
    sum += squareY;
    sum += squareZ;
    gte_ldlzc(sum);
    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_readLZCR(zeros);
    zeros = (zeros >> 1) << 1;
    shift = (31 - zeros) / 2;
    if (zeros == 32) {
        sum = 0;
    }
    if (zeros < 24) {
        sum >>= 24 - zeros;
    } else {
        sum <<= zeros - 24;
    }
    gte_lddp((s32)D_800AD58C[sum]);
    sum = D_800AD40C[sum];
    gte_gpf0_b();
    sum = (sum << shift) >> 12;
    gte_stMAC1(scaledX);
    gte_stMAC2(scaledY);
    gte_stMAC3(scaledZ);
    scaledX >>= shift;
    scaledY >>= shift;
    scaledZ >>= shift;
    vec->vx = scaledX;
    vec->vy = scaledY;
    vec->vz = scaledZ;
    return sum;
}

extern u16 D_800AD58C[];
extern s32 D_800AD8D4;
extern s32 D_800AD8D8;
extern s32 D_800AEA1C;

void func_800A36F4(void) {
    Unk800B08EC* obj = D_800B08EC;
    SubmarObject* shot;
    Unk800B265C* waypoint;
    s32 target, delta, speed;
    s32 x, y, z;
    s32 dx, dy, dz, scale;
    s32 value;
    s32 trailXY, trailZ;
    s32 countdown;
    s16* sinCosX;
    s16* sinCosY;
    s32 cosX;
    u16 cosY;
    s32 i, j;
    u32 state;
    SVECTOR* trail;
    do {
        s32 activeFlags;
        if (obj->unk34 & 3) {
            s32 angle, delta;
            target = (obj->unk24.vx + 0x1000) & 0xFFF;
            angle = (obj->unk1C + 0x1000) & 0xFFF;
            delta = target - angle;
            if (delta > 0x800) {
                delta -= 0x1000;
            }
            if (delta < -0x800) {
                delta += 0x1000;
            }
            if (delta > 0) {
                delta = 4;
            } else if (delta < 0) {
                delta = -4;
            }
            angle += delta;
            if (angle > 0x800) {
                angle -= 0x1000;
            }
            if (angle < -0x800) {
                angle += 0x1000;
            }
            obj->unk1C = angle;
            target = (obj->unk24.vy + 0x1000) & 0xFFF;
            angle = (obj->unk1E + 0x1000) & 0xFFF;
            delta = target - angle;
            if (delta > 0x800) {
                delta -= 0x1000;
            }
            if (delta < -0x800) {
                delta += 0x1000;
            }
            if (delta > 0) {
                delta = 8;
            } else if (delta < 0) {
                delta = -8;
            }
            angle += delta;
            if (angle > 0x800) {
                angle -= 0x1000;
            }
            if (angle < -0x800) {
                angle += 0x1000;
            }
            obj->unk1E = angle;
            sinCosX = &LIBGTE_CSTBL_rcossin_tbl[((obj->unk1C + 0x1000) & 0xFFF) * 2];
            sinCosY = &LIBGTE_CSTBL_rcossin_tbl[((obj->unk1E + 0x1000) & 0xFFF) * 2];
            cosX = sinCosX[1];
            value = cosX * sinCosY[0];
            cosY = sinCosY[1];
            obj->unk14.vy = -sinCosX[0];
            obj->unk14.vx = value >> 12;
            obj->unk14.vz = (cosX * (s16)cosY) >> 12;
        }
        state = obj->unk34;
        if (state & 1) {
            speed = obj->unk2C;
            dx = obj->unk14.vx * speed;
            dz = obj->unk14.vz * speed;
            dy = obj->unk14.vy * speed;
            x = obj->unk0 + (dx >> 12);
            z = obj->unk8 + (dz >> 12);
            y = obj->unk4 + (dy >> 12);
            if ((u32)(x + 0x800000) > 0x1000000 || (u32)y > 0x400000 || (u32)(z + 0x800000) > 0x1000000) {
                obj->unk34 = (obj->unk34 & ~1) | 2;
                continue;
            }
            obj->unk0 = x;
            obj->unk8 = z;
            obj->unk4 = y;
            x >>= 12;
            z >>= 12;
            x = (x + 0x800) / 64;
            if (x < 0) {
                x = 0;
            }
            if (x >= 64) {
                x = 63;
            }
            z = (0x800 - z) / 64;
            if (z < 0) {
                z = 0;
            }
            if (z >= 64) {
                z = 63;
            }
            obj->unk70 = z * 64 + x;
            delta = obj->unk30 - speed;
            if (delta > 8 || delta < -8) {
                delta /= 8;
            } else if (delta > 0) {
                delta = 1;
            } else if (delta < 0) {
                delta = -1;
            }
            speed += delta;
            obj->unk2C = speed;
        } else if (state & 0x20) {
            s32 cell, depth;
            s16 pitch, roll;
            cell = ((0x800 - (obj->unk8 >> 12)) / 64) * 64 + ((obj->unk0 >> 12) + 0x800) / 64;
            depth = obj->unk4;
            if (depth < ((u16)D_800B5F4C[cell].unkE << 12)) {
                obj->unk4 = depth + 0x800;
                pitch = obj->unk1C;
                if (pitch >= -0x2FF) {
                    obj->unk1C = pitch - 4;
                }
                roll = obj->unk20;
                if (roll >= -0x2FF) {
                    obj->unk20 = roll - 4;
                    obj->unk0 += obj->unk14.vx / 4;
                    obj->unk8 += obj->unk14.vz / 4;
                }
            } else {
                obj->unk34 = 0;
                D_800AD8E0++;
                D_800AD8E4--;
            }
        }
        if (obj->unk34 & 1) {
            Unk800B265C* node;
            s32 waypointX, waypointY, waypointZ, waypointSum, waypointZeros, waypointShift;
            s32 squareY, squareZ;
            node = obj->unk58;
            waypointX = (node->x - obj->unk0) >> 12;
            waypointY = (node->y - obj->unk4) >> 12;
            waypointZ = (node->z - obj->unk8) >> 12;
            gte_ldIR1(waypointX);
            gte_ldIR2(waypointY);
            gte_ldIR3(waypointZ);
            gte_sqr0();
            gte_stMAC1(waypointSum);
            gte_stMAC2(squareY);
            gte_stMAC3(squareZ);
            waypointSum += squareY;
            waypointSum += squareZ;
            gte_ldlzc(waypointSum);
            gte_nop();
            gte_nop();
            gte_readLZCR(waypointZeros);
            waypointZeros = (waypointZeros >> 1) << 1;
            waypointShift = (31 - waypointZeros) / 2;
            if (waypointZeros == 32) {
                waypointSum = 0;
            }
            if (waypointZeros < 24) {
                waypointSum >>= 24 - waypointZeros;
            } else {
                waypointSum <<= waypointZeros - 24;
            }
            waypointSum = (s32)(D_800AD40C[waypointSum] << waypointShift) >> 12;
            obj->unk5C = waypointSum;
        }
        activeFlags = obj->unk34;
        if (activeFlags & 3) {
            s32 playerX, playerY, playerZ, playerSum, playerZeros, playerShift;
            s32 squareY, squareZ;
            s32 matrixWord, dot;
            s32 normalX, normalY, normalZ;
            playerX = (obj->unk0 - D_800AE8D0.unk0.vx) >> 12;
            playerY = (obj->unk4 - D_800AE8D0.unk0.vy) >> 12;
            playerZ = (obj->unk8 - D_800AE8D0.unk0.vz) >> 12;
            gte_ldIR1(playerX);
            gte_ldIR2(playerY);
            gte_ldIR3(playerZ);
            gte_sqr0();
            obj->unk4C.vx = playerX;
            obj->unk4C.vy = playerY;
            obj->unk4C.vz = playerZ;
            gte_stMAC1(playerSum);
            gte_stMAC2(squareY);
            gte_stMAC3(squareZ);
            playerSum += squareY;
            playerSum += squareZ;
            gte_ldlzc(playerSum);
            gte_ldIR1(playerX);
            gte_ldIR2(playerY);
            gte_ldIR3(playerZ);
            gte_readLZCR(playerZeros);
            playerZeros = (playerZeros >> 1) << 1;
            playerShift = (31 - playerZeros) / 2;
            if (playerZeros == 32) {
                playerSum = 0;
            }
            if (playerZeros < 24) {
                playerSum >>= 24 - playerZeros;
            } else {
                playerSum <<= playerZeros - 24;
            }
            scale = D_800AD58C[playerSum];
            gte_lddp(scale);
            playerSum = D_800AD40C[playerSum];
            gte_gpf0_b();
            obj->unk40 = (s32)(playerSum << playerShift) >> 12;
            gte_stMAC1(normalX);
            gte_stMAC2(normalY);
            gte_stMAC3(normalZ);
            normalX >>= playerShift;
            normalY >>= playerShift;
            normalZ >>= playerShift;
            matrixWord = (normalX & 0xFFFF) | (normalY << 16);
            gte_ldL11L12(matrixWord);
            matrixWord = (normalZ & 0xFFFF) | (-normalX << 16);
            gte_ldL13L21(matrixWord);
            matrixWord = (-normalY & 0xFFFF) | (-normalZ << 16);
            gte_ldL22L23(matrixWord);
            gte_ldv0(&D_800AE8D0.unk2C);
            gte_llv0();
            gte_ldv1(&D_800AE8D0.unk1C);
            gte_ldv2(&obj->unk14);
            gte_readMAC1(dot);
            gte_llv1_b();
            if (dot < D_800AD8D4) {
                obj->unk34 &= ~4;
            } else {
                obj->unk34 |= 4;
            }
            obj->unk44 = dot;
            gte_readMAC1(dot);
            gte_llv2_b();
            obj->unk48 = dot;
            gte_stMAC2(dot);
            if (dot < D_800AD8D8) {
                obj->unk34 &= ~8;
            } else {
                obj->unk34 |= 8;
            }
        }
        if (obj->unk34 & 3) {
            if (obj->unk10 <= 0) {
                obj->unk34 = 0x20;
                obj->unk38 = 0;
                obj->unk3C = 0;
                obj->unk10 = 0;
                D_800AD8E4++;
                continue;
            }
            waypoint = obj->unk58;
            if (obj->unk5C < waypoint->unkC[1]) {
                obj->unk58 = waypoint->next;
                obj->unk30 = obj->unk58->unkC[2];
            }
            if ((obj->unk34 & 8) && D_800AD8F0 != 0 && obj->unk38 != 0) {
                // Compare signed byte addresses, as in the target.
                i = 0;
                do {
                    if (obj->timers[i] == 0x20000) {
                        for (j = 16; j < 32; j++) {
                            shot = &D_800F5F6C[j];
                            if (shot->unk7C == 1) {
                                if (obj->unk40 < 0x200) {
                                    shot->pos.vx = obj->unk0;
                                    shot->pos.vy = obj->unk4;
                                    shot->pos.vz = obj->unk8;
                                    shot->trailStorage[0].vx = obj->unk0 >> 12;
                                    shot->trailStorage[0].vy = obj->unk4 >> 12;
                                    shot->trailStorage[0].vz = obj->unk8 >> 12;
                                    shot->unk10.vx = D_800AE8D0.unk0.vx;
                                    shot->unk10.vy = D_800AE8D0.unk0.vy;
                                    shot->unk10.vz = D_800AE8D0.unk0.vz;
                                    shot->unk20.vx = obj->unk1C;
                                    shot->unk20.vy = obj->unk1E;
                                    shot->unk20.vz = obj->unk20;
                                    shot->unk70 = D_800B0E5C.unk1024 / 2;
                                    shot->unk74 = D_800B0E5C.unk1028;
                                    shot->unk7C = 2;
                                    shot->unk84 = (SubmarTarget*)&D_800AE8D0;
                                    shot->unk88 = D_800AEA08;
                                    trail = D_800F5F6C[j].trailStorage;
                                    shot->trail[0] = trail;
                                    shot->trail[1] = trail + 1;
                                    shot->trail[2] = trail + 2;
                                    shot->trail[3] = trail + 3;
                                    shot->trail[4] = trail + 4;
                                    trailXY = ((s32*)trail)[0];
                                    trailZ = ((s32*)&D_800F5F6C[j].trailStorage[0])[1];
                                    ((s32*)&D_800F5F6C[j].trailStorage[1])[0] = trailXY;
                                    ((s32*)&D_800F5F6C[j].trailStorage[1])[1] = trailZ;
                                    ((s32*)&D_800F5F6C[j].trailStorage[2])[0] = trailXY;
                                    ((s32*)&D_800F5F6C[j].trailStorage[2])[1] = trailZ;
                                    ((s32*)&D_800F5F6C[j].trailStorage[3])[0] = trailXY;
                                    ((s32*)&D_800F5F6C[j].trailStorage[3])[1] = trailZ;
                                    ((s32*)&D_800F5F6C[j].trailStorage[4])[0] = trailXY;
                                    ((s32*)&D_800F5F6C[j].trailStorage[4])[1] = trailZ;
                                    obj->timers[i] = 0;
                                }
                                break;
                            }
                        }
                        break;
                    }
                    i++;
                } while ((s32)((u8*)obj + i * sizeof(obj->timers[0])) < (s32)((u8*)obj + sizeof(obj->timers)));
            }
            if (obj->unk40 <= D_800AEA10) {
                obj->unk34 |= 0x10;
                if (D_800AEA0C) {
                    delta = D_800AEA1C - obj->unk40;
                    if (delta >= 0 && delta <= D_800AEA14) {
                        state = obj->unk38;
                        switch (state) {
                        case 0:
                            obj->unk38 = 0x100;
                            obj->unk3C = 0x3C;
                            break;
                        case 0x200:
                            obj->unk38 = 0x400;
                            obj->unk3C = 0x2D;
                            break;
                        case 0x400:
                            // Self-store shown by the target.
                            obj->unk38 = state;
                            obj->unk3C = 0x2D;
                            break;
                        case 0x800:
                            obj->unk3C = 0x2D;
                            break;
                        }
                    } else {
                        state = obj->unk38;
                        // Empty if arms retain the state dispatch.
                        if (state == 0x200) {
                        } else if (state < 0x201) {
                            if (state == 0) {
                            } else if (state == 0x100) {
                                obj->unk38 = 0x200;
                                obj->unk3C = 0x2D;
                            }
                        }
                    }
                }
            } else {
                obj->unk38 = 0;
                obj->unk3C = 0;
                obj->unk34 &= ~0x10;
            }
            countdown = obj->unk3C - 1;
            obj->unk3C = countdown;
            if (countdown < 0) {
                switch ((u32)obj->unk38) {
                case 0x800:
                    obj->unk38 = 0x400;
                    obj->unk3C = 0x2D;
                    break;
                case 0x400:
                    obj->unk38 = 0x200;
                    obj->unk3C = 0x2D;
                    break;
                case 0x100:
                case 0x200:
                    obj->unk38 = 0;
                case 0:
                    obj->unk3C = 0;
                    break;
                default:
                    obj->unk3C = 0;
                    break;
                }
            }
            for (i = 0; i < 4; i++) {
                state = obj->timers[i];
                if (state & 0x10000) {
                    state &= 0xFFFF;
                    state--;
                    if (state == 0) {
                        state = 0x20000;
                    } else {
                        state = (state & 0xFFFF) | 0x10000;
                    }
                } else if (!(state & 0x20000)) {
                    state = 0x10060;
                }
                obj->timers[i] = state;
            }
        }
    } while (++obj < &D_800B08EC[12]);
}

// Twelve objects of 0x74 bytes at D_800B08EC. It retires the one with state
// 0x800 and picks the next by the smallest value at 0x40.
void func_800A435C(void) {
    Unk800B08EC* obj;
    Unk800B08EC* best;
    s32 min;

    obj = D_800B08EC;
    do {
        if (obj->unk38 & 0x800) {
            if (!(obj->unk34 & 0x10)) {
                obj->unk38 = 0;
                obj->unk3C = 0;
                break;
            }
            if (obj->unk34 & 4) {
                return;
            }
            obj->unk38 = 0x200;
            obj->unk3C = 0x2D;
            break;
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
    min = 0x7FFFFFFF;
    best = NULL;
    obj = D_800B08EC;
    do {
        if ((obj->unk34 & 0x14) == 0x14 && (obj->unk38 & 0x400) && obj->unk40 < min) {
            min = obj->unk40;
            best = obj;
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
    if (best != NULL) {
        best->unk38 = 0x800;
        best->unk3C = 0x2D;
    }
}

void func_800A44A4(void) {
    Unk800B08EC* obj;
    u8* prim;

    prim = D_8013660C[D_800AD3B8];
    obj = D_800B08EC;
    do {
        if ((obj->unk34 & 0x20) || ((obj->unk34 & 3) && (obj->unk34 & 0x10) && (obj->unk38 & 0xF00))) {
            D_800AEA90.vx = obj->unk0 >> 12;
            D_800AEA90.vy = obj->unk4 >> 12;
            D_800AEA90.vz = obj->unk8 >> 12;
            D_800AEA98.vx = obj->unk1C;
            D_800AEA98.vy = obj->unk1E;
            D_800AEA98.vz = obj->unk20;
            prim = func_800ABD4C(prim, obj->unk54);
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
    gte_SetRotMatrix(&D_800F5F4C);
    gte_SetTransMatrix(&D_800F5F4C);
}

// SXY0, or SXY0 and SXY1, to the points of a line primitive (offsets 8 and 12).
#ifdef PLATFORM_PSYZ
#define gte_stsxy0_line(r0) (*(u32*)&(r0)->x0 = Psyz_GteDataRead(12))
#define gte_stsxy01_line(r0) (*(u32*)&(r0)->x0 = Psyz_GteDataRead(12), *(u32*)&(r0)->x1 = Psyz_GteDataRead(13))
#else
#define gte_stsxy0_line(r0) __asm__ volatile("swc2	$12, 8( %0 )" : : "r"(r0) : "memory")
#define gte_stsxy01_line(r0)                                                                                           \
    __asm__ volatile("swc2	$12, 8( %0 );"                                                                              \
                     "swc2	$13, 12( %0 )"                                                                              \
                     :                                                                                                 \
                     : "r"(r0)                                                                                         \
                     : "memory")
#endif

extern u8 D_801C2880[2][0x1440];

// Draws vertical lines from each active object's grid height down to the object.
void func_800A4624(void) {
    Unk800B08EC* obj;
    u_long* ot;
    LINE_F3* prim;
    s32 y;
    s32 x;
    u32 height;
    u32 color;
    s32 z0;
    s32 z1;
    s32 flag;
    u32 z;

    obj = D_800B08EC;
    ot = D_801B730C[D_800AD3B8];
    prim = (LINE_F3*)D_801C2880[D_800AD3B8];
    do {
        if ((obj->unk34 & 3) && (obj->unk34 & 0x10) && (obj->unk38 & 0xF00)) {
            z = obj->unk8;
            z >>= 12;
            y = obj->unk4 >> 12;
            height = (u16)D_800B5F4C[obj->unk70].unkE;
            gte_ldVZ0(z);
            gte_ldVZ1(z);
            gte_ldVZ2(z);
            x = obj->unk0 >> 12;
            if ((u32)y < height) {
                do {
                    gte_ldVXY0((height << 16) | (x & 0xFFFF));
                    height -= 0x40;
                    if ((u32)y >= height) {
                        height = y;
                    }
                    gte_ldVXY1((height << 16) | (x & 0xFFFF));
                    gte_ldVXY2((height << 16) | (x & 0xFFFF));
                    gte_rtpt();
                    color = (height >> 2) & 0xFF;
                    if (obj->unk44 <= 0) {
                        color = ((color >> 1) + (color >> 2)) << 16;
                    } else {
                        switch ((u32)obj->unk38) {
                        case 0x800:
                            color = (color >> 1) + (color >> 2);
                            break;
                        case 0x400:
                            color = (color >> 1) | ((color >> 1) << 8);
                            break;
                        case 0x200:
                            color = (color >> 2) | ((color >> 2) << 8);
                            break;
                        case 0x100:
                            color = (color >> 1) << 8;
                            break;
                        }
                    }
                    if (height != y) {
                        color |= 0x4A000000;
                        *(u32*)&prim->r0 = color;
                        color = 0x55555555;
                        prim->pad = color;
                    } else {
                        color |= 0x42000000;
                        *(u32*)&prim->r0 = color;
                    }
                    gte_readflg(flag);
                    if (flag >= 0) {
                        if (height != y) {
                            gte_stsxy0_line(prim);
                            gte_readSXY1(z0);
                            *(u32*)&prim->x1 = z0;
                            z0 = (((u32)z0 >> 16) << 16) | (((s16)z0 + 2) & 0xFFFF);
                            *(u32*)&prim->x2 = z0;
                            gte_stSZ1(z0);
                            gte_readSZ2(z1);
                            if (z0 < z1) {
                                z1 = z0;
                            }
                            z1 >>= 2;
                            if (z1 >= 0x600) {
                                break;
                            }
#ifdef PLATFORM_PSYZ
                            SUBMAR_ADD_PRIM(OT_ENTRY(ot, z1), prim, 5);
#else
                            *(u32*)prim = ((*(u_long*)((u8*)ot + (z1 << 2)) << 8) >> 8) | 0x05000000;
                            *(u_long*)((u8*)ot + (z1 << 2)) = ((u32)prim << 8) >> 8;
#endif
                            prim++;
                        } else {
                            gte_stsxy01_line(prim);
                            gte_stSZ1(z0);
                            gte_readSZ2(z1);
                            if (z0 < z1) {
                                z1 = z0;
                            }
                            z1 >>= 2;
                            if (z1 >= 0x600) {
                                break;
                            }
#ifdef PLATFORM_PSYZ
                            SUBMAR_ADD_PRIM(OT_ENTRY(ot, z1), prim, 3);
#else
                            *(u32*)prim = ((*(u_long*)((u8*)ot + (z1 << 2)) << 8) >> 8) | 0x03000000;
                            *(u_long*)((u8*)ot + (z1 << 2)) = ((u32)prim << 8) >> 8;
#endif
                            prim = (LINE_F3*)((LINE_F2*)prim + 1);
                        }
                    }
                } while ((u32)y < height);
            }
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
}

extern u16 D_800AD8F4[8];

void func_800A4914(void) {
    Unk800B08EC* obj;
    LINE_F3* last;
    LINE_F3* line;
    u32 state;
    s32 val;
    s32 flag;
    s32 x;
    s16 y;
    s16 size;

    obj = D_800B08EC;
    last = D_801C5700[D_800AD3B8];
    line = last;
    do {
        state = obj->unk38;
        if (state != 0) {
            val = ((obj->unk0 >> 12) & 0xFFFF) | ((obj->unk4 >> 12) << 16);
            gte_ldVXY0(val);
            val = (obj->unk8 >> 12) & 0xFFFF;
            gte_ldVZ0(val);
            gte_rtps_nop();
            switch (state) {
            case 0x800:
                val = 0xC0;
                break;
            case 0x400:
                val = 0x8080;
                break;
            case 0x200:
                val = 0x4040;
                break;
            case 0x100:
                val = 0x8000;
                break;
            }
            if (obj->unk44 <= 0) {
                val = 0xC00000;
            }
            val |= 0x4A000000;
#ifdef PLATFORM_PSYZ
            // the colour and end words of this line and the next, by member
            *(u32*)&line[0].r0 = val;
            *(u32*)&line[1].r0 = val;
            line[0].pad = 0x55555555;
            line[1].pad = 0x55555555;
#else
            ((u32*)line)[1] = val;
            ((u32*)line)[7] = val;
            ((u32*)line)[5] = 0x55555555;
            ((u32*)line)[11] = 0x55555555;
#endif
            gte_readflg(flag);
            if (flag >= 0) {
                gte_readSXY2(val);
                x = (s16)val;
                y = val >> 16;
                size = obj->unk40 / 64;
                if (size >= 8) {
                    size = 7;
                }
                if (size < 0) {
                    size = 0;
                }
                size = D_800AD8F4[size];
                line->tag = 0x05000000;
                PSYZ_TAG_WORD(line, 0x05000000);
                line->x0 = x - size;
                line->y0 = y - size;
                line->y1 = y - size;
                line->x1 = x;
                line->x1 += size;
                line->x2 = x + size;
                line->y2 = y + size;
#ifdef PLATFORM_PSYZ
                catPrim(last, line);
#else
                *(u32*)last = (getlen(last) << 24) | (((u32)line << 8) >> 8);
#endif
                last = line;
                line++;
                line->x0 = x - size;
                line->y0 = y - size;
                line->x1 = x - size;
                line->y1 = y + size;
                line->x2 = x + size;
                line->y2 = y + size;
                line->tag = 0x05000000;
                PSYZ_TAG_WORD(line, 0x05000000);
#ifdef PLATFORM_PSYZ
                catPrim(last, line);
#else
                *(u32*)last = (getlen(last) << 24) | (((u32)line << 8) >> 8);
#endif
                last = line;
                line++;
            }
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
    termPrim(last);
}

void func_800A4B50(Unk800B265C* node) {
    u32 next;

    do {
        node->x <<= 18;
        next = (u32)node->next;
        node->y <<= 18;
        node->z <<= 18;
        if (next > 0x80) {
            next = 0;
        }
        node->next = &D_800B265C[next];
        node++;
    } while (node < &D_800B265C[0x80]);
}

// Fills the twelve objects from the level file and finds the grid cell of
// each. It counts the entries with flag 1 and adds up their values at 0x10.
void func_800A4BBC(Unk800B1EB0* src) {
    Unk800B08EC* obj;
    s32 col;
    s32 row;

    obj = D_800B08EC;
    D_800AD8DC = 0;
    D_800AD8E0 = 0;
    D_800AD8E4 = 0;
    D_800AD8E8 = 0;
    do {
        obj->unk0 = src->unk0 << 18;
        obj->unk4 = src->unk4 << 18;
        obj->unk8 = src->unk8 << 18;
        col = obj->unk0 >> 12;
        row = obj->unk8 >> 12;
        col = (col + 0x800) / 64;
        if (col < 0) {
            col = 0;
        }
        if (col > 0x3F) {
            col = 0x3F;
        }
        row = (0x800 - row) / 64;
        if (row < 0) {
            row = 0;
        }
        if (row > 0x3F) {
            row = 0x3F;
        }
        obj->unk70 = row * 64 + col;
        obj->unk10 = src->unk10;
        obj->unk1C = src->unk14;
        obj->unk1E = src->unk16;
        obj->unk20 = src->unk18;
        obj->unk2C = src->unk1C;
        obj->unk30 = src->unk20;
        obj->unk34 = src->unk24;
        if (src->unk24 & 1) {
            obj->unk58 = &D_800B265C[src->unk2C];
            obj->unk54 = D_800AEAA0[src->unk28];
            D_800AD8DC++;
            D_800AD8E8 += src->unk10;
        }
        src++;
        obj++;
    } while (obj < &D_800B08EC[12]);
}

void func_800A4D90(void) {
    u16 clut;
    SPRT* depthDigits;
    SPRT* speedDigits;
    s32 tens;
    s32 total;
    s32 digit;
    s32 i;

    clut = D_800AD904.clutId;
    ClearOTag(D_801BCF08, 20);
    ClearOTag(D_801BCF58, 8);
    for (i = 0; i < 4; i++) {
        SetDrawMode(
            &D_800AD97C[i].mode, 0, 0, getTPage(D_800AD904.mode, 1, D_800AD904.image.x, D_800AD904.image.y), NULL);
        D_800AD97C[i].sprt.clut = clut + 3;
        MargePrim(&D_800AD97C[i].mode, &D_800AD97C[i].sprt);
    }
    D_800AD97C[0].sprt.clut = clut + 1;
    D_800AD97C[1].sprt.clut = clut + 1;

    SetDrawMode(
        &D_800AD9FC.first.mode, 0, 0, getTPage(D_800AD904.mode, 1, D_800AD904.image.x, D_800AD904.image.y), NULL);
    D_800AD9FC.first.sprt.clut = clut;
    MargePrim(&D_800AD9FC.first.mode, &D_800AD9FC.first.sprt);
    SetDrawMode(
        &D_800AD9FC.chain.mode, 0, 0, getTPage(D_800AD904.mode, 0, D_800AD904.image.x, D_800AD904.image.y), NULL);
    catPrim(&D_800AD9FC.chain.mode, &D_800AD9FC.chain.sprt[0]);
    for (i = 0; i < 6; i++) {
        D_800AD9FC.chain.sprt[i].clut = clut;
        D_800AD9FC.chain.sprt[i + 1].clut = clut;
        catPrim(&D_800AD9FC.chain.sprt[i], &D_800AD9FC.chain.sprt[i + 1]);
    }
    catPrim(&D_800AD9FC.first.mode, &D_800AD9FC.chain.mode);

    SetDrawMode(
        &D_800ADAB4.first.mode, 0, 0, getTPage(D_800AD904.mode, 1, D_800AD904.image.x, D_800AD904.image.y), NULL);
    D_800ADAB4.first.sprt.clut = clut;
    MargePrim(&D_800ADAB4.first.mode, &D_800ADAB4.first.sprt);
    SetDrawMode(
        &D_800ADAB4.chain.mode, 0, 0, getTPage(D_800AD904.mode, 0, D_800AD904.image.x, D_800AD904.image.y), NULL);
    catPrim(&D_800ADAB4.chain.mode, &D_800ADAB4.chain.sprt[0]);
    for (i = 0; i < 6; i++) {
        D_800ADAB4.chain.sprt[i].clut = clut;
        D_800ADAB4.chain.sprt[i + 1].clut = clut;
        catPrim(&D_800ADAB4.chain.sprt[i], &D_800ADAB4.chain.sprt[i + 1]);
    }
    D_800ADB6C[0].clut = clut;
    D_800ADB6C[1].clut = clut;
    D_800ADB6C[2].clut = clut;
    D_800ADB6C[3].clut = clut;
    D_800ADBBC[0].clut = clut;
    catPrim(&D_800ADAB4.first.mode, &D_800ADAB4.chain.mode);
    catPrim(&D_800ADB6C[0], &D_800ADB6C[1]);
    catPrim(&D_800ADB6C[1], &D_800ADB6C[2]);
    catPrim(&D_800ADB6C[2], &D_800ADB6C[3]);
    termPrim(&D_800ADB6C[3]);
    catPrim(&D_800ADBBC[0], &D_800ADBBC[1]);
    for (i = 0; i < 3; i++) {
        depthDigits = &D_800ADBBC[i];
        depthDigits[1].clut = clut;
        catPrim(&D_800ADBBC[i + 1], &D_800ADBBC[i + 2]);
    }
    D_800ADBBC[4].clut = clut;
    D_800ADC20[0].clut = clut;
    termPrim(&D_800ADBBC[4]);
    catPrim(&D_800ADC20[0], &D_800ADC20[1]);
    for (i = 0; i < 3; i++) {
        speedDigits = &D_800ADC20[i];
        speedDigits[1].clut = clut;
        catPrim(&D_800ADC20[i + 1], &D_800ADC20[i + 2]);
    }
    D_800ADC20[4].clut = clut;
    D_800ADC84[0].clut = clut;
    D_800ADC84[1].clut = clut;
    D_800ADC84[2].clut = clut;
    termPrim(&D_800ADC20[4]);
    catPrim(&D_800ADC84[0], &D_800ADC84[2]);
    catPrim(&D_800ADC84[1], &D_800ADC84[2]);
    termPrim(&D_800ADC84[2]);

    SetDrawMode(&D_800ADCC0.mode, 0, 0, getTPage(D_800AD904.mode, 1, D_800AD904.image.x, D_800AD904.image.y), NULL);
    SetDrawMode(
        &D_800ADCC0.tail.mode, 0, 0, getTPage(D_800AD904.mode, 0, D_800AD904.image.x, D_800AD904.image.y), NULL);
    D_800ADCC0.tail.sprt.clut = clut;
    MargePrim(&D_800ADCC0.mode, &D_800ADCC0.poly);
    MargePrim(&D_800ADCC0.tail.mode, &D_800ADCC0.tail.sprt);
    catPrim(&D_800ADCC0.mode, &D_800ADCC0.tail.mode);
    termPrim(&D_800ADCC0.tail.mode);

    D_800ADD1C.poly.tpage = getTPage(D_800AD904.mode, 0, D_800AD904.image.x, D_800AD904.image.y);
    D_800ADD1C.sprt[0].clut = clut + 2;
    D_800ADD1C.sprt[1].clut = clut;
    D_800ADD1C.poly.clut = clut + 1;
    MargePrim(&D_800ADD1C.sprt[0], &D_800ADD1C.sprt[1]);
    catPrim(&D_800ADD1C.sprt[0], &D_800ADD1C.poly);
    termPrim(&D_800ADD1C.poly);

    D_800ADD8C.poly.tpage = getTPage(D_800AD904.mode, 0, D_800AD904.image.x, D_800AD904.image.y);
    D_800ADD8C.sprt[0].clut = clut + 2;
    D_800ADD8C.sprt[1].clut = clut;
    D_800ADD8C.poly.clut = clut + 1;
    D_800ADD8C.tail.clut = clut;
    MargePrim(&D_800ADD8C.sprt[0], &D_800ADD8C.sprt[1]);
    D_800ADDFC[0].clut = clut;
    D_800ADDFC[1].clut = clut;
    catPrim(&D_800ADD8C.sprt[0], &D_800ADD8C.poly);
    catPrim(&D_800ADD8C.poly, &D_800ADD8C.tail);
    termPrim(&D_800ADD8C.tail);
    MargePrim(&D_800ADDFC[0], &D_800ADDFC[1]);
    D_800ADE24[0].clut = clut;
    D_800ADE24[1].clut = clut;
    termPrim(&D_800ADDFC[0]);
    MargePrim(&D_800ADE24[0], &D_800ADE24[1]);
    D_800ADE4C[0].clut = clut;
    D_800ADE4C[1].clut = clut;
    termPrim(&D_800ADE24[0]);
    MargePrim(&D_800ADE4C[0], &D_800ADE4C[1]);
    termPrim(&D_800ADE4C[0]);
    for (i = 3; i >= 0; i--) {
        D_800ADE74[i].clut = clut;
    }
    for (i = 4; i < 8; i++) {
        D_800ADE74[i].clut = clut + 3;
    }
    for (i = 0; i < 7; i++) {
        catPrim(&D_800ADE74[i], &D_800ADE74[i + 1]);
    }
    D_800ADF14.clut = clut + 4;
    D_800ADF14.u0 = 0;
    D_800ADF14.v0 = 0x60;
    termPrim((void*)&D_800ADE74[7]);
    termPrim((void*)&D_800ADF14);
    for (i = 0; i < 5; i++) {
        D_800AE284[i].clut = clut + 7;
        catPrim(&D_800AE284[i], &D_800AE284[i + 1]);
    }
    D_800AE284[5].clut = clut + 7;
    termPrim(&D_800AE284[5]);

    SetDrawMode(&D_800ADF28, 0, 0, getTPage(D_800AD91C.mode, 1, D_800AD91C.image.x, D_800AD91C.image.y), NULL);
    addPrim(&D_801BCF08[14], &D_800ADF28);
    SetDrawMode(&D_800ADF34.mode, 0, 0, getTPage(D_800AD91C.mode, 1, D_800AD91C.image.x, D_800AD91C.image.y), NULL);
    MargePrim(&D_800ADF34.mode, &D_800ADF34.tile);
    termPrim(&D_800ADF34.mode);
    i = 0;
    for (; i < 14; i++) {
        D_800ADF50[i].clut = clut + 5;
        catPrim(&D_800ADF50[i], &D_800ADF50[i + 1]);
    }
    D_800ADF50[14].clut = clut + 5;
    termPrim(&D_800ADF50[14]);
    for (i = 0; i < 16; i++) {
        D_800AE07C[i].clut = clut + 5;
        catPrim(&D_800AE07C[i], &D_800AE07C[i + 1]);
    }
    D_800AE07C[16].clut = clut + 5;
    termPrim(&D_800AE07C[16]);
    for (i = 0; i < 8; i++) {
        D_800AE1D0[i].clut = clut + 5;
        catPrim(&D_800AE1D0[i], &D_800AE1D0[i + 1]);
    }
    D_800AE1D0[8].clut = clut + 5;
    termPrim(&D_800AE1D0[8]);
    for (i = 0; i < 4; i++) {
        D_800AE2FC[i].clut = clut + 5;
        catPrim(&D_800AE2FC[i], &D_800AE2FC[i + 1]);
    }
    D_800AE2FC[4].clut = clut + 5;
    termPrim(&D_800AE2FC[4]);
    for (i = 0; i < 7; i++) {
        D_800AE360[i].clut = clut + 5;
        catPrim(&D_800AE360[i], &D_800AE360[i + 1]);
    }
    D_800AE360[7].clut = clut + 5;
    termPrim(&D_800AE360[7]);
    for (i = 0; i < 9; i++) {
        D_800AE4DC[i].clut = clut + 5;
        catPrim(&D_800AE4DC[i], &D_800AE4DC[i + 1]);
    }
    D_800AE4DC[9].clut = clut + 5;
    termPrim(&D_800AE4DC[9]);
    for (i = 0; i < 10; i++) {
        D_800AE400[i].clut = clut + 5;
        catPrim(&D_800AE400[i], &D_800AE400[i + 1]);
    }
    D_800AE400[10].clut = clut + 5;
    termPrim(&D_800AE400[10]);
    total = D_800AD8DC;
    digit = total / 10;
    tens = digit * 16;
    digit = total % 10;
    D_800AE400[9].u0 = tens;
    D_800AE400[10].u0 = digit * 16;
}

// Works out the score, 0 to 99999, and writes its five digits as the u0 of
// five sprites. A leading zero takes tile 0xC, the blank.
void func_800A6158(void) {
    s32 total;
    s32 digit;
    s32 tile;
    s32 blank;
    Unk800B08EC* obj;

    total = 0;
    obj = D_800B08EC;
    do {
        if (obj->unk34 & 3) {
            total += obj->unk10;
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
    total = D_800AD8E8 - total;
    total += D_800AE8D0.unk10;
    total += D_800AD3B4;
    total -= D_800AE9FC * 100;
    if (total < 0) {
        total = 0;
    }
    if (total > 99999) {
        total = 99999;
    }
    blank = 1;
    digit = total / 10000;
    tile = digit;
    if (digit == 0) {
        tile = 0xC;
    } else {
        blank = 0;
    }
    total -= digit * 10000;
    D_800AE4DC[5].u0 = tile << 4;
    digit = total / 1000;
    tile = digit;
    if (digit == 0 && blank == 1) {
        tile = 0xC;
    } else {
        blank = 0;
    }
    total -= digit * 1000;
    D_800AE4DC[6].u0 = tile << 4;
    digit = total / 100;
    tile = digit;
    if (digit == 0 && blank == 1) {
        tile = 0xC;
    } else {
        blank = 0;
    }
    total -= digit * 100;
    D_800AE4DC[7].u0 = tile << 4;
    digit = total / 10;
    tile = digit;
    if (digit == 0 && blank == 1) {
        tile = 0xC;
    }
    D_800AE4DC[8].u0 = tile << 4;
    digit = total - digit * 10;
    D_800AE4DC[9].u0 = digit << 4;
}

void func_800A6384(void) {
    s32 total = D_800AD8E0 + D_800AD8E4;
    s32 digit = total / 10;
    s32 tens = digit * 16;

    digit = total % 10;
    D_800AE400[6].u0 = tens;
    D_800AE400[7].u0 = digit * 16;
}

void func_800A63E4(s32 arg0) {
    u32 first = 0x64808080;
    u32 second = 0x64202020;

    if (arg0 == 0) {
        first = 0x64202020;
        second = 0x64808080;
    }
    *(u32*)&D_800AE360[5].r0 = first;
    *(u32*)&D_800AE360[7].r0 = second;
}

void func_800A6420(s32 slot, s32 arg1) {
    void* first;
    void* last;

    if (slot >= 0 && slot < 20) {
        catPrim(&D_801BCF08[slot], &D_801BCF08[slot + 1]);
        if (arg1 == 1) {
            first = D_800AE5A4[slot].first;
            last = D_800AE5A4[slot].last;
            if (first != NULL && last != NULL) {
                addPrims(&D_801BCF08[slot], first, last);
            }
        }
    }
}

void func_800A64C0(s32 arg0) {
    void* first;
    void* last;

    catPrim(&D_801BCF08[16], &D_801BCF08[17]);
    if (arg0 != 0) {
        first = D_800AE644[arg0].first;
        last = D_800AE644[arg0].last;
        if (first != NULL && last != NULL) {
            addPrims(&D_801BCF08[16], first, last);
        }
    }
}

void func_800A6548(s32 arg0) {
    void* first;
    void* last;

    catPrim(&D_801BCF08[17], &D_801BCF08[18]);
    if (arg0 != 0) {
        first = D_800AE644[arg0].first;
        last = D_800AE644[arg0].last;
        if (first != NULL && last != NULL) {
            addPrims(&D_801BCF08[17], first, last);
        }
    }
}

// Links up to four sprites into the ordering table, one for each group of
// bits in D_800AE8D0.unk9C, and sets D_800AD93C from the sprites it linked.
void func_800A65D0(void) {
    s32 flags = D_800AE8D0.unk9C;
    s32 count = 0;

    if (flags & 0x300) {
        D_800AD97C[0].sprt.clut = D_800AD904.clutId + 3;
        if (flags & 0x200) {
            D_800AD97C[0].sprt.clut = D_800AD904.clutId + 1;
        }
        addPrim(D_801BCF58, &D_800AD97C[0]);
        count = 1;
    }
    if (flags & 0x400) {
        addPrim(&D_801BCF58[1], &D_800AD97C[1]);
        count += 2;
    }
    if (flags & 0x4000) {
        addPrim(&D_801BCF58[2], &D_800AD97C[2]);
        count += 3;
    }
    if (flags & 0x8000) {
        addPrim(&D_801BCF58[2], &D_800AD97C[3]);
        count += 5;
    }
    if (count != 0) {
        count <<= 3;
        if (count > 0x7F) {
            count = 0x7F;
        }
    } else {
        count = 1;
    }
    D_800AD93C = count;
}

// Updates the instrument panel: the depth and speed digits, the compass strip, the pitch marker,
// the hull gauge, the animated panels, the four markers of D_800AE8D0.unkB4 and the timer.
void func_800A6778(void) {
    s32 value;
    s32 depth;
    s32 position;
    s32 speed;
    s32 heading;
    s32 angle;
    s32 health;
    s32 tick;
    s16 scrollLeft;
    s16 scrollRight;
    u8 scrollU0;
    u8 scrollU1;
    u16 frame;
    s16 left;
    s16 right;
    u8 uLeft;
    u8 uRight;
    u8 upper;
    u8 lower;
    s32 color;
    s32 flags;
    s32 i;
    s32 digitU;
    s32 tile;

    depth = D_800AE8D0.unk0.vy >> 12;
    position = depth * 11 / 100;
    value = position - 0x73;
    D_800ADBBC[0].y0 = value;
    value = position - 0x70;
    D_800ADBBC[1].y0 = value;
    D_800ADBBC[2].y0 = value;
    D_800ADBBC[3].y0 = value;
    D_800ADBBC[4].y0 = value;
    value = depth % 10;
    depth /= 10;
    value = value * 4 + 0xC8;
    D_800ADBBC[4].u0 = value;
    value = depth % 10;
    depth /= 10;
    value = value * 4 + 0xC8;
    D_800ADBBC[3].u0 = value;
    value = depth % 10;
    depth /= 10;
    value = value * 4 + 0xC8;
    D_800ADBBC[2].u0 = value;
    value = depth % 10;
    value = value * 4 + 0xC8;
    D_800ADBBC[1].u0 = value;

    value = (D_800AE8D0.unkAC << 6) / (D_800B0E5C.unk1048 * 2);
    speed = D_800AE8D0.unkAC * 200 / (D_800B0E5C.unk1048 * 2);
    value = -0x33 - value;
    D_800ADC20[0].y0 = value;
    value += 3;
    D_800ADC20[1].y0 = value;
    D_800ADC20[2].y0 = value;
    D_800ADC20[3].y0 = value;
    D_800ADC20[4].y0 = value;
    if (speed > 0) {
        D_800ADC20[1].u0 = 0xF0;
    } else if (speed < 0) {
        D_800ADC20[1].u0 = 0xF4;
        speed = -speed;
    } else {
        D_800ADC20[1].u0 = 0xF8;
    }
    value = speed % 10;
    speed /= 10;
    value = value * 4 + 0xC8;
    D_800ADC20[4].u0 = value;
    value = speed % 10;
    speed /= 10;
    value = value * 4 + 0xC8;
    D_800ADC20[3].u0 = value;
    value = speed % 10;
    value = value * 4 + 0xC8;
    D_800ADC20[2].u0 = value;

    heading = (D_800AE8D0.unk14.vy + 0xC00) & 0xFFF;
    heading /= 16;
    heading = (heading + 0xCB) & 0xFF;
    value = 0x100 - heading;
    if (value >= 0x7D) {
        D_800ADC84[0].u0 = heading;
        D_800ADC84[0].w = 0x7D;
        catPrim(D_800ADC84, D_800ADC84 + 2);
    } else {
        D_800ADC84[0].u0 = heading;
        D_800ADC84[0].w = value;
        D_800ADC84[1].x0 = value - 0x3E;
        D_800ADC84[1].w = 0x7D - value;
        D_800ADC84[1].u0 = 0;
        catPrim(D_800ADC84, D_800ADC84 + 1);
    }
    angle = D_800AE8D0.unk14.vx;
    heading = 0x66808080;
    if (angle == 0) {
        heading = 0x66C0C0A0;
    }
    speed = 0x66808080;
    if (angle == 0) {
        speed = 0x64606060;
    }
    angle /= 16;
    *(u32*)&D_800ADB6C[0].r0 = speed;
    *(u32*)&D_800ADB6C[3].r0 = heading;
    D_800ADB6C[3].y0 = -0x30 - angle;
    health = D_800AE8D0.unk10;
    if (health < 0) {
        health = 0;
    }
    value = health * 127 / 0x4000;
    if (value == 0 && health > 0) {
        value = 1;
    }
    position = value - 0x3F;
    D_800ADCC0.poly.x1 = position;
    D_800ADCC0.poly.x3 = position;
    value = health * 255 / 0x4000;
    value = (value << 8) | (0xFF - value);
    *(u32*)&D_800ADCC0.poly.r1 = value;
    *(u32*)&D_800ADCC0.poly.r3 = value;

    value = D_800AD948.tick + 1;
    frame = D_800AD948.frame;
    if (value >= 40) {
        frame++;
        value = 0;
        if (frame >= 6) {
            frame = 0;
        }
    }
    left = value + 0x52;
    right = value + 0x5A;
    D_800AD948.frame = frame;
    D_800AD948.tick = value;
    D_800ADD1C.poly.x0 = left;
    D_800ADD1C.poly.x2 = left;
    D_800ADD1C.poly.x1 = right;
    D_800ADD1C.poly.x3 = right;
    frame = D_800ADD10[frame];
    uLeft = frame + value;
    uRight = frame + (value + 8);
    upper = frame >> 8;
    lower = upper + 0x1A;
    D_800ADD1C.poly.u0 = uLeft;
    D_800ADD1C.poly.u2 = uLeft;
    D_800ADD1C.poly.u1 = uRight;
    D_800ADD1C.poly.u3 = uRight;
    D_800ADD1C.poly.v0 = upper;
    D_800ADD1C.poly.v1 = upper;
    D_800ADD1C.poly.v2 = lower;
    D_800ADD1C.poly.v3 = lower;

    color = D_800AD944 + 1;
    if (color >= 0x7C) {
        color = 0x56;
    }
    D_800AD944 = color;
    value = color;
    if (value >= 0x29) {
        value -= 0x29;
        if (value >= 0x29) {
            value -= 0x29;
            if (value >= 0x29) {
                value -= 0x29;
            }
        }
    }
    scrollLeft = value - 0x7E;
    scrollRight = value - 0x7A;
    scrollU0 = color + 0x70;
    scrollU1 = color + 0x74;
    D_800ADD8C.poly.x0 = scrollLeft;
    D_800ADD8C.poly.x2 = scrollLeft;
    D_800ADD8C.poly.x1 = scrollRight;
    D_800ADD8C.poly.x3 = scrollRight;
    D_800ADD8C.poly.u0 = scrollU0;
    D_800ADD8C.poly.u2 = scrollU0;
    D_800ADD8C.poly.u1 = scrollU1;
    D_800ADD8C.poly.u3 = scrollU1;
    value = D_800AD950 + 1;
    if (value >= 32) {
        value = 0;
    }
    D_800AD950 = value;
    value /= 8;
    value = value * 16 + 0x50;
    D_800ADDFC[1].u0 = value;
    value = D_800AD954 + 1;
    if (value >= 32) {
        value = 0;
    }
    D_800AD954 = value;
    value /= 8;
    value *= 24;
    D_800ADE24[1].v0 = value;
    value = D_800AD958 + 1;
    if (value >= 16) {
        value = 0;
    }
    D_800AD958 = value;
    value /= 4;
    value = value * 24 + 0x81;
    D_800ADE4C[1].v0 = value;

    for (i = 0; i < 4; i++) {
        tile = 0x20;
        flags = D_800AE8D0.unkB4[i];
        color = 0x66000000;
        value = flags & 0xFFFF;
        if (flags & 0x10000) {
            value = value * 255 / D_800AD934;
            tile = 0x18;
            value = (255 - value) & 0xFF;
            color = value | (value << 8) | (value << 16) | 0x66000000;
        } else if (flags & 0x20000) {
            color = 0x66FFFFFF;
            tile = 0x10;
        }
        *(u32*)&D_800ADE74[i + 4].r0 = color;
        D_800ADE74[i + 4].v0 = tile;
    }
    tick = D_800AD38C.unk1C;
    if (tick < 0) {
        tick = 0;
    }
    tick /= 60;
    value = tick / 600;
    tick -= value * 600;
    digitU = value * 8 + 0x78;
    D_800AE284[2].u0 = digitU;
    value = tick / 60;
    tick -= value * 60;
    digitU = value * 8 + 0x78;
    D_800AE284[3].u0 = digitU;
    value = tick / 10;
    digitU = value * 8 + 0x78;
    D_800AE284[4].u0 = digitU;
    tick -= value * 10;
    digitU = tick * 8 + 0x78;
    D_800AE284[5].u0 = digitU;
}

// Steps two angles and a speed in the 0x20 bytes at D_800AD95C and writes the
// speed times the two table values.
void func_800A7060(void) {
    s32 pad[1];
    s32 speed;
    s32 value;

    if (D_800AD95C.unk0 != 0) {
        if (D_800AD95C.unk18 == 0) {
            D_800AD95C.unk12 = D_800AD95C.unk4;
            D_800AD95C.unk16 = D_800AD95C.unk6;
        }
        D_800AD95C.unk0 = 0;
        D_800AD95C.unk18 = D_800AD95C.unk8;
    } else {
        D_800AD95C.unk12 = (D_800AD95C.unk12 + D_800AD95C.unk10) & 0xFFF;
        D_800AD95C.unk16 = (D_800AD95C.unk16 + D_800AD95C.unk14) & 0xFFF;
    }
    value = LIBGTE_CSTBL_rcossin_tbl[D_800AD95C.unk12 * 2];
    speed = D_800AD95C.unk18;
    D_800AD95C.unk1C = (speed * value / 4096) >> 8;
    value = LIBGTE_CSTBL_rcossin_tbl[D_800AD95C.unk16 * 2];
    D_800AD95C.unk1E = (speed * value / 4096) >> 8;
    D_800AD95C.unk18 = speed + D_800AD95C.unkC;
    if (D_800AD95C.unk18 < 0) {
        D_800AD95C.unk18 = 0;
    }
}

// Sets the volume and the pan of a second sound from the 0x20 objects, as
// func_800A7468 does from the twelve. With no object in range the sound
// takes fixed values.
void func_800A71B4(void) {
    SubmarObject* obj;
    s32 count;
    s32 volume;
    s32 pan;
    s32 i;
    s32 dist;
    s32 value;

    count = 0;
    volume = 0;
    pan = 0;
    obj = D_800F5F6C;
    for (i = 0; i < 0x20; i++) {
        if (obj->unk7C & 6) {
            if (obj >= &D_800F5F6C[0x10]) {
                D_800AE8D0.unk9C |= 0x8000;
            }
            dist = obj->unk58;
            dist = 0x100 - dist;
            if (dist >= 0) {
                count++;
                value = obj->unk60;
                if (value < -0x800 && (obj->unk7C & 2)) {
                    D_800AE8D0.unk9C |= 0x2000;
                }
                if (value < 0) {
                    value = -value;
                }
                value = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(value / 4) & 0xFFF];
                value >>= 17;
                if (obj->unk5C < 0) {
                    value = -value;
                }
                pan += value * dist;
                volume += dist * dist;
            }
        }
        obj++;
    }
    if (count != 0) {
        pan /= 256;
        volume /= 256;
        pan /= count;
        volume /= count;
        pan /= 32;
        volume /= 2;
        if (pan < -0x40) {
            pan = -0x40;
        }
        if (pan > 0x3F) {
            pan = 0x3F;
        }
        if (volume > 0x7F) {
            volume = 0x7F;
        }
        if (volume == 0) {
            volume = 1;
        }
        pan += 0x40;
        g_AkaoCmd.opcode = 0xA6;
        g_AkaoCmd.params[0] = 4;
        g_AkaoCmd.params[1] = volume;
        AkaoExec();
        g_AkaoCmd.opcode = 0xAE;
        g_AkaoCmd.params[0] = 4;
        g_AkaoCmd.params[1] = pan;
    } else {
        g_AkaoCmd.opcode = 0xA6;
        g_AkaoCmd.params[0] = 8;
        g_AkaoCmd.params[1] = 1;
        AkaoExec();
        g_AkaoCmd.opcode = 0xAE;
        g_AkaoCmd.params[0] = 2;
        g_AkaoCmd.params[1] = 0x40;
    }
    AkaoExec();
}

// Sets the volume and the pan of a sound from the twelve objects: each one
// in range adds its distance and the side it is on. It also sets flags in
// D_800AE8D0.unk9C.
void func_800A7468(void) {
    Unk800B08EC* obj;
    s32 count;
    s32 volume;
    s32 pan;
    s32 dist;
    s32 value;

    count = 0;
    volume = 0;
    pan = 0;
    obj = D_800B08EC;
    do {
        if (obj->unk34 & 3) {
            if (obj->unk38 & 0xF00) {
                D_800AE8D0.unk9C |= 0x4000;
            }
            dist = obj->unk40;
            dist = 0x100 - dist;
            if (dist >= 0) {
                count++;
                value = obj->unk44;
                if (value < -0x800 && (obj->unk34 & 8)) {
                    D_800AE8D0.unk9C |= 0x1000;
                }
                if (value < 0) {
                    value = -value;
                }
                value = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(value / 4) & 0xFFF];
                value >>= 17;
                if (obj->unk48 < 0) {
                    value = -value;
                }
                pan += value * dist;
                volume += dist * dist;
            }
        }
        obj++;
    } while (obj < &D_800B08EC[12]);
    if (count != 0) {
        pan /= 256;
        volume /= 256;
        pan /= count;
        volume /= count;
        pan /= 32;
        volume /= 2;
        if (pan < -0x40) {
            pan = -0x40;
        }
        if (pan > 0x3F) {
            pan = 0x3F;
        }
    }
    pan += 0x40;
    volume += 0x18;
    if (volume > 0x7F) {
        volume = 0x7F;
    }
    g_AkaoCmd.opcode = 0xA5;
    g_AkaoCmd.params[0] = 4;
    g_AkaoCmd.params[1] = volume;
    AkaoExec();
    g_AkaoCmd.opcode = 0xAD;
    g_AkaoCmd.params[0] = 4;
    g_AkaoCmd.params[1] = pan;
    AkaoExec();
}

extern s32 D_800AE684[19];
extern s16 D_800AE6F0[];
extern s16 D_800AE734[];
extern s16 D_800AE778[];
extern s16 D_800AE7BC[];
void func_800A7D60(s32 arg0);
void func_800A7FC4(void);
void func_800AB118(void);

// The controls, once per frame: speed, depth, heading, tilt and the view.
// D_800AE6F0, D_800AE734, D_800AE778 and D_800AE7BC take a tilt from -16 to 16.
// Retail reads and writes unk6C through a register that holds the address of
// the whole object. A plain member access gives the member's own address, so
// those two accesses go through a pointer.
void func_800A76C8(void) {
    u16 buttons;
    s32 speed;
    s32 flags;
    s32 height;
    s16 pitch;
    s16 yaw;
    s16 viewPitch;
    s16 viewYaw;
    s16 roll;
    s16 tiltX;
    s16 tiltY;
    s16 tiltZ;
    s32 view;

    buttons = D_800AD458[0].repeat;
    speed = D_800AE8D0.unkA8;
    if (buttons & 0x10) {
        speed++;
    }
    if (buttons & 0x40) {
        speed--;
    }
    if (speed > 17) {
        speed = 17;
    }
    if (speed < 1) {
        speed = 1;
    }
    D_800AE8D0.unkA8 = speed;
    D_800AE8D0.unkAC = D_800AE684[speed];
    if (buttons & 0x80) {
        func_800AB118();
    }
    buttons = D_800AD458[0].held;
    speed = D_800AE8D0.unkA8;
    if ((buttons & 0x10) && speed == 17) {
        speed = 18;
    }
    if ((buttons & 0x40) && speed == 1) {
        speed = 0;
    }
    D_800AE8D0.unkA8 = speed;
    D_800AE8D0.unkAC = D_800AE684[speed];
    if (buttons & 0x2000) {
        D_800AE8D0.unkA4 = 1;
    } else if (buttons & 0x8000) {
        D_800AE8D0.unkA4 = 2;
    } else {
        flags = D_800AE8D0.unk9C;
        if (flags & 1) {
            if (D_800AE8D0.unkA0 == 0) {
                D_800AE8D0.unkA0 = 1;
                if ((flags & 12) == 4) {
                    buttons |= 0x2000;
                    D_800AE8D0.unkA4 = 1;
                } else if ((flags & 12) == 8) {
                    buttons |= 0x8000;
                    D_800AE8D0.unkA4 = 2;
                } else {
                    if (D_800AE8D0.unkA4 == 1) {
                        buttons |= 0x2000;
                    } else if (D_800AE8D0.unkA4 == 2) {
                        buttons |= 0x8000;
                    }
                }
            } else {
                if (D_800AE8D0.unkA4 == 1) {
                    buttons |= 0x2000;
                } else if (D_800AE8D0.unkA4 == 2) {
                    buttons |= 0x8000;
                }
            }
        } else {
            D_800AE8D0.unkA0 = 0;
        }
    }
    height = D_800AE8D0.unk0.vy;
    if (buttons & 4) {
        height -= 0x1000;
    }
    if (buttons & 1) {
        height += 0x1000;
    }
    if (height < D_800B0E5C.unk1008) {
        height = D_800B0E5C.unk1008;
    }
    if (height > 0x400000) {
        height = 0x400000;
    }
    if (height < ((u16)D_800B5F4C[D_800AE8D0.unk90].unkE << 12)) {
        D_800AE8D0.unk0.vy = height;
    }
    pitch = D_800AE8D0.unk14.vx;
    yaw = D_800AE8D0.unk14.vy;
    if (buttons & 0x1000) {
        pitch -= 16;
    }
    if (buttons & 0x4000) {
        pitch += 16;
    }
    if (buttons & 0x2000) {
        yaw += 32;
    }
    if (buttons & 0x8000) {
        yaw -= 32;
    }
    if (pitch > 0x200) {
        pitch = 0x200;
    }
    if (pitch < -0x200) {
        pitch = -0x200;
    }
    if (yaw > 0x800) {
        yaw -= 0x1000;
    }
    if (yaw < -0x800) {
        yaw += 0x1000;
    }
    D_800AE8D0.unk14.vx = pitch;
    D_800AE8D0.unk14.vy = yaw;
    viewPitch = D_800AE8D0.unk4C;
    viewYaw = D_800AE8D0.unk4E;
    if (buttons & 0x1000) {
        viewPitch -= 16;
    }
    if (buttons & 0x4000) {
        viewPitch += 16;
    }
    if (buttons & 0x2000) {
        viewYaw += 32;
    }
    if (buttons & 0x8000) {
        viewYaw -= 32;
    }
    if (viewPitch > 0x200) {
        viewPitch = 0x200;
    }
    if (viewPitch < -0x200) {
        viewPitch = -0x200;
    }
    if (viewYaw > 0x800) {
        viewYaw -= 0x1000;
    }
    if (viewYaw < -0x800) {
        viewYaw += 0x1000;
    }
    D_800AE8D0.unk4C = viewPitch;
    D_800AE8D0.unk4E = viewYaw;
    roll = D_800AE8D0.unk5C.vy;
    if (buttons & 0x2000) {
        roll += 32;
    }
    if (buttons & 0x8000) {
        roll -= 32;
    }
    if (roll > 0x800) {
        roll -= 0x1000;
    }
    if (roll < -0x800) {
        roll += 0x1000;
    }
    D_800AE8D0.unk5C.vy = roll;
    tiltX = D_800AE8D0.unk34.vx;
    tiltY = D_800AE8D0.unk34.vy;
    tiltZ = D_800AE8D0.unk34.vz;
    if (D_800AE8D0.unk94 == 0 || D_800AE8D0.unkA8 == 9) {
        buttons &= 0xFFF;
    }
    if (buttons & 0x1000) {
        tiltX++;
    } else if (buttons & 0x4000) {
        tiltX--;
    } else {
        if (tiltX > 0) {
            tiltX--;
        }
        if (tiltX < 0) {
            tiltX++;
        }
    }
    if (buttons & 0x2000) {
        tiltY--;
        tiltZ++;
    } else if (buttons & 0x8000) {
        tiltY++;
        tiltZ--;
    } else {
        if (tiltY > 0) {
            tiltY--;
        }
        if (tiltY < 0) {
            tiltY++;
        }
        if (tiltZ > 0) {
            tiltZ--;
        }
        if (tiltZ < 0) {
            tiltZ++;
        }
    }
    if (tiltX < -16) {
        tiltX = -16;
    }
    if (tiltY < -16) {
        tiltY = -16;
    }
    if (tiltZ < -16) {
        tiltZ = -16;
    }
    if (tiltX > 16) {
        tiltX = 16;
    }
    if (tiltY > 16) {
        tiltY = 16;
    }
    if (tiltZ > 16) {
        tiltZ = 16;
    }
    view = ((SubmarState*)(void*)&D_800AE8D0)->unk6C;
    D_800AE8D0.unk34.vx = tiltX;
    D_800AE8D0.unk34.vy = tiltY;
    D_800AE8D0.unk34.vz = tiltZ;
    D_800AE8D0.unk3C.vx = D_800AE6F0[tiltX];
    D_800AE8D0.unk3C.vy = D_800AE734[tiltY];
    D_800AE8D0.unk3C.vz = D_800AE778[tiltZ];
    D_800AE8D0.unk14.vz = D_800AE7BC[tiltZ];
    buttons = D_800AD458[0].pressed;
    if (buttons & 2) {
        view++;
        if (view >= 4) {
            view = 0;
        }
        func_800A7D60(view);
        D_801BA30C.unk38 = 1;
        ((SubmarState*)(void*)&D_800AE8D0)->unk6C = view;
    } else if (buttons & 8) {
        D_800AE8D0.unk70 ^= 1;
        if (D_800AE8D0.unk70 == 1) {
            view = 4;
        }
        func_800A7D60(view);
        D_801BA30C.unk38 = 1;
    }
    if (D_801BA30C.unk38 != 0) {
        func_800A7FC4();
    }
}

// Sets up the moves of D_801BA30C from where things stand now to entry `arg0`
// of D_800AE7E0. Each angle takes the short way round. The x angle starts one
// step of D_800AE8D0.unk4C off when the entry flips D_800AE8D0.unk98.
void func_800A7D60(s32 arg0) {
    s32 value;
    s32 target;
    s32 delta;

    value = D_800AE8D0.unk44.vx;
    if (D_800AE8D0.unk98 == 0) {
        if (D_800AE7E0[arg0].unk14 != 0) {
            value += D_800AE8D0.unk4C;
        }
    } else if (D_800AE7E0[arg0].unk14 == 0) {
        value -= D_800AE8D0.unk4C;
    }
    D_801BA30C.from.vx = value;
    target = D_800AE7E0[arg0].to.vx;
    D_801BA30C.to.vx = target;
    delta = ((target + 0x1000) & 0xFFF) - ((value + 0x1000) & 0xFFF);
    if (delta > 0x800) {
        delta -= 0x1000;
    }
    if (delta < -0x800) {
        delta += 0x1000;
    }
    D_801BA30C.unk10 = delta;
    value = D_800AE8D0.unk44.vy;
    D_801BA30C.from.vy = value;
    target = D_800AE7E0[arg0].to.vy;
    D_801BA30C.to.vy = target;
    delta = ((target + 0x1000) & 0xFFF) - ((value + 0x1000) & 0xFFF);
    if (delta > 0x800) {
        delta -= 0x1000;
    }
    if (delta < -0x800) {
        delta += 0x1000;
    }
    D_801BA30C.unk12 = delta;
    value = D_800AE8D0.unk44.vz;
    D_801BA30C.from.vz = value;
    target = D_800AE7E0[arg0].to.vz;
    D_801BA30C.to.vz = target;
    delta = ((target + 0x1000) & 0xFFF) - ((value + 0x1000) & 0xFFF);
    if (delta > 0x800) {
        delta -= 0x1000;
    }
    if (delta < -0x800) {
        delta += 0x1000;
    }
    D_801BA30C.unk14 = delta;
    value = D_800AE8D0.unk74;
    D_801BA30C.unk18 = value;
    target = D_800AE7E0[arg0].unk8;
    D_801BA30C.unk1C = target;
    D_801BA30C.unk20 = target - value;
    value = *(s32*)D_800AD40C;
    D_801BA30C.unk24 = value;
    target = D_800AE7E0[arg0].unkC;
    D_801BA30C.unk28 = target;
    D_801BA30C.unk2C = target - value;
    D_801BA30C.unk30 = 0;
    D_801BA30C.unk34 = 0x100;
    D_800AE8D0.unk94 = D_800AE7E0[arg0].unk10;
    D_800AE8D0.unk98 = D_800AE7E0[arg0].unk14;
    D_800AEA00 = D_800AE7E0[arg0].unk18;
    D_800AEA04 = D_800AE7E0[arg0].unk1C;
    D_800AEA10 = D_800AE7E0[arg0].unk20;
    D_800AEA14 = D_800AE7E0[arg0].unk24;
    D_800AEA18 = D_800AE7E0[arg0].unk28;
}

// One step of the moves that func_800A7D60 set up: every value goes from its start by
// unk30 / 0x1000 of its distance. At 0x1000 the values take the targets and the move ends.
void func_800A7FC4(void) {
    s32 x;
    s32 y;
    s32 z;
    s32 step;

    step = D_801BA30C.unk30;
    if (step < 0x1000) {
        gte_lddp(step);
        gte_ldsv(&D_801BA30C.unk10);
        gte_gpf12();
        gte_stIR1(x);
        gte_stIR2(y);
        gte_stIR3(z);
        gte_ldIR1(D_801BA30C.unk20);
        gte_ldIR2(D_801BA30C.unk2C);
        gte_gpf12();
        D_800AE8D0.unk44.vx = D_801BA30C.from.vx + x;
        D_800AE8D0.unk44.vy = D_801BA30C.from.vy + y;
        D_800AE8D0.unk44.vz = D_801BA30C.from.vz + z;
        gte_stIR1(x);
        gte_stIR2(y);
        D_800AE8D0.unk74 = D_801BA30C.unk18 + x;
        *(s32*)D_800AD40C = D_801BA30C.unk24 + y;
        D_801BA30C.unk30 = step + D_801BA30C.unk34;
    } else {
        D_801BA30C.unk30 = 0;
        D_801BA30C.unk38 = 0;
        D_800AE8D0.unk44.vx = D_801BA30C.to.vx;
        D_800AE8D0.unk44.vy = D_801BA30C.to.vy;
        D_800AE8D0.unk44.vz = D_801BA30C.to.vz;
        D_800AE8D0.unk74 = D_801BA30C.unk1C;
        *(s32*)D_800AD40C = D_801BA30C.unk28;
    }
}

// x, c and s live in the fixed GTE work registers $12 to $14
void func_800A8124(SVECTOR* angle, u8* out) {
    GTE_WORK_LOCAL(s32, x, 12);
    GTE_WORK_LOCAL(u32, c, 13);
    GTE_WORK_LOCAL(u32, s, 14);

    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vx + 0x1000) & 0xFFF];
    c = (u32)x >> 16;
    s = x & 0xFFFF;
    x = 0x1000;
    gte_ldR11R12(x);
    gte_ldctl0(1);
    x = (-s << 16) | c;
    gte_ldR22R23(x);
    x = s << 16;
    gte_ldR31R32(x);
    gte_ldR33(c);
    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vz + 0x1000) & 0xFFF];
    c = (u32)x >> 16;
    s = x & 0xFFFF;
    x = c | (s << 16);
    gte_ldVXY0(x);
    gte_lddat0(1);
    gte_rtv0();
    s = -s;
    c <<= 16;
    x = c | (s & 0xFFFF);
    gte_ldVXY1(x);
    gte_lddat0(3);
    x = 0x1000;
    gte_lddat0(4);
    gte_ldVZ2(x);
    gte_stIR_cmd_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vy + 0x1000) & 0xFFF];
    c = (u32)x >> 16;
    s = x & 0xFFFF;
    gte_ldR11R12(c);
    gte_ldR13R21(s);
    x = 0x1000;
    gte_ldR22R23(x);
    s = -s & 0xFFFF;
    gte_ldR31R32(s);
    gte_ldR33(c);
    gte_rtv0();
    gte_stIR_cmd_sh(0x4A48E012, out, 0, 2, 4);
    gte_stIR_cmd_sh(0x4A496012, out, 8, 10, 12);
    gte_stIR_sh(out, 16, 18, 20);
}

extern SVECTOR D_800AD470;
extern SVECTOR D_800AD478;

void func_800A832C(void) {
    u16 zero = 0;
    u32 pitch;
    s32 sinX;
    s16 cosX, sinY, cosY;
    s32 forwardX, forwardZ;
    s32 x, y, z, floor, ceiling, column, row, angle, distance;
    s32 dx, dy, dz, flags;
    s32 px, py, pz;
    s32 i, pitchX, offset;
    s32 state, remaining, entry;
    SubmarCell* cell;
    func_800A8124(&D_800AE8D0.unk14, &D_800AE8D0.unk1C);
    pitch = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(D_800AE8D0.unk5C.vx + 0x1000) & 0xFFF];
    sinX = pitch & 0xFFFF;
    cosX = pitch >> 16;
    pitch = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(D_800AE8D0.unk5C.vy + 0x1000) & 0xFFF];
    sinY = pitch;
    cosY = (s32)pitch >> 16;
    forwardX = cosX * sinY;
    x = D_800AE8D0.unk2C.vx;
    x = ((x * D_800AE8D0.unkAC) >> 12) + D_800AE8D0.unk0.vx;
    y = D_800AE8D0.unk2C.vy;
    y = ((y * D_800AE8D0.unkAC) >> 12) + D_800AE8D0.unk0.vy;
    z = D_800AE8D0.unk2C.vz;
    z = ((z * D_800AE8D0.unkAC) >> 12) + D_800AE8D0.unk0.vz;
    D_800AE8D0.unk64.vy = -sinX;
    D_800AE8D0.unk9C = 0;
    forwardZ = cosX * cosY;
    D_800AE8D0.unk64.vx = forwardX >> 12;
    D_800AE8D0.unk64.vz = forwardZ >> 12;
    floor = (u16)D_800B5F4C[((0x800 - (z >> 12)) / 64) * 64 + ((x >> 12) + 0x800) / 64].unkE << 12;
    ceiling = D_800B0E5C.unk1008;
    if ((u32)(x + 0x800000) > 0x1000000 || (u32)(z + 0x800000) > 0x1000000) {
        D_800AE8D0.unk9C |= 0x200;
    } else if (y >= floor) {
        if (D_800AE8D0.unk14.vx < 0) {
            if (D_800AE8D0.unk14.vx < -15) {
                D_800AE8D0.unk14.vx += 16;
                D_800AE8D0.unk4C += 16;
            } else {
                D_800AE8D0.unk14.vx = 0;
                D_800AE8D0.unk4C = 0;
            }
        }
        D_800AE8D0.unk9C |= 0x200;
    } else if (y < ceiling) {
        if (D_800AE8D0.unk14.vx > 0) {
            if (D_800AE8D0.unk14.vx >= 16) {
                D_800AE8D0.unk14.vx -= 16;
                D_800AE8D0.unk4C -= 16;
            } else {
                D_800AE8D0.unk14.vx = 0;
                D_800AE8D0.unk4C = 0;
            }
        }
        D_800AE8D0.unk0.vx = x;
        D_800AE8D0.unk0.vy = ceiling;
        D_800AE8D0.unk0.vz = z;
    } else {
        D_800AE8D0.unk0.vx = x;
        D_800AE8D0.unk0.vy = y;
        D_800AE8D0.unk0.vz = z;
    }
    // Two do { } while (0) wrappers: their loop notes order the copy
    // stores before the IR loads and keep the IR loads shared with the copy.
    do {
        D_800AD470.vx = D_800AE8D0.unk0.vx >> 12;
        D_800AD470.vz = D_800AE8D0.unk0.vz >> 12;
        D_800AD470.vy = D_800AE8D0.unk0.vy >> 12;
        D_800AD478.vy = D_800AE8D0.unk64.vy;
        D_800AD478.vz = D_800AE8D0.unk64.vz;
        D_800AD478.vx = D_800AE8D0.unk64.vx;
        do {
            dx = D_800AE8D0.unk64.vx;
            dy = D_800AE8D0.unk64.vy;
            dz = D_800AE8D0.unk64.vz;
            gte_ldIR1(dx);
            gte_ldIR2(dy);
            gte_ldIR3(dz);
            dz = 0;
            dx = 0;
            distance = 0x410000 - D_800AE8D0.unk0.vy;
            dy = distance >> 12;
            pitchX = D_800AE8D0.unk5C.vx;
        } while (0);
        angle = -pitchX % 0x1000;
    } while (0);
    if (angle > 0 && angle < 0x400) {
        angle = LIBGTE_CSTBL_rcossin_tbl[((angle + 0x1000) & 0xFFF) * 2];
        if (angle != 0) {
            angle = distance / angle;
            if (angle < 0x7FFF) {
                gte_lddp(angle);
                gte_gpf12_nop();
                gte_readflg(angle);
                // Constant-zero FLAG branch shown by the target.
                if (!((u32)angle < zero)) {
                    gte_stMAC1(dx);
                    gte_stMAC2(dy);
                    gte_stMAC3(dz);
                }
            }
        }
    }
    px = D_800AE8D0.unk0.vx >> 12;
    py = D_800AE8D0.unk0.vy >> 12;
    pz = D_800AE8D0.unk0.vz >> 12;
    dx += px;
    dy += py;
    dz += pz;
    D_800AE8D0.unk88.vx = dx;
    D_800AE8D0.unk88.vy = dy;
    D_800AE8D0.unk88.vz = dz;
    column = px;
    column = (column + 0x800) / 64;
    if (column < 0) {
        column = 0;
    }
    if (column >= 64) {
        column = 63;
    }
    row = (0x800 - pz) / 64;
    if (row < 0) {
        row = 0;
    }
    if (row >= 64) {
        row = 63;
    }
    D_800AE8D0.unk90 = row * 64 + column;
    offset = D_800AE8D0.unk90 * sizeof(SubmarCell);
    cell = (SubmarCell*)((u8*)D_800B5F4C + offset);
    flags = cell->flags;
    if (flags & 0x2000) {
        if (!(flags & 0x8000)) {
            if ((u32)(py - (u16)cell->unkC + 63) < 63) {
                cell->flags = flags | 0x8080;
                g_AkaoCmd.opcode = 0x2B;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 0x229;
                D_800AE8D0.unk10 -= 0x800;
                D_800AD95C.unk18 += D_800AD95C.unk8 * 6;
                AkaoExec();
            }
        }
    }
    for (i = 0; i < 4; i++) {
        entry = D_800AE8D0.unkB4[i];
        state = ((u32)entry >> 16) << 16;
        switch (state) {
        default:
            break;
        case 0:
            entry = D_800AD934 | 0x10000;
            break;
        case 0x10000:
            remaining = (entry & 0xFFFF) - 1;
            if (remaining <= 0) {
                entry = 0x20000;
            } else {
                entry = (remaining & 0xFFFF) | state;
            }
            break;
        }
        D_800AE8D0.unkB4[i] = entry;
    }
}

// A point near the submarine that func_800A8944 tests against the sea-floor grid.
typedef struct {
    /* 0x00 */ VECTOR offset; // from the submarine
    /* 0x10 */ s32 height;
    /* 0x14 */ s32 cell;  // a cell of the grid, as row * 64 + column
    /* 0x18 */ s32 flags; // what a hit adds to D_800AE8D0.unk9C
    /* 0x1C */ s32 unk1C;
} SubmarProbe; // size 0x20

// The scratchpad while func_800A8944 runs.
typedef struct {
    /* 0x00 */ VECTOR pos;
    /* 0x10 */ SVECTOR forward;
    /* 0x18 */ SVECTOR right;
    /* 0x20 */ SVECTOR up;
    /* 0x28 */ s32 step;
    /* 0x2C */ s32 flags;
    /* 0x30 */ SubmarProbe probes[18];
} SubmarCollisionWork;
#define COLLISION_WORK ((SubmarCollisionWork*)0x1F800000)

// Tests 18 points around the submarine against the sea-floor grid and adds the flags of the
// points that hit to D_800AE8D0.unk9C. The last six depend on the speed D_800AE8D0.unkAC.
void func_800A8944(void) {
    s32 x, y, z;
    s32 rx, ry, rz;
    s32 backX, backY, backZ, lowerY;
    s32 nx, ny, nz;
    s32 plusX, plusY, plusZ;
    s32 minusX, minusY, minusZ;
    s32 col, row;
    s32 sampleX, sampleZ;
    SubmarCollisionWork* work = COLLISION_WORK;
    SubmarProbe* probe;
    SubmarCell* cell;
    s32 flags;
    s32 height;
    s32 value;
    s32 next;
    s32 step;
    s32 limit;
    s32* forward;
    s32* right;
    s32* up;
    s32 limitZ;

    value = D_800AE8D0.unk0.vx;
    next = D_800AE8D0.unk0.vy;
    work->pos.vx = value;
    value = D_800AE8D0.unk0.vz;
    work->pos.vy = next;
    next = ((s32*)&D_800AE8D0.unk1C)[1];
    work->pos.vz = value;
    value = ((s32*)&D_800AE8D0.unk1C)[0];
    forward = (s32*)&work->forward;
    forward[1] = next;
    next = ((s32*)&D_800AE8D0.unk24)[1];
    forward[0] = value;
    value = ((s32*)&D_800AE8D0.unk24)[0];
    right = (s32*)&work->right;
    right[1] = next;
    next = ((s32*)&D_800AE8D0.unk2C)[1];
    rz = work->right.vz;
    right[0] = value;
    value = ((s32*)&D_800AE8D0.unk2C)[0];
    rx = work->right.vx;
    ry = work->right.vy;
    up = (s32*)&work->up;
    up[1] = next;
    work->flags = 0;
    work->step = D_800AE8D0.unkAC;
    z = work->up.vz;
    up[0] = value;
    work->probes[0].offset.vz = z + rz;
    nz = -z;
    work->probes[1].offset.vz = z - rz;
    x = work->up.vx;
    y = work->up.vy;
    work->probes[0].offset.vx = x + rx;
    work->probes[0].offset.vy = y + ry;
    work->probes[1].offset.vx = x - rx;
    nx = -x;
    work->probes[1].offset.vy = y - ry;
    ny = -y;
    work->probes[2].offset.vx = nx - rx;
    backX = nx + rx;
    lowerY = ny - ry;
    backY = ny + ry;
    work->probes[2].offset.vz = nz - rz;
    backZ = nz + rz;
    rx = work->forward.vx;
    ry = work->forward.vy;
    rz = work->forward.vz;
    work->probes[5].offset.vx = x * 2;
    work->probes[5].offset.vy = y * 2;
    work->probes[5].offset.vz = z * 2;
    work->probes[7].offset.vx = nx * 2;
    work->probes[7].offset.vy = ny * 2;
    work->probes[2].offset.vy = lowerY;
    work->probes[3].offset.vx = backX;
    work->probes[3].offset.vy = backY;
    work->probes[3].offset.vz = backZ;
    work->probes[4].offset.vx = x;
    work->probes[4].offset.vy = y;
    work->probes[4].offset.vz = z;
    work->probes[6].offset.vx = nx;
    work->probes[6].offset.vy = ny;
    work->probes[6].offset.vz = nz;
    work->probes[7].offset.vz = nz * 2;
    plusX = x + rx;
    plusY = y + ry;
    plusZ = z + rz;
    minusX = x - rx;
    minusY = y - ry;
    minusZ = z - rz;
    work->probes[8].offset.vx = plusX;
    work->probes[8].offset.vy = plusY;
    work->probes[8].offset.vz = plusZ;
    work->probes[9].offset.vx = minusX;
    work->probes[9].offset.vy = minusY;
    work->probes[9].offset.vz = minusZ;
    work->probes[10].offset.vx = nx + rx;
    work->probes[10].offset.vy = ny + ry;
    work->probes[10].offset.vz = nz + rz;
    work->probes[11].offset.vx = nx - rx;
    work->probes[11].offset.vy = ny - ry;
    work->probes[11].offset.vz = nz - rz;
    if (D_800AE8D0.unkAC >= 0) {
        work->probes[12].offset.vx = x << 5;
        work->probes[12].offset.vy = y << 5;
        work->probes[12].offset.vz = z << 5;
        work->probes[13].offset.vx = plusX << 5;
        work->probes[13].offset.vy = plusY << 5;
        work->probes[13].offset.vz = plusZ << 5;
        work->probes[14].offset.vx = minusX << 5;
        work->probes[14].offset.vy = minusY << 5;
        work->probes[14].offset.vz = minusZ << 5;
    } else {
        work->probes[12].offset.vx = -(x << 5);
        work->probes[12].offset.vy = -(y << 5);
        work->probes[12].offset.vz = -(z << 5);
        work->probes[13].offset.vx = -(plusX << 5);
        work->probes[13].offset.vy = -(plusY << 5);
        work->probes[13].offset.vz = -(plusZ << 5);
        work->probes[14].offset.vx = -(minusX << 5);
        work->probes[14].offset.vy = -(minusY << 5);
        work->probes[14].offset.vz = -(minusZ << 5);
    }
    work->probes[3].flags = 0x400;
    work->probes[2].flags = 0x400;
    work->probes[1].flags = 0x400;
    work->probes[0].flags = 0x400;
    work->probes[11].flags = 0x500;
    work->probes[10].flags = 0x500;
    work->probes[9].flags = 0x500;
    work->probes[8].flags = 0x500;
    work->probes[7].flags = 0x500;
    work->probes[6].flags = 0x500;
    work->probes[5].flags = 0x500;
    work->probes[4].flags = 0x500;
    work->probes[12].flags = 1;
    work->probes[15].flags = 1;
    work->probes[13].flags = 8;
    work->probes[16].flags = 8;
    work->probes[14].flags = 4;
    work->probes[17].flags = 4;
    step = D_800AE8D0.unkAC;
    work->probes[15].offset.vx = (x * step) >> 12;
    work->probes[15].offset.vy = (y * step) >> 12;
    work->probes[15].offset.vz = (z * step) >> 12;
    work->probes[16].offset.vx = ((x + rx) * step) >> 12;
    work->probes[16].offset.vy = ((y + ry) * step) >> 12;
    work->probes[16].offset.vz = ((z + rz) * step) >> 12;
    work->probes[17].offset.vx = ((x - rx) * step) >> 12;
    work->probes[17].offset.vy = ((y - ry) * step) >> 12;
    work->probes[17].offset.vz = ((z - rz) * step) >> 12;
    probe = &work->probes[0];
    do {
        sampleX = ((probe->offset.vx << 6) + work->pos.vx) >> 12;
        sampleZ = ((probe->offset.vz << 6) + work->pos.vz) >> 12;
        sampleX = (sampleX + 0x800) / 64;
        sampleX = sampleX < 0 ? 0 : sampleX;
        limit = 63;
        if (sampleX < 64) {
            limit = sampleX;
        }
        sampleX = limit;
        sampleZ = (0x800 - sampleZ) / 64;
        sampleZ = sampleZ < 0 ? 0 : sampleZ;
        limitZ = 63;
        if (sampleZ < 64) {
            limitZ = sampleZ;
        }
        sampleZ = limitZ;
        probe->cell = (sampleZ << 6) + sampleX;
        probe->height = ((probe->offset.vy << 6) + work->pos.vy) >> 12;
        probe++;
    } while (probe <= &work->probes[11]);
    probe = &work->probes[0];
    do {
        cell = &D_800B5F4C[probe->cell];
        flags = cell->flags;
        if (flags & 0x2000) {
            if (flags & 0x1000) {
                if (!(flags & 0x8000)) {
                    if ((u32)(probe->height - (u16)cell->unkC + 63) < 63) {
                        work->flags |= probe->flags & 0x400;
                    }
                }
            }
        }
        if ((u16)D_800B5F4C[probe->cell].unkE < probe->height) {
            work->flags |= probe->flags & 0x100;
        }
        probe++;
    } while (probe <= &work->probes[11]);
    probe = &work->probes[12];
    do {
        col = (probe->offset.vx + work->pos.vx) >> 12;
        row = (probe->offset.vz + work->pos.vz) >> 12;
        col = (col + 0x800) / 64;
        if (col < 0) {
            col = 0;
            work->flags |= probe->flags;
        }
        if (col > 63) {
            col = 63;
            work->flags |= probe->flags;
        }
        row = (0x800 - row) / 64;
        if (row < 0) {
            row = 0;
            work->flags |= probe->flags;
        }
        if (row > 63) {
            row = 63;
            work->flags |= probe->flags;
        }
        probe->cell = (row << 6) + col;
        probe->height = (probe->offset.vy + work->pos.vy) >> 12;
        height = (u16)D_800B5F4C[probe->cell].unkE;
        if (height < probe->height && height < (work->pos.vy >> 12)) {
            work->flags |= probe->flags;
        }
        probe++;
    } while (probe <= &work->probes[17]);
    D_800AE8D0.unk9C |= work->flags;
}

extern LINE_F3 D_801C5100[2][32];

// Draws the vertical line from the grid height of the player's cell down to the player.
void func_800A9130(void) {
    u_long* ot;
    LINE_F3* prim;
    s32 y;
    s32 x;
    s32 height;
    s32 step;
    s32 z0;
    s32 z1;
    s32 flag;
    u32 color;
    u32 z;

    z = (u32)D_800AE8D0.unk0.vz >> 12;
    prim = D_801C5100[D_800AD3B8];
    ot = D_801B730C[D_800AD3B8];
    gte_ldVZ0(z);
    gte_ldVZ1(z);
    gte_ldVZ2(z);
    height = (u16)D_800B5F4C[D_800AE8D0.unk90].height;
    y = D_800AE8D0.unk0.vy >> 12;
    step = height % 64;
    if (height - step < y) {
        step = height - y;
    }
    x = D_800AE8D0.unk0.vx >> 12;
    if (y < height) {
        do {
            gte_ldVXY0((height << 16) | (x & 0xFFFF));
            height -= step;
            step = height - y;
            if (step > 0x40) {
                step = 0x40;
            }
            if (y >= height) {
                height = y;
            }
            gte_ldVXY1((height << 16) | (x & 0xFFFF));
            gte_ldVXY2((height << 16) | (x & 0xFFFF));
            gte_rtpt();
            if (height != y) {
                color = (((height / 4) << 8) & 0xFF00) | 0x4A000000;
                *(u32*)&prim->r0 = color;
                color = 0x55555555;
                prim->pad = color;
                gte_readflg(flag);
                if (flag >= 0) {
                    gte_stsxy0_line(prim);
                    gte_readSXY1(z0);
                    *(u32*)&prim->x1 = z0;
                    z0 = (((u32)z0 >> 16) << 16) | (((s16)z0 + 2) & 0xFFFF);
                    *(u32*)&prim->x2 = z0;
                    gte_stSZ1(z0);
                    gte_readSZ2(z1);
                    if (z0 < z1) {
                        z1 = z0;
                    }
                    z1 >>= 2;
                    if (z1 >= 0x600) {
                        break;
                    }
#ifdef PLATFORM_PSYZ
                    SUBMAR_ADD_PRIM(OT_ENTRY(ot, z1), prim, 5);
#else
                    *(u32*)prim = ((*(u_long*)((u8*)ot + (z1 << 2)) << 8) >> 8) | 0x05000000;
                    *(u_long*)((u8*)ot + (z1 << 2)) = ((u32)prim << 8) >> 8;
#endif
                    prim++;
                }
            } else {
                *(u32*)&prim->r0 = (((height / 4) << 8) & 0xFF00) | 0x42000000;
                gte_readflg(flag);
                if (flag >= 0) {
                    gte_stsxy01_line(prim);
                    gte_stSZ1(z0);
                    gte_readSZ2(z1);
                    if (z0 < z1) {
                        z1 = z0;
                    }
                    z1 >>= 2;
                    if (z1 >= 0x600) {
                        break;
                    }
#ifdef PLATFORM_PSYZ
                    SUBMAR_ADD_PRIM(OT_ENTRY(ot, z1), prim, 3);
#else
                    *(u32*)prim = ((*(u_long*)((u8*)ot + (z1 << 2)) << 8) >> 8) | 0x03000000;
                    *(u_long*)((u8*)ot + (z1 << 2)) = ((u32)prim << 8) >> 8;
#endif
                    prim = (LINE_F3*)((LINE_F2*)prim + 1);
                }
            }
        } while (y < height);
    }
}

// Puts the player at the start of the level, sets the view from entry
// src->unk20 of D_800AE7E0 with a move into it, and scales the nineteen values
// of D_800AE684.
void func_800A93B4(Unk800B1EB0* src) {
    Unk800AE7E0* view;
    s32 x;
    s32 z;
    s32 column;
    s32 row;
    s32 half;
    s32 distance;
    s32 projection;
    s32 value;
    s32 target;
    s32 scale;
    s32 i;

    x = src->unk0 << 18;
    D_800AE8D0.unk0.vx = x;
    D_800AE8D0.unk0.vy = src->unk4 << 18;
    z = src->unk8 << 18;
    D_800AE8D0.unk0.vz = z;
    D_800AE8D0.unk10 = src->unk10;
    D_800AE8D0.unk4C = D_800AE8D0.unk14.vx = src->unk14;
    D_800AE8D0.unk4E = D_800AE8D0.unk14.vy = src->unk16;
    D_800AE8D0.unk50 = D_800AE8D0.unk14.vz = src->unk18;
    D_800AE8D0.unk5C.vy = src->unk16;
    D_800AE8D0.unk6C = src->unk20;
    D_800AE8D0.unk70 = 0;
    view = &D_800AE7E0[src->unk20];
    D_800AE8D0.unk44.vx = view->to.vx;
    D_800AE8D0.unk44.vy = view->to.vy;
    D_800AE8D0.unk44.vz = view->to.vz;
    distance = view->unk8;
    D_800AE8D0.unk74 = distance;
    D_800AE8D0.unk94 = view->unk10;
    projection = view->unkC;
    *(s32*)D_800AD40C = projection;
    D_800AEA00 = view->unk18;
    D_800AEA04 = view->unk1C;
    D_800AEA10 = view->unk20;
    D_800AEA14 = view->unk24;
    D_800AEA18 = view->unk28;
    column = x >> 12;
    row = z >> 12;
    column = (column + 0x800) / 64;
    half = 0x800;
    row = (half - row) / 64;
    D_800AE8D0.unk90 = row * 64 + column;
    D_800AE8D0.unkAC = D_800AE684[D_800AE8D0.unkA8];
    D_800AE8D0.unkB0 = D_800AEAA0[src->unk24];
    target = D_800AE8D0.unk44.vx;
    value = target - 0x200;
    D_801BA30C.from.vx = value;
    D_801BA30C.to.vx = target;
    D_801BA30C.unk10 = 0x200;
    value = D_800AE8D0.unk44.vy;
    D_801BA30C.from.vy = value;
    D_801BA30C.to.vy = value;
    value = D_800AE8D0.unk44.vz;
    D_801BA30C.from.vz = value;
    D_801BA30C.to.vz = value;
    D_801BA30C.unk12 = 0x1000;
    D_801BA30C.unk14 = 0;
    D_801BA30C.unk18 = half;
    D_801BA30C.unk1C = distance;
    D_801BA30C.unk20 = distance - 0x800;
    D_801BA30C.unk24 = half;
    D_801BA30C.unk28 = projection;
    D_801BA30C.unk2C = projection - 0x800;
    D_801BA30C.unk30 = 0;
    D_801BA30C.unk34 = 0x20;
    D_801BA30C.unk38 = 1;
    scale = src->unk1C;
    for (i = 0; i < 19; i++) {
        D_800AE684[i] = (scale * D_800AE684[i]) / 16;
    }
    D_800AE8D0.unk9C = 0;
    D_800AE8D0.unkA4 = 1;
}

// For each of the 32 objects: the direction from pos to unk10 (unk64 gets its length from
// func_800A99D4), then two angles of it in unk40.vx and unk40.vy.
void func_800A96C8(void) {
    extern VECTOR D_800AD430;
    extern VECTOR D_800AD410;
    VECTOR* direction = (VECTOR*)0x1F800000;
    s32 horizontal;
    s32 x;
    s32 y;
    SubmarObject* obj;

    obj = D_800F5F6C;
    do {
        direction->vx = (s32)((u32)obj->unk10.vx - (u32)obj->pos.vx) >> 12;
        direction->vy = (s32)((u32)obj->unk10.vy - (u32)obj->pos.vy) >> 12;
        direction->vz = (s32)((u32)obj->unk10.vz - (u32)obj->pos.vz) >> 12;
        obj->unk64 = func_800A99D4(direction);
        // The rotation matrix holds the direction on its diagonal; op12 then crosses it with an
        // axis into direction[1]. y carries vy, then vz.
        x = direction->vx;
        y = direction->vy;
        gte_ldR11R12(x);
        gte_ldR22R23(y);
        y = direction->vz;
        gte_ldR33(y);
        gte_ldlvl_3(&D_800B5F3C);
        gte_op12();
        gte_stlvnl_m(direction + 1);
        if (func_800A99D4(direction + 1) == 0) {
            gte_ldlvl_3(&D_800AD430);
            gte_op12();
            gte_stlvnl_m(direction + 1);
            if (func_800A99D4(direction + 1) == 0) {
                gte_ldlvl_3(&D_800AD410);
                gte_op12();
                gte_stlvnl_m(direction + 1);
                func_800A99D4(direction + 1);
            }
        }
        {
            // The square root of vx * vx + vz * vz, in the fixed GTE work registers $12 to $14
            //
            GTE_WORK_LOCAL(s32, sum, 12);
            GTE_WORK_LOCAL(s32, shift, 13);
            GTE_WORK_LOCAL(s32, zeros, 14);

            gte_ldIR1_m(direction->vx);
            gte_lddat0(10);
            gte_ldIR3_m(direction->vz);
            gte_sqr0();
            gte_stMAC1(sum);
            gte_readMAC3(shift);
            sum += shift;
            gte_ldlzc(sum);
            gte_readLZCR_w(zeros);
            zeros = (zeros >> 1) << 1;
            shift = (31 - zeros) / 2;
            if (zeros == 32) {
                sum = 0;
            }
            if (zeros < 24) {
                sum >>= 24 - zeros;
            } else {
                sum <<= zeros - 24;
            }
            horizontal = (s32)((u32)D_800AD40C[sum] << shift) >> 12;
        }
        obj->unk40.vx = -func_800A9914(direction->vy, horizontal);
        obj->unk40.vy = -func_800A9914(direction[1].vz, direction[1].vx);
        obj->unk40.vz = 0;
        obj++;
    } while (obj < &D_800F5F6C[32]);
}

// The same words as func_800A3534: a second copy of the arctangent.
#ifndef NON_MATCHINGS
INCLUDE_ASM("asm/us/mini/submar/nonmatchings/submar", func_800A9914);
#else
s32 func_800A9914(s32 y, s32 x) { return func_800A3534(y, x); }
#endif

// A second copy of the vector normalizer in func_800A35F4.
s32 func_800A99D4(VECTOR* vec) {
    extern u16 D_800AD40C[];
    extern u16 D_800AD58C[];
    s32 x = vec->vx;
    s32 y = vec->vy;
    s32 z = vec->vz;
    s32 sum;
    s32 squareY;
    s32 squareZ;
    s32 zeros;
    s32 shift;
    s32 scaledX;
    s32 scaledY;
    s32 scaledZ;

    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_sqr0();
    gte_stMAC1(sum);
    gte_stMAC2(squareY);
    gte_stMAC3(squareZ);
    sum += squareY;
    sum += squareZ;
    gte_ldlzc(sum);
    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_readLZCR(zeros);
    zeros = (zeros >> 1) << 1;
    shift = (31 - zeros) / 2;
    if (zeros == 32) {
        sum = 0;
    }
    if (zeros < 24) {
        sum >>= 24 - zeros;
    } else {
        sum <<= zeros - 24;
    }
    gte_lddp((s32)D_800AD58C[sum]);
    sum = D_800AD40C[sum];
    gte_gpf0_b();
    sum = (sum << shift) >> 12;
    gte_stMAC1(scaledX);
    gte_stMAC2(scaledY);
    gte_stMAC3(scaledZ);
    scaledX >>= shift;
    scaledY >>= shift;
    scaledZ >>= shift;
    vec->vx = scaledX;
    vec->vy = scaledY;
    vec->vz = scaledZ;
    return sum;
}

void func_800A9AD4(SVECTOR* angle, u8* out) {
    s32 one;
    s32 x;
    s32 y;
    s32 z;
    s32 cosX;
    s32 sinX;
    s32 cosY;
    s32 sinY;
    s32 cosZ;
    s32 sinZ;

    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vx + 0x1000) & 0xFFF];
    gte_ldctl0(1);
    cosX = (u32)x >> 16;
    sinX = x & 0xFFFF;
    gte_ldR11R12(0x1000);
    x = (-sinX << 16) | cosX;
    gte_ldR22R23(x);
    x = sinX << 16;
    gte_ldR31R32(x);
    gte_ldR33(cosX);
    z = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vz + 0x1000) & 0xFFF];
    gte_lddat0(1);
    cosZ = (u32)z >> 16;
    sinZ = z & 0xFFFF;
    z = cosZ | (sinZ << 16);
    gte_ldVXY0(z);
    gte_rtv0();
    sinZ = -sinZ;
    z = (cosZ << 16) | (sinZ & 0xFFFF);
    gte_ldVXY1(z);
    gte_lddat0(3);
    gte_lddat0(4);
    gte_ldVZ2(0x1000);
    gte_stIR_cmd_b_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_b_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    one = 0x1000;
    y = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vy + 0x1000) & 0xFFF];
    sinY = y & 0xFFFF;
    cosY = (u32)y >> 16;
    gte_ldR11R12(cosY);
    gte_ldR13R21(sinY);
    gte_ldR22R23(one);
    sinY = -sinY & 0xFFFF;
    gte_ldR31R32(sinY);
    gte_ldR33(cosY);
    gte_rtv0();
    gte_stIR_cmd_b_sh(0x4A48E012, out, 0, 2, 4);
    gte_stIR_cmd_b_sh(0x4A496012, out, 8, 10, 12);
    gte_stIR_sh(out, 16, 18, 20);
}

void func_800A9AD4(SVECTOR* angle, u8* out);

void func_800A9CB0(SubmarObject* obj) {
    s32 value;
    s32 target;
    s32 delta;
    s32 step;
    s16* sinCosX;
    s16* sinCosY;
    s32 cosX;
    s16 cosY;
    s32 acc;
    s32 lightXY;
    s32 sinX;
    s32 lightZ;

    step = 0;
    target = (obj->unk40.vx + 0x1000) & 0xFFF;
    value = (obj->unk20.vx + 0x1000) & 0xFFF;
    delta = target - value;
    if (delta > 0x800) {
        delta -= 0x1000;
    }
    if (delta < -0x800) {
        delta += 0x1000;
    }
    if (delta > 0) {
        step = delta / 16;
        if (step == 0) {
            step = delta / 8;
            if (step == 0) {
                step = delta / 4;
                if (step == 0) {
                    step = delta / 2;
                    if (step == 0) {
                        step = delta;
                    }
                }
            }
        }
    } else if (delta < 0) {
        step = delta / 16;
        if (step == 0) {
            step = delta / 8;
            if (step == 0) {
                step = delta / 4;
                if (step == 0) {
                    step = delta / 2;
                    if (step == 0) {
                        step = delta;
                    }
                }
            }
        }
    }
    value += step;
    if (value > 0x800) {
        value -= 0x1000;
    }
    if (value < -0x800) {
        value += 0x1000;
    }
    obj->unk20.vx = value;
    target = (obj->unk40.vy + 0x1000) & 0xFFF;
    value = (obj->unk20.vy + 0x1000) & 0xFFF;
    delta = target - value;
    if (delta > 0x800) {
        delta -= 0x1000;
    } else if (delta < -0x800) {
        delta += 0x1000;
    }
    if (delta > 0) {
        step = delta / 16;
        if (step == 0) {
            step = delta / 8;
            if (step == 0) {
                step = delta / 4;
                if (step == 0) {
                    step = delta / 2;
                    if (step == 0) {
                        step = delta;
                    }
                }
            }
        }
    } else if (delta < 0) {
        step = delta / 16;
        if (step == 0) {
            step = delta / 8;
            if (step == 0) {
                step = delta / 4;
                if (step == 0) {
                    step = delta / 2;
                    if (step == 0) {
                        step = delta;
                    }
                }
            }
        }
    }
    value += step;
    if (value > 0x800) {
        value -= 0x1000;
    }
    if (value < -0x800) {
        value += 0x1000;
    }
    obj->unk20.vy = value;
    obj->unk20.vz = (obj->unk20.vz + 0x100) & 0xFFF;
    func_800A9AD4(&obj->unk20, obj->unk28);

    sinCosX = &LIBGTE_CSTBL_rcossin_tbl[((obj->unk40.vx + 0x1000) & 0xFFF) * 2];
    sinCosY = &LIBGTE_CSTBL_rcossin_tbl[((obj->unk40.vy + 0x1000) & 0xFFF) * 2];
    cosX = sinCosX[1];
    cosY = sinCosY[1];
    sinX = -(u16)sinCosX[0];
    obj->unk48.vx = (cosX * sinCosY[0]) >> 12;
    obj->unk48.vz = (cosX * cosY) >> 12;
    obj->unk48.vy = sinX;
    lightXY = (u16)obj->unk38.vx | (obj->unk38.vy << 16);
    lightZ = (u16)obj->unk38.vz;
    gte_ldL11L12(lightXY);
    gte_ldL13L21(lightZ);
    gte_ldv0(&obj->unk48);
    gte_llv0_nop();
    gte_readMAC1(value);
    obj->unk68 = value;

    obj->unk80 = ((obj->pos.vx >> 12) + 0x800) / 64 + ((0x800 - (obj->pos.vz >> 12)) / 64) * 64;
    acc = obj->unk70;
    value = obj->unk6C - acc;
    if (value > 4) {
        acc += value / 4;
    } else if (value > 0) {
        acc++;
    } else if (value < 0) {
        acc--;
    }
    obj->unk70 = acc;
}

// Stores the vector from D_800AE8D0.unk0 to the object, its length, and two
// dot products of its direction. The direction and its negative remain in
// the first two rows of the GTE light matrix.
void func_800A9FD0(SubmarObject* obj) {
    extern u16 D_800AD40C[];
    extern u16 D_800AD58C[];
    s32 x = (obj->pos.vx - D_800AE8D0.unk0.vx) >> 12;
    s32 y = (obj->pos.vy - D_800AE8D0.unk0.vy) >> 12;
    s32 z = (obj->pos.vz - D_800AE8D0.unk0.vz) >> 12;
    s32 sum;
    s32 squareY;
    s32 squareZ;
    s32 zeros;
    s32 shift;
    s32 scaledX;
    s32 scaledY;
    s32 scaledZ;
    s32 matrixWord;
    s32 dot;

    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_sqr0();
    obj->unk50.vx = x;
    obj->unk50.vy = y;
    obj->unk50.vz = z;
    gte_stMAC1(sum);
    gte_stMAC2(squareY);
    gte_stMAC3(squareZ);
    sum += squareY;
    sum += squareZ;
    gte_ldlzc(sum);
    gte_ldIR1(x);
    gte_ldIR2(y);
    gte_ldIR3(z);
    gte_readLZCR(zeros);
    zeros = (zeros >> 1) << 1;
    shift = (31 - zeros) / 2;
    if (zeros == 32) {
        sum = 0;
    }
    if (zeros < 24) {
        sum >>= 24 - zeros;
    } else {
        sum <<= zeros - 24;
    }
    gte_lddp((s32)D_800AD58C[sum]);
    sum = D_800AD40C[sum];
    gte_gpf0_b();
    sum = (sum << shift) >> 12;
    obj->unk58 = sum;
    gte_stMAC1(scaledX);
    gte_stMAC2(scaledY);
    gte_stMAC3(scaledZ);
    scaledX >>= shift;
    scaledY >>= shift;
    scaledZ >>= shift;
    matrixWord = (scaledX & 0xFFFF) | (scaledY << 16);
    gte_ldL11L12(matrixWord);
    matrixWord = (scaledZ & 0xFFFF) | (-scaledX << 16);
    gte_ldL13L21(matrixWord);
    matrixWord = (-scaledY & 0xFFFF) | (-scaledZ << 16);
    gte_ldL22L23(matrixWord);
    gte_ldv0(&D_800AE8D0.unk2C);
    gte_llv0();
    gte_ldv1(&D_800AE8D0.unk1C);
    gte_stMAC1(dot);
    gte_llv1_b();
    obj->unk60 = dot;
    gte_readMAC1(dot);
    obj->unk5C = dot;
}

// Writes the position into the oldest trail entry and makes it the newest.
void func_800AA180(SubmarObject* obj) {
    s32 x = obj->pos.vx;
    SVECTOR* entry = obj->trail[4];
    s32 y = obj->pos.vy;
    s32 z;

    entry->vx = x >> 12;
    z = obj->pos.vz;
    entry->vy = y >> 12;
    entry->vz = z >> 12;
    obj->trail[4] = obj->trail[3];
    obj->trail[3] = obj->trail[2];
    obj->trail[2] = obj->trail[1];
    obj->trail[1] = obj->trail[0];
    obj->trail[0] = entry;
}

void func_800AA1D0(void) {
    SubmarObject* obj;
    s32 x;
    u32 y;
    s32 z;
    SubmarCell* cell;
    s16 flags;

    func_800A96C8();
    obj = D_800F5F6C;
    do {
        if (obj->unk7C & 2) {
            func_800A9CB0(obj);
        }
        x = obj->pos.vx;
        y = obj->pos.vy;
        z = obj->pos.vz;
        if (obj->unk7C & 6) {
            x += (obj->unk38.vx * obj->unk70) >> 12;
            y += (obj->unk38.vy * obj->unk70) >> 12;
            z += (obj->unk38.vz * obj->unk70) >> 12;
        }
        if ((u32)(x + 0x800000) > 0x1000000 || (u32)(z + 0x800000) > 0x1000000 || y > 0x400000) {
            obj->unk7C = 1;
            obj->unk74 = 0;
            obj->unk84 = NULL;
        } else {
            obj->pos.vx = x;
            obj->pos.vy = y;
            obj->pos.vz = z;
        }
        if (obj->unk7C & 6) {
            if (--obj->unk88 <= 0) {
                s32 trailX = obj->pos.vx;
                SVECTOR* entry = obj->trail[4];
                s32 trailY = obj->pos.vy;
                s32 trailZ;

                entry->vx = trailX >> 12;
                trailZ = obj->pos.vz;
                entry->vy = trailY >> 12;
                entry->vz = trailZ >> 12;
                obj->trail[4] = obj->trail[3];
                obj->trail[3] = obj->trail[2];
                obj->trail[2] = obj->trail[1];
                obj->trail[1] = obj->trail[0];
                obj->trail[0] = entry;
                obj->unk88 = D_800AEA08;
            }
            if (obj->unk7C & 6) {
                func_800A9FD0(obj);
                if (obj->unk7C & 6) {
                    cell = &D_800B5F4C[obj->unk80];
                    flags = cell->flags;
                    if ((flags & 0x2000) && !(flags & 0x8000) &&
                        (u32)((obj->pos.vy >> 12) - (u16)cell->unkC + 0x3F) < 0x3F) {
                        obj->unk7C = 8;
                        obj->unk74 = 12;
                        obj->unk84 = NULL;
                        D_800B5F4C[obj->unk80].flags |= 0x8080;
                        g_AkaoCmd.opcode = 0x2B;
                        g_AkaoCmd.params[0] = 0x40;
                        g_AkaoCmd.params[1] = 0x229;
                        AkaoExec();
                    }
                    if ((u16)D_800B5F4C[obj->unk80].unkE - (obj->pos.vy >> 12) < 0) {
                        obj->unk7C = 8;
                        obj->unk74 = 12;
                        obj->unk84 = NULL;
                    }
                }
            }
        }
        switch (obj->unk7C) {
        case 2:
            if (obj->unk74 > 0) {
                if (obj->unk64 < obj->unk78) {
                    if (obj->unk84 != NULL) {
                        g_AkaoCmd.opcode = 0x2B;
                        g_AkaoCmd.params[0] = 0x40;
                        g_AkaoCmd.params[1] = 0x22A;
                        AkaoExec();
                        if (obj->unk84 == (SubmarTarget*)&D_800AE8D0) {
                            D_800AD95C.unk18 += D_800AD95C.unk8;
                        }
                        obj->unk84->unk10 -= 0x100;
                        obj->unk84 = NULL;
                    }
                    obj->unk7C = 0x20;
                    obj->unk74 = 12;
                } else if (obj->unk68 < 0x800 || (obj->unk84 != NULL && obj->unk84->unk10 <= 0)) {
                    obj->unk7C = 4;
                    obj->unk84 = NULL;
                    if (obj->unk74 >= 0x20) {
                        obj->unk74 = 0x20;
                    }
                    if (obj < &D_800F5F6C[16]) {
                        D_800AE9FC++;
                    }
                } else {
                    obj->unk10.vx = obj->unk84->pos.vx;
                    obj->unk10.vy = obj->unk84->pos.vy;
                    obj->unk10.vz = obj->unk84->pos.vz;
                }
                obj->unk74--;
            } else {
                obj->unk7C = 0x10;
                obj->unk84 = NULL;
                obj->unk74 = 12;
                if (obj < &D_800F5F6C[16]) {
                    D_800AE9FC++;
                }
            }
            break;
        case 4:
            if (obj->unk74 > 0) {
                if (obj->unk64 < obj->unk78) {
                    obj->unk7C = 0x10;
                    obj->unk74 = 12;
                }
                obj->unk74--;
            } else {
                obj->unk7C = 0x10;
                obj->unk74 = 12;
            }
            break;
        case 8:
        case 16:
        case 32:
            if (--obj->unk74 <= 0) {
                obj->unk7C = 1;
                obj->unk74 = 0;
                obj->unk84 = NULL;
            }
            break;
        }
        obj++;
    } while (obj < &D_800F5F6C[32]);
    gte_SetRotMatrix(&D_800F5F4C);
    gte_SetTransMatrix(&D_800F5F4C);
}

// The scratchpad while func_800AA714 draws the trails of the objects.
typedef struct {
    /* 0x000 */ SVECTOR v[12]; // two corners for each of the six points of a trail
    /* 0x060 */ s32 sxy[6];
    /* 0x078 */ u_long* ot;
    /* 0x07C */ s32 otz[2];
    /* 0x084 */ s32 flag[2];
    /* 0x08C */ u32 code; // the code of a POLY_G4 as the top byte of a colour word
    /* 0x090 */ u8 unk90[4];
    /* 0x094 */ POLY_G4* prim; // the next free primitive
    /* 0x098 */ u32* colors;   // the colour at each point of the trail
    /* 0x09C */ u32 table[26]; // 20 words from D_800AE994, then the colours from D_800AE9E4
    /* 0x104 */ SVECTOR half;  // half the width of the trail
} SubmarTrailWork;

extern u32 D_800AE994[20];
extern u32 D_800AE9E4[6];
extern POLY_G4 D_801BFA18[2][165]; // one buffer per frame

// The GTE results of one rtpt: the flag, the three screen points from sxy[n] on and
// the depth.
#define SUBMAR_TRAIL_READ(offset, n)                                                                                   \
    gte_stFLAG(flag);                                                                                                  \
    gte_stsxy3_sw(work, offset);                                                                                       \
    work->flag[n] = flag;                                                                                              \
    gte_stSZ1(z0);                                                                                                     \
    gte_stSZ2(z1);                                                                                                     \
    gte_stSZ3(z2);                                                                                                     \
    if (z0 < z1) {                                                                                                     \
        z0 = z1;                                                                                                       \
    }                                                                                                                  \
    if (z0 < z2) {                                                                                                     \
        z0 = z2;                                                                                                       \
    }                                                                                                                  \
    z0 /= 4;                                                                                                           \
    work->otz[n] = z0;

// One quad of a trail, from the screen points a, b, c and d and the colours k and k + 1. length
// is the length field of the tag (8 words) in the top byte.
static inline void SubmarTrailQuad(SubmarTrailWork* work, s32 a, s32 b, s32 c, s32 d, s32 k, s32 n, u32 length) {
    POLY_G4* prim;
    u_long* ot;
    u32* colors;
    u32 color;
    s32 xy0;
    s32 xy1;

    prim = work->prim;
    xy0 = work->sxy[a];
    colors = work->colors;
    xy1 = work->sxy[b];
    color = colors[k] | work->code;
    *(s32*)&prim->x0 = xy0;
    *(s32*)&prim->x1 = xy1;
    *(u32*)&prim->r0 = color;
    *(u32*)&prim->r1 = color;
    color = colors[k + 1];
    xy0 = work->sxy[c];
    xy1 = work->sxy[d];
    *(u32*)&prim->r2 = color;
    *(s32*)&prim->x2 = xy0;
    *(u32*)&prim->r3 = color;
    *(s32*)&prim->x3 = xy1;
    ot = OT_ENTRY(work->ot, work->otz[n]);
#ifdef PLATFORM_PSYZ
    SUBMAR_ADD_PRIM(ot, prim, (u32)length >> 24);
#else
    *(u32*)prim = ((*ot << 8) >> 8) | length;
    *ot = ((u32)prim << 8) >> 8;
#endif
    prim++;
    work->prim = prim;
}

// Draws the trails of the 0x20 objects: five Gouraud-shaded quads along the last positions of
// each object, coloured by its state.
void func_800AA714(void) {
    SubmarTrailWork* work = (SubmarTrailWork*)0x1F800000;
    SubmarObject* obj;
    SVECTOR* point;
    u32* src;
    u32* dst;
    u32 i;
    s32 state;
    s32 flag;
    s32 x;
    s32 y;
    s32 z;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 hx;
    s32 hy;
    s32 hz;
    s32 hx3;
    s32 hy3;
    s32 hz3;
    s32 x3;
    s32 y3;
    s32 z3;
    SVECTOR* point3;
    u32* src2;
    u32* dst2;
    u32 offset;
    SVECTOR* vertices3;
    SVECTOR* vertices6;
    u32 length;

    work->code = 0x3A000000;
    work->prim = D_801BFA18[D_800AD3B8];
    work->ot = D_801B730C[D_800AD3B8];
    src = D_800AE994;
    dst = work->table;
    i = 0;
    do {
        *dst++ = *src++;
    } while (i++ < 20);
    src2 = D_800AE9E4;
    dst2 = &work->table[20];
    i = 0;
    do {
        *dst2++ = *src2++;
    } while (i++ < 6);
    work->colors = &work->table[20];
    gte_SetRotMatrix(&D_800F5F4C);
    gte_SetTransMatrix(&D_800F5F4C);
    i = 0;
    vertices3 = &work->v[3];
    vertices6 = &work->v[6];
    length = 0x08000000;
    for (offset = 0; i < 0x20; i++, offset += sizeof(SubmarObject)) {
        state = ((SubmarObject*)((u8*)D_800F5F6C + offset))->unk7C;
        if (state == 1) {
            continue;
        }
        // A do { } while (0) wrapper around the colours and the half widths.
        // Its loop depth adds to the use count of work, so work is allocated t0 before x, y, z and
        // the trail pointer.
        do {
            if (state == 2) {
                work->colors[1] = work->colors[0] = work->table[0];
            } else if (state == 4) {
                work->colors[1] = work->colors[0] = work->table[4];
            } else if (state == 0x20) {
                work->colors[1] = work->colors[0] = work->table[12];
            } else if (state == 8) {
                work->colors[1] = work->colors[0] = work->table[16];
            } else {
                work->colors[1] = work->colors[0] = work->table[8];
            }
            obj = (SubmarObject*)((u8*)D_800F5F6C + offset);
            hx = ((s16*)obj->unk28)[0] >> 10;
            hy = ((s16*)obj->unk28)[1] >> 10;
            hz = ((s16*)obj->unk28)[2] >> 10;
            work->half.vx = hx;
            work->half.vy = hy;
            work->half.vz = hz;
        } while (0);
        point = obj->trail[0];
        x = obj->pos.vx;
        y = obj->pos.vy;
        z = obj->pos.vz;
        x >>= 12;
        y >>= 12;
        z >>= 12;
        work->v[0].vx = x + hx;
        work->v[0].vy = y + hy;
        work->v[0].vz = z + hz;
        work->v[1].vx = x - hx;
        work->v[1].vy = y - hy;
        work->v[1].vz = z - hz;
        x = point->vx;
        y = point->vy;
        z = point->vz;
        work->v[2].vx = x + hx;
        work->v[2].vy = y + hy;
        work->v[2].vz = z + hz;
        work->v[3].vx = x - hx;
        work->v[3].vy = y - hy;
        work->v[3].vz = z - hz;
        gte_ldv3c(work->v);
        point = obj->trail[1];
        gte_rtpt_b();
        x = point->vx;
        y = point->vy;
        z = point->vz;
        point = obj->trail[2];
        work->v[4].vx = x + hx;
        work->v[4].vy = y + hy;
        work->v[4].vz = z + hz;
        work->v[5].vx = x - hx;
        work->v[5].vy = y - hy;
        work->v[5].vz = z - hz;
        x = point->vx;
        y = point->vy;
        z = point->vz;
        work->v[6].vx = x + hx;
        work->v[6].vy = y + hy;
        work->v[6].vz = z + hz;
        work->v[7].vx = x - hx;
        work->v[7].vy = y - hy;
        work->v[7].vz = z - hz;
        SUBMAR_TRAIL_READ(0x60, 0);
        gte_ldv3c(vertices3);
        point3 = obj->trail[3];
        gte_rtpt_b();
        hx3 = work->half.vx;
        hy3 = work->half.vy;
        hz3 = work->half.vz;
        x3 = point3->vx;
        y3 = point3->vy;
        z3 = point3->vz;
        point3 = obj->trail[4];
        work->v[8].vx = x3 + hx3;
        work->v[8].vy = y3 + hy3;
        work->v[8].vz = z3 + hz3;
        work->v[9].vx = x3 - hx3;
        work->v[9].vy = y3 - hy3;
        work->v[9].vz = z3 - hz3;
        x3 = point3->vx;
        y3 = point3->vy;
        z3 = point3->vz;
        work->v[10].vx = x3 + hx3;
        work->v[10].vy = y3 + hy3;
        work->v[10].vz = z3 + hz3;
        work->v[11].vx = x3 - hx3;
        work->v[11].vy = y3 - hy3;
        work->v[11].vz = z3 - hz3;
        SUBMAR_TRAIL_READ(0x6C, 1);
        gte_ldv3c(vertices6);
        gte_rtpt();
        if (work->flag[0] >= 0 && work->otz[0] < 0x600) {
            SubmarTrailQuad(work, 0, 1, 2, 3, 0, 0, length);
        }
        if (work->flag[1] >= 0 && work->otz[0] < 0x600) {
            SubmarTrailQuad(work, 2, 3, 4, 5, 1, 0, length);
        }
        SUBMAR_TRAIL_READ(0x60, 0);
        gte_ldv3c(&work->v[9]);
        gte_rtpt();
        if (work->flag[1] >= 0 && work->flag[0] >= 0 && work->otz[1] < 0x600) {
            SubmarTrailQuad(work, 4, 5, 0, 1, 2, 1, length);
        }
        SUBMAR_TRAIL_READ(0x6C, 1);
        if (work->flag[0] >= 0 && work->otz[0] < 0x600) {
            SubmarTrailQuad(work, 0, 1, 2, 3, 3, 0, length);
        }
        if (work->flag[1] >= 0 && work->otz[1] < 0x600) {
            SubmarTrailQuad(work, 2, 3, 4, 5, 4, 1, length);
        }
    }
}

// Clears the 0x20 objects. The first 0x10 take one value at 0x6C and the rest
// take another.
void func_800AAFF0(void) {
    SubmarObject* obj;
    VECTOR* vec;
    SVECTOR* rot;
    SVECTOR* axis;
    SVECTOR* last;
    u32 i;

    for (i = 0; i < 0x20; i++) {
        obj = &D_800F5F6C[i];
        obj->pos.vx = 0;
        obj->pos.vy = 0;
        obj->pos.vz = 0;
        vec = &D_800F5F6C[i].unk10;
        vec->vx = 0;
        vec->vy = 0;
        vec->vz = 0;
        rot = &D_800F5F6C[i].unk20;
        rot->vx = 0;
        rot->vy = 0;
        rot->vz = 0;
        axis = &D_800F5F6C[i].unk38;
        axis->vx = 0;
        axis->vy = 0;
        axis->vz = 0x1000;
        axis = &D_800F5F6C[i].unk40;
        axis->vx = 0;
        axis->vy = 0;
        axis->vz = 0;
        last = &D_800F5F6C[i].unk48;
        last->vx = 0;
        last->vy = 0;
        last->vz = 0x1000;
        obj->unk64 = 0;
        obj->unk68 = 0x1000;
        obj->unk70 = 0;
        obj->unk74 = 0;
        obj->unk78 = 0x20;
        obj->unk7C = 1;
        obj->unk80 = 0;
        obj->unk84 = 0;
    }
    for (i = 0; i < 0x10; i++) {
        D_800F5F6C[i].unk6C = D_800B0E5C.unk1018;
    }
    for (i = 0x10; i < 0x20; i++) {
        D_800F5F6C[i].unk6C = D_800B0E5C.unk1024;
    }
    D_800AE9FC = 0;
}

// Fires a torpedo: takes a free launcher of D_800AE8D0.unkB4 and a free object, aims it at the
// first Unk800B08EC with flag 0x800, and plays the launch sound.
void func_800AB118(void) {
    s32 i;
    s32 slot;
    s32 x;
    s32 y;
    s32 z;
    s32 dy;
    s32 dx;
    s32 dz;
    s32 value;
    Unk800B08EC* source;
    SubmarObject* obj;
    SVECTOR* trail;
    s32 xy;
    s32 zp;

    i = 0;
    while (D_800AE8D0.unkB4[i] != 0x20000) {
        i++;
        if (i >= 4) {
            return;
        }
    }
    if (i >= 4) {
        return;
    }
    slot = i;
    i = 0;
    while (D_800F5F6C[i].unk7C != 1) {
        i++;
        if (i >= 0x10) {
            return;
        }
    }
    if (i >= 0x10) {
        return;
    }
    source = D_800B08EC;
    do {
        if (source->unk38 & 0x800) {
            x = D_800AE8D0.unk1C.vx * D_800AEA00;
            y = D_800AE8D0.unk1C.vy * D_800AEA00;
            z = D_800AE8D0.unk1C.vz * D_800AEA00;
            if (slot & 1) {
                x = -x;
                y = -y;
                z = -z;
            }
            dx = D_800AE8D0.unk24.vx * D_800AEA04;
            dy = D_800AE8D0.unk24.vy * D_800AEA04;
            dz = D_800AE8D0.unk24.vz * D_800AEA04;
            x += dx;
            y += dy;
            x += D_800AE8D0.unk0.vx;
            z += dz;
            y += D_800AE8D0.unk0.vy;
            obj = &D_800F5F6C[i];
            dz = D_800AE8D0.unk0.vz;
            obj->trailStorage[0].vx = x >> 12;
            obj->pos.vx = x;
            obj->pos.vy = y;
            obj->trailStorage[0].vy = y >> 12;
            z += dz;
            obj->pos.vz = z;
            obj->trailStorage[0].vz = z >> 12;
            obj->unk10.vx = source->unk0;
            obj->unk10.vy = source->unk4;
            obj->unk10.vz = source->unk8;
            obj->unk20.vx = D_800AE8D0.unk14.vx;
            obj->unk20.vy = D_800AE8D0.unk14.vy;
            obj->unk20.vz = D_800AE8D0.unk14.vz;
            value = D_800AE8D0.unkAC;
            if (D_800B0E5C.unk1018 / 2 >= value) {
                value = D_800B0E5C.unk1018 / 2;
            }
            obj->unk70 = value;
            obj->unk74 = D_800B0E5C.unk101C;
            obj->unk7C = 2;
            obj->unk84 = (SubmarTarget*)source;
            D_800AE8D0.unkB4[slot] = 0;
            obj->unk88 = D_800AEA08;
            trail = D_800F5F6C[i].trailStorage;
            obj->trail[0] = trail;
            obj->trail[1] = trail + 1;
            obj->trail[2] = trail + 2;
            obj->trail[3] = trail + 3;
            obj->trail[4] = trail + 4;
            xy = ((s32*)trail)[0];
            zp = ((s32*)&D_800F5F6C[i].trailStorage[0])[1];
            ((s32*)&D_800F5F6C[i].trailStorage[1])[0] = xy;
            ((s32*)&D_800F5F6C[i].trailStorage[1])[1] = zp;
            ((s32*)&D_800F5F6C[i].trailStorage[2])[0] = xy;
            ((s32*)&D_800F5F6C[i].trailStorage[2])[1] = zp;
            ((s32*)&D_800F5F6C[i].trailStorage[3])[0] = xy;
            ((s32*)&D_800F5F6C[i].trailStorage[3])[1] = zp;
            ((s32*)&D_800F5F6C[i].trailStorage[4])[0] = xy;
            ((s32*)&D_800F5F6C[i].trailStorage[4])[1] = zp;

            g_AkaoCmd.opcode = 0x2B;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0x1D2;
            AkaoExec();
            break;
        }
        source++;
    } while (source < &D_800B08EC[12]);
}

void func_800AB484(s32 max) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < 0x1000; i++) {
        if (D_800B5F4C[i].flags & 0x2000) {
            D_801BCF78[count].vx = (i % 64) * 64 - 0x7E0;
            D_801BCF78[count].vy = D_800B5F4C[i].unkC - 0x20;
            D_801BCF78[count].vz = 0x7E0 - (i / 64) * 64;
            D_801BCF78[count].pad = i;
            count++;
            if (count > max) {
                break;
            }
        }
    }
}

// The scratchpad while the bubbles are drawn.
typedef struct {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ u_long* ot;
    /* 0x24 */ SVECTOR* bubble; // the next bubble; vz of the next one is its cell index
    /* 0x28 */ SVECTOR* verts;
    /* 0x2C */ u32* faces; // three vertex indices per word, one byte each
    /* 0x30 */ s32 count;
    /* 0x34 */ u32 face;
    /* 0x38 */ u32 code;
    /* 0x3C */ u8 unk3C[4];
    /* 0x40 */ s32 camX;
    /* 0x44 */ s32 camY;
    /* 0x48 */ s32 camZ;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 dist;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 scale;
    /* 0x60 */ SVECTOR vertBuf[6];
    /* 0x90 */ u32 faceBuf[8];
} SubmarBubbleWork;

extern u8 D_800F786C[2][0x13880];
extern s32 D_800AEA1C;
extern u32 D_800AEA20[12];
extern u32 D_800AEA50[8];
extern u32 D_800AEA70[8];

// The bubbles: each one near enough to the camera is drawn as eight flat-shaded triangles, with
// depth cueing by distance. Each vertex is read through work->verts[index] with no pointer local:
// the address is then index + base, as in the original.
void func_800AB518(void) {
    SubmarBubbleWork* work = (SubmarBubbleWork*)0x1F800000;
    POLY_F3* poly;
    SubmarCell* cell;
    u32* src;
    u32* dst;
    u32 i;
    u32 j;
    u32* src2;
    u32* dst2;
    s32 x;
    s32 y;
    s32 z;
    s32 bx;
    s32 by;
    s32 bz;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sum;
    s32 shift;
    s32 lz;
    s32 value;
    u32 face;
    u_long* ot;
    s32 flag;
    s32 opz;
    s32 otz;

    work->bubble = D_801BCF78;
    work->verts = work->vertBuf;
    work->faces = work->faceBuf;
    work->unk4C = 1;
    poly = (POLY_F3*)D_800F786C[D_800AD3B8];
    work->ot = D_801B730C[D_800AD3B8];
    work->count = D_800B0E5C.unk100C;
    work->camX = D_800AE8D0.unk0.vx >> 12;
    work->camY = D_800AE8D0.unk0.vy >> 12;
    work->camZ = D_800AE8D0.unk0.vz >> 12;
    work->unk50 = D_800AEA14;
    work->unk58 = D_800AEA10;
    if (D_800AEA0C) {
        value = D_800AEA1C + D_800AEA18;
        if (D_800AEA10 + D_800AEA14 < value) {
            value = 1;
            D_800AEA0C = 0;
        }
        D_800AEA1C = value;
        work->unk4C = value;
    }
    src = D_800AEA20;
    dst = (u32*)work->verts;
    work->code = 0x22000000;
    for (i = 0; i < 12; i++) {
        *dst++ = *src++;
    }
    src2 = D_800AEA50;
    dst2 = work->faces;
    for (j = 0; j < 8; j++) {
        *dst2++ = *src2++;
    }
    do {
        bx = work->bubble->vx;
        by = work->bubble->vy;
        bz = work->bubble->vz;
        dx = bx - work->camX;
        dy = by - work->camY;
        dz = bz - work->camZ;
        gte_ldIR1(dx);
        gte_ldIR2(dy);
        gte_ldIR3(dz);
        gte_sqr0();
        cell = &D_800B5F4C[work->bubble->pad];
        if (!(cell->flags & 0x2000)) {
            continue;
        }
        if (cell->flags & 0x8000) {
            work->dist = 0;
            work->scale = (u8)cell->flags << 5;
        } else {
            gte_stMAC1(sum);
            gte_stMAC2(lz);
            gte_stMAC3(shift);
            sum += lz;
            sum += shift;
            gte_ldlzc(sum);
            gte_readLZCR_w(lz);
            lz = (lz >> 1) << 1;
            shift = (0x1F - lz) / 2;
            if (lz == 0x20) {
                sum = 0;
            }
            if (lz < 0x18) {
                sum >>= 0x18 - lz;
            } else {
                sum <<= lz - 0x18;
            }
            sum = (D_800AD40C[sum] << shift) >> 12;
            work->dist = sum;
            if (work->dist >= work->unk58) {
                continue;
            }
            value = work->unk4C - work->dist;
            if (value < 0 || work->unk50 < value) {
                continue;
            }
            D_800B5F4C[work->bubble->pad].flags |= 0x1000;
            lz = work->dist;
            work->scale = (((work->unk58 - lz) << 12) / work->unk58) * (work->unk50 - (work->unk4C - lz)) / work->unk50;
        }
        for (work->face = 0; work->face < 8; work->face++) {
            face = work->faces[work->face];
            x = work->verts[face & 0xFF].vx;
            y = work->verts[face & 0xFF].vy;
            z = work->verts[face & 0xFF].vz;
            x += bx;
            y += by;
            z += bz;
            x = (x & 0xFFFF) | (y << 16);
            gte_ldVXY0(x);
            gte_ldVZ0(z);
            x = work->verts[(face >> 8) & 0xFF].vx + bx;
            y = work->verts[(face >> 8) & 0xFF].vy + by;
            z = work->verts[(face >> 8) & 0xFF].vz + bz;
            x = (x & 0xFFFF) | (y << 16);
            gte_ldVXY1(x);
            gte_ldVZ1(z);
            x = work->verts[(face >> 16) & 0xFF].vx + bx;
            y = work->verts[(face >> 16) & 0xFF].vy + by;
            z = work->verts[(face >> 16) & 0xFF].vz + bz;
            x = (x & 0xFFFF) | (y << 16);
            gte_ldVXY2(x);
            gte_ldVZ2(z);
            gte_rtpt();
            GTE_WORK_CLOBBER12(); // the original keeps no value in $12 here
            gte_ldRGBC(work->code | D_800AEA70[work->face]);
            gte_lddp0();
            gte_ldIR123_lw(work, 92);
            gte_stFLAG(flag);
            gte_nclip_b();
            if (flag < 0) {
                break;
            }
            gte_stsxy3_f3(poly);
            gte_stMAC0(opz);
            gte_avsz3_b();
            if (opz <= 0) {
                continue;
            }
            gte_stOTZ(otz);
            gte_dpcl_b();
            if (otz < 0x600) {
                ot = OT_ENTRY(work->ot, otz);
#ifdef PLATFORM_PSYZ
                SUBMAR_ADD_PRIM(ot, poly, 4);
#else
                *(u32*)poly = ((*ot << 8) >> 8) | 0x04000000;
                *ot = ((u32)poly << 8) >> 8;
#endif
                poly++;
                gte_strgb_m(&poly[-1].r0);
            }
        }
    } while ((work->bubble++, --work->count != 0));
}

// The rotation matrix for angles `angle`, built on the GTE, times D_800F5F4C, into m. No code calls it:
// it is an inline function, and func_800ABD4C holds the inlined copy.
inline void func_800ABA8C(SVECTOR* angle, MATRIX* m) {
    s32 x;
    u32 y;
    s32 z;
    s32 cosX;
    s32 sinX;
    s32 cosY;
    s32 sinY;
    s32 cosZ;
    s32 sinZ;

    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vx + 0x1000) & 0xFFF];
    cosX = (u32)x >> 16;
    sinX = x & 0xFFFF;
    gte_ldR11R12(0x1000);
    gte_ldctl0(1);
    x = (-sinX << 16) | cosX;
    gte_ldR22R23(x);
    x = sinX << 16;
    gte_ldR31R32(x);
    gte_ldR33(cosX);
    z = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vz + 0x1000) & 0xFFF];
    sinZ = z & 0xFFFF;
    cosZ = (u32)z >> 16;
    z = cosZ | (sinZ << 16);
    gte_ldVXY0(z);
    gte_lddat0(1);
    sinZ = -sinZ;
    z = (cosZ << 16) | (sinZ & 0xFFFF);
    gte_ldVXY1(z);
    gte_lddat0(3);
    gte_lddat0(4);
    gte_ldVZ2(0x1000);
    gte_rtv0();
    gte_stIR_cmd_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    y = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vy + 0x1000) & 0xFFF];
    sinY = y & 0xFFFF;
    cosY = y >>= 16;
    gte_ldR11R12(cosY);
    gte_ldR13R21(sinY);
    gte_ldR22R23(0x1000);
    gte_ldR31R32(-sinY & 0xFFFF);
    gte_ldR33(cosY);
    gte_rtv0();
    gte_stIR_cmd_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    gte_SetRotMatrix(&D_800F5F4C);
    gte_rtv0();
    gte_stIR_cmd_shm(0x4A48E012, m->m[0][0], m->m[1][0], m->m[2][0]);
    gte_stIR_cmd_shm(0x4A496012, m->m[0][1], m->m[1][1], m->m[2][1]);
    gte_stIR_shm(m->m[0][2], m->m[1][2], m->m[2][2]);
}

// A model for func_800ABD4C: the vertices, the faces (three vertex indices in the low three bytes)
// and three colour words per face.
typedef struct {
    /* 0x0 */ SVECTOR* verts;
    /* 0x4 */ u32* faces;
    /* 0x8 */ u32 (*colors)[3];
    /* 0xC */ s32 count;
} SubmarModel;

// The scratchpad while func_800ABD4C draws a model.
typedef struct {
    /* 0x00 */ MATRIX m;
    /* 0x20 */ u_long* ot;
    /* 0x24 */ SVECTOR* verts;
    /* 0x28 */ u32* faces;
    /* 0x2C */ u32 (*colors)[3];
    /* 0x30 */ s32 count;
    /* 0x34 */ u32 code;
} SubmarModelWork;

// Signed-word rotation for the model draw. The public helper uses an unsigned y word;
// this version keeps the register allocation of the inlined model transform.
static inline void SubmarModelRotation(SVECTOR* angle, MATRIX* m) {
    s32 x;
    s32 y;
    s32 z;
    s32 cosX;
    s32 sinX;
    s32 cosY;
    s32 sinY;
    s32 cosZ;
    s32 sinZ;

    x = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vx + 0x1000) & 0xFFF];
    cosX = (u32)x >> 16;
    sinX = x & 0xFFFF;
    gte_ldR11R12(0x1000);
    gte_ldctl0(1);
    x = (-sinX << 16) | cosX;
    gte_ldR22R23(x);
    x = sinX << 16;
    gte_ldR31R32(x);
    gte_ldR33(cosX);
    z = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vz + 0x1000) & 0xFFF];
    sinZ = z & 0xFFFF;
    cosZ = (u32)z >> 16;
    z = cosZ | (sinZ << 16);
    gte_ldVXY0(z);
    gte_lddat0(1);
    sinZ = -sinZ;
    z = (cosZ << 16) | (sinZ & 0xFFFF);
    gte_ldVXY1(z);
    gte_lddat0(3);
    gte_lddat0(4);
    gte_ldVZ2(0x1000);
    gte_rtv0();
    gte_stIR_cmd_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    y = ((s32*)LIBGTE_CSTBL_rcossin_tbl)[(angle->vy + 0x1000) & 0xFFF];
    sinY = y & 0xFFFF;
    cosY = (u32)y >> 16;
    gte_ldR11R12(cosY);
    gte_ldR13R21(sinY);
    gte_ldR22R23(0x1000);
    gte_ldR31R32(-sinY & 0xFFFF);
    gte_ldR33(cosY);
    gte_rtv0();
    gte_stIR_cmd_ldV(0x4A48E012, 0, 1);
    gte_stIR_cmd_ldV(0x4A496012, 2, 3);
    gte_stIR_ldV(4, 5);
    gte_SetRotMatrix(&D_800F5F4C);
    gte_rtv0();
    gte_stIR_cmd_shm(0x4A48E012, m->m[0][0], m->m[1][0], m->m[2][0]);
    gte_stIR_cmd_shm(0x4A496012, m->m[0][1], m->m[1][1], m->m[2][1]);
    gte_stIR_shm(m->m[0][2], m->m[1][2], m->m[2][2]);
}

// Draws a model at D_800AEA90 turned by D_800AEA98 and returns the end of the primitives.
// Each pass transforms the next face, so faces 0 through count - 2 are drawn.
u8* func_800ABD4C(u8* arg0, u8* arg1) {
    SubmarModelWork* work = (SubmarModelWork*)0x1F800000;
    POLY_G3* poly = (POLY_G3*)arg0;
    SubmarModel* model = (SubmarModel*)arg1;
    u32* color;
    u_long* ot;
    s32 i;
    u32 face;
    u32 firstFace;
    s32 flag;
    s32 opz;
    s32 otz;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 value;
    s32 component;
    s32 firstZ;

    SubmarModelRotation(&D_800AEA98, &work->m);
    gte_SetTransMatrix(&D_800F5F4C);
    gte_ldv0(&D_800AEA90);
    gte_rtv0tr();
    gte_SetRotMatrix(&work->m);
    gte_stMAC_ldTR();
    work->ot = D_801B730C[D_800AD3B8];
    work->verts = model->verts;
    work->faces = model->faces;
    work->colors = model->colors;
    work->count = model->count;
    work->code = 0x30000000;
    firstFace = work->faces[0];
    component = work->verts[firstFace & 0xFF].vy;
    firstZ = work->verts[firstFace & 0xFF].vz;
    value = (u16)work->verts[firstFace & 0xFF].vx | (component << 16);
    gte_ldVXY0_VZ0(value, firstZ);
    component = work->verts[(firstFace >> 8) & 0xFF].vy;
    firstZ = work->verts[(firstFace >> 8) & 0xFF].vz;
    value = (u16)work->verts[(firstFace >> 8) & 0xFF].vx | (component << 16);
    gte_ldVXY1_VZ1(value, firstZ);
    component = work->verts[(firstFace >> 16) & 0xFF].vy;
    firstZ = work->verts[(firstFace >> 16) & 0xFF].vz;
    value = (u16)work->verts[(firstFace >> 16) & 0xFF].vx | (component << 16);
    gte_ldVXY2_VZ2(value, firstZ);
    gte_nop();
    i = 1;
    do {
        gte_rtpt_b();
        face = work->faces[i];
        xy0 = (u16)work->verts[face & 0xFF].vx;
        xy1 = (u16)work->verts[(face >> 8) & 0xFF].vx;
        xy2 = (u16)work->verts[(face >> 16) & 0xFF].vx;
        xy0 |= work->verts[face & 0xFF].vy << 16;
        xy1 |= work->verts[(face >> 8) & 0xFF].vy << 16;
        xy2 |= work->verts[(face >> 16) & 0xFF].vy << 16;
        z0 = work->verts[face & 0xFF].vz;
        z1 = work->verts[(face >> 8) & 0xFF].vz;
        z2 = work->verts[(face >> 16) & 0xFF].vz;
        gte_stFLAG(flag);
        gte_nclip_b();
        gte_ldVXY0_VZ0(xy0, z0);
        gte_ldVXY1_VZ1(xy1, z1);
        gte_ldVXY2_VZ2(xy2, z2);
        if (flag >= 0) {
            gte_readMAC0(opz);
            if (opz > 0) {
                gte_avsz3_b();
                color = work->colors[i - 1];
                value = work->code;
                value |= color[0];
                component = color[1];
                *(u32*)&poly->r0 = value;
                value = color[2];
                *(u32*)&poly->r1 = component;
                *(u32*)&poly->r2 = value;
                gte_stOTZ(otz);
                gte_stsxy0_g3(poly);
                if (otz < 0x600) {
                    gte_stsxy12_g3(poly);
                    ot = OT_ENTRY(work->ot, otz);
#ifdef PLATFORM_PSYZ
                    SUBMAR_ADD_PRIM(ot, poly, 6);
#else
                    *(u32*)poly = ((*ot << 8) >> 8) | 0x06000000;
                    *ot = ((u32)poly << 8) >> 8;
#endif
                    poly++;
                }
            }
        }
        i++;
    } while (i < work->count);
    return (u8*)poly;
}

// Draws the sea floor, including the final grid read into the first line packet.
// The wrappers below preserve load and copy boundaries.
typedef struct {
    /* 0x0 */ SVECTOR pos;
    /* 0x8 */ u32 color;
} SubmarVertex; // size 0xC

typedef struct {
    /* 0x000 */ s16 x0; // the columns drawn, x0 to x1
    /* 0x002 */ s16 x1;
    /* 0x004 */ s16 y0; // the rows drawn, y0 to y1
    /* 0x006 */ s16 y1;
    /* 0x008 */ u32 lineCode; // the colour and code of a LINE_F3
    /* 0x00C */ u32 code;     // the code of a POLY_G3 as the top byte of a colour word
    /* 0x010 */ s32 flag;
    /* 0x014 */ u8 unk14[0xC];
    /* 0x020 */ s32 sxy[3];
    /* 0x02C */ u8 unk2C[0x14];
    /* 0x040 */ u_long* ot;
    /* 0x044 */ POLY_G3* prim; // the next free primitive
    /* 0x048 */ LINE_F3* line; // the next free line
    /* 0x04C */ s32 otz;
    /* 0x050 */ u8 unk50[0x18];
    /* 0x068 */ s32 nearZ;
    /* 0x06C */ u8 unk6C[4];
    /* 0x070 */ u32 colors[17]; // by height / 64
    /* 0x0B4 */ SubmarVertex v[4];
    /* 0x0E4 */ u8 unkE4[0x90];
    /* 0x174 */ s16 heights[64]; // of the row before
    /* 0x1F4 */ s32 clip;        // one bit per corner that is nearer than nearZ
    /* 0x1F8 */ s32 z[3];
    /* 0x204 */ u32 unk204; // the clip ratio, kept over rtpt (which writes IR0)
    /* 0x208 */ u8 unk208[4];
    /* 0x20C */ u32 unk20C; // the colours of the two clipped corners, from dpcs
    /* 0x210 */ u32 unk210;
    /* 0x214 */ u32 unk214;
} SubmarDrawWork;

extern s16 D_800AD468[4]; // added to the column and row of D_800AE8D0: x0, x1, y0, y1
extern u32 D_800AEAE0;
extern u32 D_800AEAE4[17];
extern s32 D_800AEB28;
extern s32 D_800AEB2C;
extern LINE_F3 D_800C5F4C[2][0x1000]; // one buffer per frame
extern POLY_G3 D_8011E96C[2][0x6CC];  // one buffer per frame

void func_800ACA40(SubmarVertex* a, SubmarVertex* b, SubmarVertex* c);
// The next quad uses the right corners as the new left corners.
// The final grid read reaches the first line packet's y1 field on the PS1.
#define SUBMAR_NEXT_QUAD()                                                                                             \
    do {                                                                                                               \
        s32 leftX, rightX;                                                                                             \
        do {                                                                                                           \
            s32 first, second;                                                                                         \
            do {                                                                                                       \
                first = *(s32*)&w->v[1].pos;                                                                           \
                second = *(s32*)&w->v[3].pos;                                                                          \
            } while (0);                                                                                               \
            *(s32*)&w->v[0].pos = first;                                                                               \
            leftX = (s16)first + 0x40;                                                                                 \
            *(s32*)&w->v[2].pos = second;                                                                              \
            rightX = (s16)second;                                                                                      \
        } while (0);                                                                                                   \
        w->v[1].pos.vx = leftX;                                                                                        \
        w->v[1].pos.vy = height[1];                                                                                    \
        w->v[3].pos.vx = rightX + 0x40;                                                                                \
        height[1] = w->v[3].pos.vy = cell[1].unkE;                                                                     \
        cell++;                                                                                                        \
        height++;                                                                                                      \
    } while (0)

void func_800AC2FC(void) {
    SubmarDrawWork* work = (SubmarDrawWork*)0x1F800000;
    // The pinned loop base and its tied asm preserve the scratchpad load forms.
    GTE_WORK_LOCAL(SubmarDrawWork*, w, 16);
    SubmarCell* cell;
    s16* height;
    LINE_F3* line;
    POLY_G3* poly;
    u_long* ot;
    s16 row;
    s16 col;
    s16 frontZ;
    s16 backZ;
    s32 resultFar, xy0Far, xy1Far, xy2Far, z0Far, z2Far;
    LINE_F3* lineFar;
    u_long* otFar;
    s32 j;
    s32 i;
    u32 y;
    u32 x;
    s32 lo;
    s32 hi;
    s32 xy;
    s32 flag;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 opz;
    u32 value, color, component;
    u32 c0;
    u32 c1;

    work->prim = D_8011E96C[D_800AD3B8];
    work->line = D_800C5F4C[D_800AD3B8];
    work->ot = D_801B730C[D_800AD3B8];
    work->lineCode = D_800AEAE0 | 0x4A000000;
    work->code = D_800AEB30 ? 0x32000000 : 0x30000000;
    row = (0x7E0 - D_800AE8D0.unk88.vz) / 64;
    col = (D_800AE8D0.unk88.vx + 0x7E0) / 64;
    work->y0 = row + (u16)D_800AD468[2];
    if (work->y0 >= 0x40) {
        work->y0 = 0x3F;
    }
    if (work->y0 < 0) {
        work->y0 = 0;
    }
    work->y1 = row + (u16)D_800AD468[3];
    if (work->y1 >= 0x40) {
        work->y1 = 0x3F;
    }
    if (work->y1 < 0) {
        work->y1 = 0;
    }
    work->x0 = col + (u16)D_800AD468[0];
    if (work->x0 >= 0x40) {
        work->x0 = 0x40;
    }
    if (work->x0 < 0) {
        work->x0 = 0;
    }
    work->x1 = col + (u16)D_800AD468[1];
    if (work->x1 >= 0x40) {
        work->x1 = 0x40;
    }
    if (work->x1 < 0) {
        work->x1 = 0;
    }
    for (i = 0; i < 17; i++) {
        work->colors[i] = D_800AEAE4[i];
    }
    for (j = 0; j < 64; j++) {
        work->heights[j] = D_800B5F4C[j].unkE;
    }
    do {
        work->nearZ = *(s32*)D_800AD40C / 2;
    } while (0);
    y = 1;
    cell = &D_800B5F4C[64];
    work->v[0].pos.vz = 0x7E0;
    work->v[1].pos.vz = 0x7E0;
    work->v[2].pos.vz = 0x7A0;
    work->v[3].pos.vz = 0x7A0;
    w = work;
    for (; y < 64; y++) {
        height = &w->heights[1];
        w->v[0].pos.vx = -0x7E0;
        w->v[2].pos.vx = -0x7E0;
        w->v[1].pos.vx = -0x7A0;
        w->v[3].pos.vx = -0x7A0;
        c0 = (u16)w->heights[0];
        c1 = (u16)w->heights[1];
        w->v[0].pos.vy = c0;
        w->v[1].pos.vy = c1;
        c0 = (u16)cell[0].unkE;
        c1 = (u16)cell[1].unkE;
        cell++;
        w->v[2].pos.vy = c0;
        w->heights[0] = c0;
        w->v[3].pos.vy = c1;
        w->heights[1] = c1;
        for (x = 1; x < 64; x++) {
            __asm__("" : "=r"(w) : "0"(w));
            gte_ldv3_lw(w, 0xB4, 0xC0, 0xCC);
            lo = w->y0;
            hi = w->y1;
            if (y >= lo && y <= hi && (lo = w->x0, hi = w->x1, x >= lo && x <= hi)) {
                gte_rtpt_b();
                do {
                    u32 left, right;
                    do {
                        left = (u16)w->v[0].pos.vy;
                        right = (u16)w->v[1].pos.vy;
                    } while (0);
                    left = w->colors[left >> 6];
                    right = w->colors[right >> 6];
                    w->v[0].color = left;
                    w->v[1].color = right;
                } while (0);
                do {
                    u32 left, right;
                    do {
                        left = (u16)w->v[2].pos.vy;
                        right = (u16)w->v[3].pos.vy;
                    } while (0);
                    left = w->colors[left >> 6];
                    right = w->colors[right >> 6];
                    w->v[2].color = left;
                    w->v[3].color = right;
                } while (0);
                gte_stFLAG(flag);
                gte_stSZ1(z0);
                gte_stSZ2(z1);
                gte_stSZ3(z2);
                gte_stSXY0(xy0);
                gte_stSXY1(xy1);
                gte_stSXY2(xy2);
                gte_nclip_b();
                line = w->line;
                xy = w->lineCode;
                w->flag = flag;
                *(u32*)&line->r0 = xy;
                *(u32*)&line->x0 = xy2;
                *(u32*)&line->x1 = xy0;
                *(u32*)&line->x2 = xy1;
                w->sxy[0] = xy0;
                gte_readMAC0(opz);
                if (opz > 0) {
                    if (z0 < z1) {
                        z0 = z1;
                    }
                    if (z0 < z2) {
                        z0 = z2;
                    }
                    z0 >>= 2;
                    w->otz = z0;
                    line->pad = 0x55555555;
                    if (z0 < 0x600) {
                        w->sxy[1] = xy1;
                        w->sxy[2] = xy2;
                        if (w->flag >= 0) {
                            do {
                                ot = OT_ENTRY(w->ot, w->otz);
                                poly = (POLY_G3*)w->line;
#ifdef PLATFORM_PSYZ
                                SUBMAR_ADD_PRIM(ot, poly, 5);
#else
                                *(u32*)poly = ((*ot << 8) >> 8) | 0x05000000;
                                *ot = ((u32)poly << 8) >> 8;
#endif
                                poly = (POLY_G3*)((LINE_F3*)poly + 1);
                                w->line = (LINE_F3*)poly;
                            } while (0);
                            poly = w->prim;
                            value = w->code;
                            color = w->v[0].color;
                            component = w->v[1].color;
                            value |= color;
                            color = w->sxy[0];
                            *(u32*)&poly->r0 = value;
                            *(u32*)&poly->r1 = component;
                            *(u32*)&poly->x0 = color;
                            value = w->sxy[1];
                            color = w->v[2].color;
                            component = w->sxy[2];
                            *(u32*)&poly->x1 = value;
                            *(u32*)&poly->r2 = color;
                            *(u32*)&poly->x2 = component;
#ifdef PLATFORM_PSYZ
                            SUBMAR_ADD_PRIM(ot, poly, 6);
#else
                            *(u32*)poly = ((*ot << 8) >> 8) | 0x06000000;
                            *ot = ((u32)poly << 8) >> 8;
#endif
                            poly++;
                            w->prim = poly;
                        } else {
                            func_800ACA40(&w->v[0], &w->v[1], &w->v[2]);
                        }
                        func_800ACA40(&w->v[1], &w->v[3], &w->v[2]);
                    }
                } else {
                    func_800ACA40(&w->v[1], &w->v[3], &w->v[2]);
                }
                SUBMAR_NEXT_QUAD();
            } else {
                gte_rtpt_b();
                SUBMAR_NEXT_QUAD();
                gte_stFLAG(resultFar);
                lineFar = w->line;
                if (resultFar >= 0) {
                    gte_stSXY0(xy0Far);
                    gte_stSXY1(xy1Far);
                    gte_stSXY2(xy2Far);
                    gte_stSZ1(z0Far);
                    gte_stSZ2(resultFar);
                    gte_stSZ3(z2Far);
                    gte_nclip_b();
                    *(u32*)&lineFar->r0 = w->lineCode;
                    *(u32*)&lineFar->x0 = xy2Far;
                    *(u32*)&lineFar->x1 = xy0Far;
                    *(u32*)&lineFar->x2 = xy1Far;
                    if (z0Far < resultFar) {
                        z0Far = resultFar;
                    }
                    if (z0Far < z2Far) {
                        z0Far = z2Far;
                    }
                    z0Far >>= 2;
                    if (z0Far < 0x600) {
                        gte_stMAC0(resultFar);
                        lineFar->pad = 0x55555555;
                        if (resultFar > 0) {
                            otFar = OT_ENTRY(w->ot, z0Far);
#ifdef PLATFORM_PSYZ
                            SUBMAR_ADD_PRIM(otFar, lineFar, 5);
#else
                            *(u32*)lineFar = ((*otFar << 8) >> 8) | 0x05000000;
                            *otFar = ((u32)lineFar << 8) >> 8;
#endif
                            lineFar++;
                            w->line = lineFar;
                        }
                    }
                }
            }
        }
        frontZ = w->v[0].pos.vz - 0x40;
        backZ = w->v[2].pos.vz - 0x40;
        w->v[0].pos.vz = frontZ;
        w->v[1].pos.vz = frontZ;
        w->v[2].pos.vz = backZ;
        w->v[3].pos.vz = backZ;
    }
    D_800AEB28 = ((u32)w->prim - (u32)D_8011E96C[D_800AD3B8]) / sizeof(POLY_G3);
    D_800AEB2C = (u32)w->line - (u32)D_800C5F4C[D_800AD3B8];
}
