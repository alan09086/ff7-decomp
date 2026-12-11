//! PSYQ=3.3
#include <game.h>
#include <psxsdk/inline_c.h>

extern s16 D_8012C754[3];

extern s16 D_8012C4DC;
void func_800AE384(void);

extern RECT D_8012AF44;
extern s16 D_8012C4AC;
extern s16 D_8012C4B0;
extern s32 D_8012C538;
extern s32 D_8012C534;
extern u16 D_8012C51C;
extern u_long D_8012A73C[512];
extern u16 D_8012C3BC[2];

// A 32-byte entry in the unit-kind table of CONDOR_DATA.
typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03[2];
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08[24];
} CondorKind;

// The condor minigame's unit record. Only the fields reached so far are named;
// the gaps stay as filler so every later offset keeps its place.
typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u16 timer;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 width;
    /* 0x23 */ u8 height;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u8 state;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 unk2F;
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u16 unk34;
    /* 0x36 */ u16 unk36;
    /* 0x38 */ u16 unk38;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 unk3B;
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 unk3D;
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 unk42;
    /* 0x43 */ u8 unk43;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u16 unk4C;
    /* 0x4E */ u8 unk4E[2];
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ u16 unk54;
    /* 0x56 */ u8 unk56[2];
    /* 0x58 */ u16 unk58;
    /* 0x5A */ u16 unk5A;
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 unk5E[2];
    /* 0x60 */ u16 unk60;
    /* 0x62 */ u16 unk62;
    /* 0x64 */ u16 unk64;
    /* 0x66 */ u8 unk66[2];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ u8 unk74[4];
} CondorUnit;

// The x/y pair the spawn helpers take.
typedef struct {
    /* 0x0 */ u16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} CondorPoint;

// What the pending-spawn pointer at D_800BE8BC refers to.
typedef struct {
    /* 0x0 */ u8 kind;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u8 unk6;
    /* 0x7 */ u8 unk7;
} CondorSpawn;

// A run of sprites in the draw buffers: where it starts and how many it holds.
typedef struct {
    /* 0x00 */ u16 first;
    /* 0x02 */ u16 columns;
    /* 0x04 */ u16 rows;
    /* 0x06 */ u16 x;
    /* 0x08 */ u16 y;
    /* 0x0A */ u8 unk0A[2];
    /* 0x0C */ u16* origin;
    /* 0x10 */ DR_MODE drawMode;
} CondorSpriteRun;

// A mode and a quad for each draw buffer.
typedef struct {
    DR_MODE mode;
    POLY_F4 poly[2];
} CondorQuad;

// A draw offset command and the position passed to SetDrawOffset.
typedef struct {
    DR_OFFSET command;
    s16 position[2];
} CondorDrawOffset;

// One of the two draw buffers. They sit back to back at D_8011CBBC and end where
// the pointer to the live one starts (D_80129F34). Retail reaches the sprite
// list as D_80120C2C and the byte after it as D_80121EF0.
typedef struct {
    /* 0x0000 */ DRAWENV draw;
    /* 0x005C */ DISPENV disp;
#ifdef PLATFORM_PSYZ
    // The ordering table, 4096 entries from unk0070 to ot[1]: a PSY-Z entry
    // is 8 bytes, so natively each part is an array of entries.
    OT_TYPE unk0070;
    OT_TYPE unk0074[0xFFD];
    OT_TYPE ot[2];
#else
    /* 0x0070 */ u_long unk0070;
    /* 0x0074 */ u8 unk0074[0x3FF4];
    /* 0x4068 */ u_long ot[2];
#endif
    /* 0x4070 */ SPRT_16 sprites[300];
    /* 0x5330 */ SPRT_16 unk5330[294];
    /* 0x6590 */ DR_MODE tileModes[8];
    /* 0x65F0 */ DR_MODE drawMode;
    /* 0x65FC */ u8 unk65FC[0xC];
    /* 0x6608 */ CondorDrawOffset offsets[6];
    /* 0x6668 */ u8 unk6668[0x120];
    /* 0x6788 */ CondorQuad quad;
    /* 0x67C4 */ SVECTOR quadVertex[4];
    /* 0x67E4 */ POLY_F3 zoneFill[4];
    /* 0x6834 */ POLY_FT4 marks[8];
    /* 0x6974 */ POLY_FT4 unk6974;
    /* 0x699C */ TILE fade;
    /* 0x69AC */ u8 unk69AC[0x10];
} CondorDrawBuffer;

// The minigame's data file sits at a fixed address. Its first word is the offset
// of the unit-kind table, which has 32 bytes per kind: width at 0xD, height at
// 0xE. A literal and not a symbol, because retail shares one `lui` between the
// load and the add.
#define CONDOR_DATA ((u16*)0x80180000)

// The digit glyphs of the data file: 8 rows of 32 words, one word per digit.
#define CONDOR_DIGITS ((s32 (*)[32])0x80198880)

// A region of the map, 0x4C bytes. Only the bounding box and the two words after
// it are reached so far.
typedef struct {
    /* 0x00 */ SVECTOR vertex[4];
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ SVECTOR unk28;
    /* 0x30 */ SVECTOR unk30;
    /* 0x38 */ SVECTOR unk38;
    /* 0x40 */ s16 left;
    /* 0x42 */ s16 right;
    /* 0x44 */ s16 top;
    /* 0x46 */ s16 bottom;
    /* 0x48 */ u16 unk48;
    /* 0x4A */ u16 unk4A;
} CondorZone;

// A timed sprite: the run at D_8010BB94[59 + n] follows it. The top bit of the
// timer picks the palette row.
typedef struct {
    /* 0x0 */ s16 timer;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ u16 x;
    /* 0x6 */ u16 y;
} CondorTimedSprite;

// One of eight marks left on the map, 0x10 bytes. `unk8` is 0xFF while free.
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u8 unk6[2];
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    /* 0xA */ u8 unkA;
    /* 0xB */ u8 unkB;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD[3];
} CondorMark;

// A vertex of the model data, six bytes.
typedef struct {
    /* 0x0 */ s16 vx;
    /* 0x2 */ s16 vy;
    /* 0x4 */ s16 vz;
} CondorVertex;

// A block of the 3D model list at D_8012C368, 0x68 bytes: one textured triangle
// for each of the two draw buffers, then data not reached yet.
typedef struct {
    /* 0x00 */ POLY_GT3 poly[2];
    /* 0x50 */ SVECTOR vertex[3];
} CondorTriangles;

// A model's triangle list, 52 blocks at most. D_80107C28 holds three of them.
typedef struct {
    /* 0x0 */ s32 count;
    /* 0x4 */ CondorTriangles triangles[52];
} CondorModel;

// Which triangle list a model slot draws, and how many of its blocks are in use.
typedef struct {
    /* 0x0 */ CondorTriangles* triangles;
    /* 0x4 */ s16 count;
} CondorModelSlot;

// A triangle of the model data, 12 bytes: its last three are vertex numbers.
typedef struct {
    /* 0x0 */ u8 unk0[9];
    /* 0x9 */ u8 vertex[3];
} CondorFace;

// What the overlap scans record: the unit that was hit. The second word is not
// reached yet.
typedef struct {
    /* 0x0 */ CondorUnit* unit;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} CondorHit;

// A block of the shaded model lists at D_800C0990, 0x50 bytes: one triangle for
// each of the two draw buffers, then its three vertices.
typedef struct {
    /* 0x00 */ POLY_G3 poly[2];
    /* 0x38 */ SVECTOR vertex[3];
} CondorShadedTriangles;

// A shaded model's triangle list, 52 blocks at most.
typedef struct {
    /* 0x0 */ s32 count;
    /* 0x4 */ CondorShadedTriangles triangles[52];
} CondorShadedModel;

// A shaded model that is drawn this frame: its triangle list, its faces in the
// model data and how many there are. The top bit of the count marks a model
// that is drawn in one shade.
typedef struct {
    /* 0x0 */ CondorShadedTriangles* triangles;
    /* 0x4 */ CondorFace* faces;
    /* 0x8 */ s16 count;
} CondorShadedSlot;

// A selected unit's moving position and the position restored afterwards.
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ SVECTOR savedPosition;
    /* 0x10 */ SVECTOR target;
    /* 0x18 */ CondorUnit* unit;
    /* 0x1C */ u8 unk1C[2];
    /* 0x1E */ s16 index;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ u16 angle;
    /* 0x24 */ u16 dx;
    /* 0x26 */ u16 dy;
    /* 0x28 */ u8 fractionX;
    /* 0x29 */ u8 fractionY;
    /* 0x2A */ u8 unk2A[2];
} CondorSelection;

extern CondorSelection D_8012BA88[];
extern s16 D_8012C008;
extern s16 D_8012C00C;
extern s16 D_8012C014;
extern u16 D_8012C018;
extern s32 D_8012C398;
extern s32 D_8012C39C;
void func_800A73AC(s32 x0, s32 y0, s32 x1, s32 y1);

extern CondorShadedModel D_800C0990[];
#ifdef PLATFORM_PSYZ
// A primitive is larger natively, so the native build defines these three
// (tools/native/native-mini.py) and needs their sizes: 70 shaded models (the
// setup loop of func_800B18E0 sets 70 rows), three models (D_8010BB94 follows
// them) and sprite runs up to 59 + 15 (the timed sprites).
extern CondorShadedModel D_800C0990[70];
extern CondorModel D_80107C28[3];
extern CondorSpriteRun D_8010BB94[75];
#endif
extern CondorShadedSlot D_8012C01C[];
extern s32 D_8012C364;
extern s16 D_8012C4C8;

// The file table condor loads its pieces from, a flat pair per entry: sector
// then length. Flat rather than a struct because retail computes the two
// element addresses separately off one base, which is what two indices into one
// array gives and what a struct does not: a struct shares `&files[index]`.
extern int D_800BE7D8[];
extern CondorSpriteRun D_8010BB94[];
extern CondorHit D_8012B75C[];
extern CondorDrawBuffer D_8011CBBC[2];
extern CondorDrawBuffer* D_80129F34;
extern s16 D_8012C498;
extern s16 D_8012C424;
extern s16 D_8012C428;
extern s16 D_8012C42C;
extern s16 D_8012C4BC;
extern CondorSpawn* D_800BE8BC;
extern CondorUnit D_800BE8C0[];
// Units 67 to 69 of D_800BE8C0, as an object of their own (see func_800B1620).
extern CondorUnit D_800C0828[3];
extern s16 D_8012C41C;
extern s32 D_8012C524;
extern s32 D_8012C528;
extern s32 D_8012C3E8;
extern s32 D_8012C3FC;
extern s32 D_8012C508;
extern s32 D_8012C50C;
extern s32 D_8012C510;
extern s32 D_8012C3F0;
extern s16 D_8012C47C;
extern s16 D_8012C480;
extern s16 D_8012C484;
extern s16 D_8012C488;
extern s16 D_8012C430;
extern u32 D_8012C53C;
extern s16 D_8012C5CC;
extern s32 D_8012C3EC;
extern s32 D_8012C3A4[];
extern s32 D_8012C3AC[];
extern s16 D_8012C40C;
extern s16 D_8012AF54;
extern s32 D_8012AF5C[];
extern RECT D_8012AF3C;
extern s16 D_8012AF58;
extern s32 D_80188008;
extern s32 D_80188010;
extern s32 D_8012C404;
extern s16 D_8012C4E4;
extern s16 D_8012C4F0;
extern s16 D_8012C4F4;
extern s16 D_8012C4F8;
extern s16 D_8012C4FC;
extern u16 D_8012C388;
extern s32 D_8012C530;
extern s16 D_8012C5C0;
extern s16 D_8012B85C;
extern u16 D_80180000[];
extern s32 D_8012C544;
extern s32 D_8012C548;
extern u8 D_8012C56C;
extern u8 D_8012C570;
extern u8 D_8012C574;
extern u8 D_8012C578;
extern u8 D_8012C57C;
extern s16 D_8012C010;
extern u8 D_8012C420;
extern u8 D_8012C58C;
extern u8 D_8012C590;
extern SVECTOR D_8012C594;
extern SVECTOR D_8012C59C;
extern u8 D_8012C760[24];
extern CondorZone D_8010C33C[];
extern s32 D_8012C518;
extern s16 D_8012C4C0;
extern s16 D_8012C4C4;
extern s16 D_8012C4E0;
extern u16 D_8012C5C4;
extern u16 D_8012C434;
extern u16 D_8012C438;
extern CondorModelSlot D_8012C368[];
extern CondorModel D_80107C28[];
extern s16 D_8012C5D0;
extern s16 D_8012C4B8;
extern CondorTimedSprite D_8012C5FC[16];
extern CondorMark D_8011CB3C[8];

// Still INCLUDE_ASM. Declared because GCC 2.x compiles an undeclared call as
// implicit int without saying anything, and the object comes out wrong.
u32 func_800AC498(CondorUnit* unit);
void func_800ABE54(CondorUnit* unit);
s16 func_800AC72C(CondorUnit* unit, CondorSpawn* spawn, s32 slot, s16* pos);
s16 func_800AC5C0(s16 kind, CondorPoint* at);
s16 func_800B0604(CondorUnit* unit, s32 kind);
s16 func_800A8004(CondorUnit* unit);
void func_800B332C(CondorUnit* unit);
void func_800B3A48(CondorUnit* unit, s32 arg1);
void func_800B42AC(CondorUnit* unit);
void func_800B4720();
void func_800B3644(CondorUnit* unit);
void func_800B7630(void);
void func_800A2D68(void);
void func_800B5BDC(CondorUnit* unit);
void func_800B6758(CondorUnit* unit);
s16 func_800B64EC(CondorUnit* unit);
s16 func_800B636C(CondorUnit* unit);
void func_800B37B8(CondorUnit* unit);
void func_800B47C8(CondorUnit* unit, s32 index);
void func_800AB71C(s32 pad, s32* pos);
void func_800B7638(void);
void func_800A427C(void);
void func_800AB5BC(void);
s16 CondorUnitIsActive(CondorUnit* unit);
s32 func_800A93A0(void);
s16 func_800A2068(CondorUnit* self, s16 first, s16 end);
void func_800AF08C(CondorUnit* unit);
void func_800A2414(CondorUnit* self, s16 first, s16 end);
void func_800AD578(s32 index);
s16 func_800A1EEC(s32* pos);
void func_800A71D8(void);
void func_800A8D08(void);
void func_800AD32C(CondorUnit* unit);
s32 func_800AF278(CondorUnit* unit);
s32 func_800AFD74(CondorUnit* unit);
void func_800B21A8(u8* src, CondorZone* zones);
#ifdef PLATFORM_PSYZ
// The PS1 build calls it with no prototype; the native compiler rejects a u8
// parameter after an implicit declaration.
s32 func_800B17A0(CondorUnit* src, u8 kind);
#endif
void CondorLoadFile(s32 index, s32 arg1, u_long* dst);
void CondorLoadFileLzs(s32 index, s32 arg1, u_long* dst);
s32 func_800B5678(CondorUnit* unit);
s16 func_800B4EFC(CondorUnit* unit);
extern s16 D_8012C414;
extern s16 D_8012C464;
extern u16 D_8012C5B4;
extern u16 D_8012C5B8;
extern s32 D_80188004;
s16 func_800AD73C(void);
extern s16 D_8012C490;
extern s16 D_8012C494;
extern s32 D_8012C52C;
void CondorUnitTickTimer(CondorUnit* unit);
void func_800B3494(CondorUnit* unit, s32 arg1);
void func_800B34F8(CondorUnit* unit, s32 index);
void func_800B5A50(CondorUnit* unit);
void func_800B5E38(CondorUnit* unit);
void func_800A2CB4(u16 run, u16 row);
void func_800ABC18(CondorUnit* unit, s16 index);
s16 func_800A224C(CondorUnit* self, s16 first, s16 end);
s16 func_800B5EF4(CondorUnit* unit, s32 index);
void func_800A2B40(u16 run, u16 x, s16 y);
s16 func_800A698C(s32 first, s32 second);
void func_800AC1A8(CondorUnit* unit);
s16 func_800A7E20(CondorZone* zone, s16 x, s16 y);
s16 func_800A7BF4(SVECTOR* from, SVECTOR* to);
void func_800B6688(CondorUnit* unit);
void func_800B6900(CondorUnit* unit);
void func_800B69C4(CondorUnit* unit);

// Rodata of condor is placed from this file (`.rodata` in config/us.yaml). A jump
// table moves into the `.s` file of the function that uses it. A constant block
// does not: splat writes its `D_*.s` file only for a name it finds in an
// INCLUDE_RODATA line here. Each line sits right above the function that reads the
// block, because rodata order follows function order. When that function becomes
// C, it emits the block itself and the line goes.

extern u16 D_8012C4CC;
extern u16 D_8012C4D0;
extern s16 D_8012C4D4;
extern s16 D_8012C4D8;

// The scale word at D_8012C388, read as 32 bits.
static inline s32 CondorScaleValue(void) { return *(s32*)&D_8012C388; }

// Adds one flat quad of the draw buffer to the order table. Its corners go
// through a matrix scaled by D_8012C388 and moved to D_8012C4CC, D_8012C4D0.
void func_800A037C(OT_TYPE* ot, s32 buffer) {
    SVECTOR rotation;
    SVECTOR position;
    VECTOR scale;
    MATRIX matrix;
    long flag;
    long p;
    long otz;
    CondorDrawBuffer* draw;
    s16 right;
    s16 bottom;
    s16 depth;
    CondorQuad* mode;
    POLY_F4* quad;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    position.vx = D_8012C4CC - 0x100;
    position.vy = D_8012C4D0 - 0x200;
    position.vz = 0;
    scale.vx = CondorScaleValue();
    scale.vy = CondorScaleValue();
    scale.vz = CondorScaleValue();
    PushMatrix();
    draw = D_80129F34;
    right = D_8012C4D4 * 2;
    bottom = D_8012C4D8 * 2;
    depth = CondorScaleValue() * 2;
    draw->quadVertex[2].vx = -0x20;
    draw->quadVertex[0].vx = -0x20;
    draw->quadVertex[3].vx = right;
    draw->quadVertex[1].vx = right;
    draw->quadVertex[1].vy = -8;
    draw->quadVertex[0].vy = -8;
    draw->quadVertex[3].vy = bottom;
    draw->quadVertex[2].vy = bottom;
    draw->quadVertex[3].vz = depth;
    draw->quadVertex[2].vz = depth;
    draw->quadVertex[1].vz = depth;
    draw->quadVertex[0].vz = depth;
    RotMatrix(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    RotTrans(&position, (VECTOR*)&matrix.t, &flag);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    mode = &draw->quad;
    quad = &mode->poly[buffer];
    RotAverageNclip4(&draw->quadVertex[0], &draw->quadVertex[1], &draw->quadVertex[2], &draw->quadVertex[3],
                     (long*)&quad->x0, (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3, &p, &otz, &flag);
    AddPrim(OT_ENTRY(ot, otz), quad);
    AddPrim(OT_ENTRY(ot, otz), mode);
    PopMatrix();
}

// What the shaded-model draw keeps in the scratchpad.
typedef struct {
    /* 0x0 */ OT_TYPE* ot;
    /* 0x4 */ s32 clip;
    /* 0x8 */ s32 depth;
} CondorScratch;
#ifndef PLATFORM_PSYZ
void MulRotMatrix(MATRIX* matrix);
#endif

// Transforms one shaded model with the current GTE matrices and adds its
// front-facing triangles to the order table. Returns the last depth.
static inline u32 CondorDrawShadedModel(OT_TYPE* ot, s32 buffer, s32 index) {
    CondorShadedModel* model;
    CondorShadedTriangles* triangle;
    POLY_G3* poly;
    s32 i;
    u8 count;
    CondorScratch* scratch = (CondorScratch*)0x1F800000;

    model = &D_800C0990[index];
    triangle = model->triangles;
    scratch->ot = ot;
    count = *(u8*)&model->count;
    for (i = 0; i < count; i++, triangle++) {
        poly = &triangle->poly[buffer];
        gte_ldv3(&triangle->vertex[0], &triangle->vertex[1], &triangle->vertex[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&scratch->clip);
        if (scratch->clip > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_avsz3();
            gte_stotz(&scratch->depth);
            addPrim(OT_ENTRY(scratch->ot, scratch->depth), poly);
        }
    }
    return scratch->depth;
}

extern u16 D_8012C440;
extern u16 D_8012C444;
extern u16 D_8012C434;
extern s16 D_8012C494;
extern s32 D_8012C3EC;
extern SVECTOR D_8012C6E4;
extern SVECTOR D_8012C6DC;
extern s32 D_8012C6EC[3];
void func_800A037C(OT_TYPE* ot, s32 buffer);
#ifndef PLATFORM_PSYZ
void MulRotMatrix(MATRIX* matrix);
long RotAverageNclip3(
    SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, long* sxy0, long* sxy1, long* sxy2, long* p, long* otz, long* flag);
#endif

// Transforms the triangles of one model list of D_80107C28 with the current
// GTE matrices and adds the front-facing ones to the order table. Its own
// p, otz and flag give retail's stack layout.
static inline void CondorDrawModel(OT_TYPE* ot, s32 buffer, s32 model) {
    CondorTriangles* triangle;
    POLY_GT3* poly;
    long p;
    long otz;
    long flag;
    s32 i;
    s32 count;

    triangle = D_80107C28[model].triangles;
    count = *(u8*)&D_80107C28[model].count;
    for (i = 0; i < count; i++, triangle++) {
        poly = &triangle->poly[buffer];
        if (RotAverageNclip3(&triangle->vertex[0], &triangle->vertex[1], &triangle->vertex[2], (long*)&poly->x0,
                             (long*)&poly->x1, (long*)&poly->x2, &p, &otz, &flag) > 0) {
            AddPrim(OT_ENTRY(ot, otz), poly);
        }
    }
}

// baseMatrix is never set, as in retail, which passes whatever $s1 holds.
void func_800A0548(OT_TYPE* ot, s32 buffer) {
    MATRIX rotation;
    MATRIX scaled;
    SVECTOR angle;
    SVECTOR zero;
    SVECTOR unused;
    long matrixFlag[2];
    MATRIX* baseMatrix;
    MATRIX* rotationMatrix;
    MATRIX* scaledMatrix;
    CondorUnit* unit;
    s16 index;
#ifdef PLATFORM_PSYZ
    MATRIX base; // natively the pointer gets an object: an unset one points anywhere
#endif

    PushMatrix();
#ifdef PLATFORM_PSYZ
    baseMatrix = &base; // never set on the PS1, which writes through a register the caller left
#endif
    rotationMatrix = &rotation;
    scaledMatrix = &scaled;
    D_8012C6DC.vx = 0;
    D_8012C6DC.vy = 0;
    D_8012C6DC.vz = 0;
    D_8012C6E4.vx = 0;
    D_8012C6E4.vy = 0;
    D_8012C6E4.vz = 0;
    D_8012C6EC[0] = 0;
    D_8012C6EC[1] = 0;
    D_8012C6EC[2] = 0;
    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    zero.vx = 0;
    zero.vy = 0;
    zero.vz = 0;
    RotMatrix(&D_8012C6DC, baseMatrix);
    TransMatrix(baseMatrix, (VECTOR*)D_8012C6EC);
    SetRotMatrix(baseMatrix);
    SetTransMatrix(baseMatrix);
    index = 0;
    for (unit = D_800BE8C0; index < 40; unit++, index++) {
        long* transformFlags = matrixFlag;
        if (unit->flags != 0 && unit->unk4A <= D_8012C444 + 240 && unit->unk4A >= D_8012C444 &&
            unit->unk48 <= D_8012C440 + 320 && unit->unk48 >= D_8012C434) {
            PushMatrix();
            angle.vy = unit->unk36;
            RotMatrix((SVECTOR*)&unit->unk60, rotationMatrix);
            gte_ldv0(&unit->unk50);
            gte_rt();
            gte_stlvnl(rotationMatrix->t);
            gte_stflg(transformFlags);
            gte_SetRotMatrix(rotationMatrix);
            gte_SetTransMatrix(rotationMatrix);
            RotMatrix(&angle, scaledMatrix);
            MulRotMatrix(scaledMatrix);
            ScaleMatrix(scaledMatrix, (VECTOR*)&unit->unk68);
            gte_ldv0(&zero);
            gte_rt();
            gte_stlvnl(scaledMatrix->t);
            gte_stflg(transformFlags);
            gte_SetRotMatrix(scaledMatrix);
            gte_SetTransMatrix(scaledMatrix);
            if (unit->unk05 != 0 && D_8012C494 == index) {
                CondorDrawModel(ot, buffer, 0);
            } else {
                CondorDrawShadedModel(ot, buffer, index);
            }
            PopMatrix();
        }
    }
    for (index = 40; index < 52; index++) {
        unit = &D_800BE8C0[index];
        if (unit->flags != 0) {
            PushMatrix();
            angle.vy = unit->unk36;
            RotMatrix((SVECTOR*)&unit->unk60, rotationMatrix);
            gte_ldv0(&unit->unk50);
            gte_rt();
            gte_stlvnl(rotationMatrix->t);
            gte_stflg(matrixFlag);
            gte_SetRotMatrix(rotationMatrix);
            gte_SetTransMatrix(rotationMatrix);
            RotMatrix(&angle, scaledMatrix);
            MulRotMatrix(scaledMatrix);
            ScaleMatrix(scaledMatrix, (VECTOR*)&unit->unk68);
            gte_ldv0(&zero);
            gte_rt();
            gte_stlvnl(scaledMatrix->t);
            gte_stflg(matrixFlag);
            gte_SetRotMatrix(scaledMatrix);
            gte_SetTransMatrix(scaledMatrix);
            CondorDrawShadedModel(ot, buffer, index);
            PopMatrix();
        }
    }
    for (index = 67; index < 70; index++) {
        long* transformFlags = matrixFlag;
        unit = &D_800BE8C0[index];
        if (unit->flags != 0) {
            PushMatrix();
            angle.vy = unit->unk36;
            RotMatrix((SVECTOR*)&unit->unk60, rotationMatrix);
            gte_ldv0(&unit->unk50);
            gte_rt();
            gte_stlvnl(rotationMatrix->t);
            gte_stflg(transformFlags);
            gte_SetRotMatrix(rotationMatrix);
            gte_SetTransMatrix(rotationMatrix);
            RotMatrix(&angle, scaledMatrix);
            MulRotMatrix(scaledMatrix);
            ScaleMatrix(scaledMatrix, (VECTOR*)&unit->unk68);
            gte_ldv0(&zero);
            gte_rt();
            gte_stlvnl(scaledMatrix->t);
            gte_stflg(transformFlags);
            gte_SetRotMatrix(scaledMatrix);
            gte_SetTransMatrix(scaledMatrix);
            switch (index) {
            case 68:
                CondorDrawModel(ot, buffer, 1);
                break;
            case 67:
                CondorDrawModel(ot, buffer, 2);
                break;
            default:
                CondorDrawShadedModel(ot, buffer, index);
                break;
            }
            PopMatrix();
        }
    }
    if (D_8012C3EC == 15) {
        func_800A037C(ot, buffer);
    }
    PopMatrix();
}

extern SVECTOR D_8012C6E4;
extern SVECTOR D_8012C6DC;
extern s32 D_8012C6EC[3];
extern SVECTOR D_8012C72C;
extern VECTOR D_8012C744;
extern MATRIX* D_8012C75C;
extern s16 D_8012C478;
extern s32 D_8012C3F0;
extern s32 D_8012C3EC;
extern u32 D_8012C540;
// Draws the unit models of the placement menu, and the selected kind's
// preview units, then the menu panel.
void func_800A115C(OT_TYPE* ot, s32 buffer) {
    MATRIX unitMatrix;
    MATRIX modelMatrix;
    SVECTOR rotation;
    SVECTOR translation;
    SVECTOR camera;
    // Per kind of selection: three entries of (shown, x, z) for units 64 to 66.
    s16 positions[27] = {
        2, 34, 21, 1, 12, 21, 0, 0, 0, 1, 12, 21, 0, 0, 0, 2, 34, 24, 0, 0, 0, 2, 34, 21, 1, 12, 24,
    };
    long flag;
    MATRIX* matrix; // never set: retail passes whatever $s1 holds
    MATRIX* unitTransform;
    MATRIX* modelTransform;
    CondorUnit* unit;
    POLY_FT4* poly;
    s16 i;
    s32 selected;
    s32 position;
    u32 depth;
#ifdef PLATFORM_PSYZ
    MATRIX base; // natively the pointer gets an object: an unset one points anywhere
#endif

    if (D_8012C3EC == 7) {
        PushMatrix();
#ifdef PLATFORM_PSYZ
        matrix = &base;
#endif
        D_8012C6DC.vx = 0;
        D_8012C6DC.vy = 0;
        D_8012C6DC.vz = 0;
        D_8012C6E4.vx = 0;
        D_8012C6E4.vy = 0;
        D_8012C6E4.vz = 0;
        D_8012C6EC[0] = 0;
        D_8012C6EC[1] = 0;
        D_8012C6EC[2] = 0;
        rotation.vx = 0;
        rotation.vy = 0;
        rotation.vz = 0;
        translation.vx = 0;
        translation.vy = 0;
        translation.vz = 0;
        RotMatrix(&D_8012C6DC, matrix);
        TransMatrix(matrix, (VECTOR*)D_8012C6EC);
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        camera.vx = 0;
        camera.vy = 0;
        camera.vz = (u16)D_8012C754[2];
        PushMatrix();
        RotMatrix(&D_8012C72C, D_8012C75C);
        ScaleMatrix(D_8012C75C, &D_8012C744);
        unitTransform = &unitMatrix;
        modelTransform = &modelMatrix;
        gte_ldv0(&camera);
        gte_rtv0tr();
        gte_stlvnl(D_8012C75C->t);
        gte_stflg(&flag);
        gte_SetRotMatrix(D_8012C75C);
        gte_SetTransMatrix(D_8012C75C);
        for (i = 52; i < 63; i++) {
            unit = &D_800BE8C0[i];
            if (unit->flags != 0) {
                PushMatrix();
                rotation.vy = unit->unk36;
                RotMatrix((SVECTOR*)&unit->unk60, unitTransform);
                gte_ldv0(&unit->unk50);
                gte_rtv0tr();
                gte_stlvnl(unitTransform->t);
                gte_stflg(&flag);
                gte_SetRotMatrix(unitTransform);
                gte_SetTransMatrix(unitTransform);
                RotMatrix(&rotation, modelTransform);
                MulRotMatrix(modelTransform);
                ScaleMatrix(modelTransform, (VECTOR*)&unit->unk68);
                gte_ldv0(&translation);
                gte_rtv0tr();
                gte_stlvnl(modelTransform->t);
                gte_stflg(&flag);
                gte_SetRotMatrix(modelTransform);
                gte_SetTransMatrix(modelTransform);
                depth = CondorDrawShadedModel(ot, buffer, i);
                if (D_8012C540 < depth) {
                    D_8012C540 = depth;
                }
                PopMatrix();
            }
        }
        PopMatrix();
        selected = 0;
        if (D_8012C478 != 0) {
            for (i = 64; i < 67; i++) {
                unit = &D_800BE8C0[i];
                position = (D_8012C478 - 1) * 9 + selected * 3;
                selected++;
                if (unit->flags != 0 && positions[position] != 0) {
                    unit->unk50 = positions[position + 1];
                    unit->unk52 = positions[position + 2];
                    PushMatrix();
                    rotation.vy = unit->unk36;
                    RotMatrix((SVECTOR*)&unit->unk60, unitTransform);
                    gte_ldv0(&unit->unk50);
                    gte_rtv0tr();
                    gte_stlvnl(unitTransform->t);
                    gte_stflg(&flag);
                    gte_SetRotMatrix(unitTransform);
                    gte_SetTransMatrix(unitTransform);
                    RotMatrix(&rotation, modelTransform);
                    MulRotMatrix(modelTransform);
                    ScaleMatrix(modelTransform, (VECTOR*)&unit->unk68);
                    gte_ldv0(&translation);
                    gte_rtv0tr();
                    gte_stlvnl(modelTransform->t);
                    gte_stflg(&flag);
                    gte_SetRotMatrix(modelTransform);
                    gte_SetTransMatrix(modelTransform);
                    CondorDrawShadedModel(ot, buffer, i);
                    PopMatrix();
                }
            }
        }
        PopMatrix();
        poly = &D_80129F34->unk6974;
        setUV4(poly, 0, 0x30, 0x5F, 0x30, 0, 0x6F, 0x5F, 0x6F);
        setXY4(poly, 0xA0, 0x88, 0xFF, 0x88, 0xA0, 0xC7, 0xFF, 0xC7);
        AddPrim(&D_80129F34->unk0070, poly);
    }
}

void func_800A1A80(void) {
    if (D_8012C498 != 0) {
        D_8012C498 -= 2;
        D_80129F34->fade.x0 = -0x60;
        D_80129F34->fade.w = 0x200;
        if (D_8012C404 == 1) {
            D_80129F34->fade.h = 0x116;
            D_80129F34->fade.y0 = 0x116;
        } else {
            D_80129F34->fade.h = D_8012C530 - 0x18A;
            D_80129F34->fade.y0 = D_8012C530 - 0x18A;
        }
        D_80129F34->fade.r0 = D_8012C498;
        D_80129F34->fade.g0 = 0;
        D_80129F34->fade.b0 = 0;
        AddPrim(D_80129F34->ot, &D_80129F34->fade);
        SetDrawMode(&D_80129F34->drawMode, 0, 0, GetTPage(0, 1, 0x340, 0), NULL);
        AddPrim(D_80129F34->ot, &D_80129F34->drawMode);
    }
}

// The outline of each zone, one list for each draw buffer.
extern LINE_F4 D_80115B3C[2][512];

#ifndef PLATFORM_PSYZ
long RotAverageNclip3(
    SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, long* sxy0, long* sxy1, long* sxy2, long* p, long* otz, long* flag);
#endif

// It draws the outline of every zone, then fills zone D_8012C3FC and its three
// neighbours.
void func_800A1B94(OT_TYPE* ot, s32 buffer) {
    long p;
    long otz;
    long flag;
    CondorDrawBuffer* draw;
    CondorZone* zone;
    LINE_F4* line;
    POLY_F3* fill;
    s32 i;
    s16 neighbour;

    line = D_80115B3C[buffer];
    zone = D_8010C33C;
    for (i = 0; i < D_8012C518; i++, zone++, line++) {
        if ((RotAverageNclip4(&zone->vertex[1], &zone->vertex[2], &zone->vertex[3], &zone->vertex[1], (long*)&line->x0,
                              (long*)&line->x1, (long*)&line->x2, (long*)&line->x3, &p, &otz, &flag) > 0) &&
            (otz > 0) && (otz < 0x1000)) {
            AddPrim(ot, line);
        }
    }
    if (D_8012C3FC != -1) {
        zone = &D_8010C33C[D_8012C3FC];
        draw = D_80129F34;
        fill = &draw->zoneFill[0];
        RotAverageNclip3(&zone->vertex[1], &zone->vertex[2], &zone->vertex[3], (long*)&fill->x0, (long*)&fill->x1,
                         (long*)&fill->x2, &p, &otz, &flag);
        AddPrim(ot, fill);
        fill = &draw->zoneFill[1];
        neighbour = D_8010C33C[D_8012C3FC].unk20;
        if (neighbour != -1) {
            zone = &D_8010C33C[neighbour];
            RotAverageNclip3(&zone->vertex[1], &zone->vertex[2], &zone->vertex[3], (long*)&fill->x0, (long*)&fill->x1,
                             (long*)&fill->x2, &p, &otz, &flag);
            AddPrim(ot, fill);
        }
        fill = &draw->zoneFill[2];
        neighbour = D_8010C33C[D_8012C3FC].unk22;
        if (neighbour != -1) {
            zone = &D_8010C33C[neighbour];
            RotAverageNclip3(&zone->vertex[1], &zone->vertex[2], &zone->vertex[3], (long*)&fill->x0, (long*)&fill->x1,
                             (long*)&fill->x2, &p, &otz, &flag);
            AddPrim(ot, fill);
        }
        fill = &draw->zoneFill[3];
        neighbour = D_8010C33C[D_8012C3FC].unk24;
        if (neighbour != -1) {
            zone = &D_8010C33C[neighbour];
            RotAverageNclip3(&zone->vertex[1], &zone->vertex[2], &zone->vertex[3], (long*)&fill->x0, (long*)&fill->x1,
                             (long*)&fill->x2, &p, &otz, &flag);
            AddPrim(ot, fill);
        }
    }
}

s16 func_800A1EEC(s32* pos) {
    CondorUnit* unit;
    s16 x;
    s16 y;
    s16 unitX;
    s16 unitY;
    s16 dx;
    s16 dy;
    s16 distX;
    s16 distY;
    s32 edge;
    s16 best;
    s16 result;
    s16 i;

    unit = D_800BE8C0;
    result = -1;
    best = 0x4000;
    D_8012B85C = 0;
    x = ((DVECTOR*)pos)->vx;
    y = ((DVECTOR*)pos)->vy;
    for (i = 0; i < 40; unit++, i++) {
        if ((unit->flags != 0) && (unit->unk05 == 0)) {
            edge = x - 13;
            unitX = unit->unk48;
            if ((edge < unitX) && (unitX < x + 13)) {
                edge = y - 10;
                unitY = unit->unk4A;
                if ((edge < unitY) && (unitY < y + 14)) {
                    dx = unitX - x;
                    D_8012B75C[D_8012B85C].unk4 = 1;
                    D_8012B75C[D_8012B85C].unit = unit;
                    D_8012B85C++;
                    distX = dx;
                    if (dx < 0) {
                        distX = -dx;
                    }
                    dy = unitY - y;
                    distY = dy;
                    if (dy < 0) {
                        distY = -dy;
                    }
                    if (distX > distY) {
                        distX = distY;
                    }
                    if (distX < best) {
                        best = distX;
                        result = i;
                    }
                }
            }
        }
    }
    return result;
}

s16 func_800A2068(CondorUnit* self, s16 first, s16 end) {
    CondorUnit* other;
    s32 width;
    s32 apart;
    s16 dx;
    s16 dy;
    s16 distX;
    s16 distY;
    s16 best;
    s16 result;
    s16 i;

    D_8012B85C = 0;
    best = 0x4000;
    result = -1;
    for (other = &D_800BE8C0[first], i = first; i < end; i++, other++) {
        if (other->flags != 0) {
            if (other->unk4A < self->unk4A) {
                apart = other->unk4A < self->unk4A - self->height;
            } else {
                apart = self->unk4A < other->unk4A - other->height;
            }
            if (!apart) {
                width = (other->width + self->width) >> 1;
                if (other->unk48 < self->unk48) {
                    apart = other->unk48 < self->unk48 - width;
                } else {
                    apart = self->unk48 < other->unk48 - width;
                }
                if (!apart && (other != self) && (other->unk05 == 0)) {
                    D_8012B75C[D_8012B85C].unit = other;
                    D_8012B75C[D_8012B85C].unk4 = i;
                    D_8012B85C++;
                    dx = other->unk48 - self->unk48;
                    distX = dx;
                    if (dx < 0) {
                        distX = -dx;
                    }
                    dy = other->unk4A - self->unk4A;
                    distY = dy;
                    if (dy < 0) {
                        distY = -dy;
                    }
                    if (distX > distY) {
                        distX = distY;
                    }
                    if (distX < best) {
                        best = distX;
                        result = i;
                    }
                }
            }
        }
    }
    return result;
}

s16 func_800A224C(CondorUnit* self, s16 first, s16 end) {
    CondorUnit* other;
    s32 width;
    s32 apart;
    s16 height;
    s16 dx;
    s16 dy;
    s16 distX;
    s16 distY;
    s16 best;
    s16 result;
    s16 i;

    best = 0x4000;
    result = -1;
    D_8012B85C = 0;
    height = self->height;
    for (other = &D_800BE8C0[first], i = first; i < end; i++, other++) {
        if (other->flags != 0) {
            if (other->unk4A < self->unk4A) {
                apart = other->unk4A < self->unk4A - height;
            } else {
                apart = self->unk4A < other->unk4A - height;
            }
            if (!apart) {
                width = other->width + self->width;
                if (other->unk48 < self->unk48) {
                    apart = other->unk48 < self->unk48 - width;
                } else {
                    apart = self->unk48 < other->unk48 - width;
                }
                if (!apart && (other->unk05 == 0)) {
                    D_8012B75C[D_8012B85C].unit = other;
                    D_8012B75C[D_8012B85C].unk4 = i;
                    D_8012B85C++;
                    dx = other->unk48 - self->unk48;
                    distX = dx;
                    if (dx < 0) {
                        distX = -dx;
                    }
                    dy = other->unk4A - self->unk4A;
                    distY = dy;
                    if (dy < 0) {
                        distY = -dy;
                    }
                    if (distX > distY) {
                        distX = distY;
                    }
                    if (distX < best) {
                        best = distX;
                        result = i;
                    }
                }
            }
        }
    }
    return result;
}

void func_800A2414(CondorUnit* self, s16 first, s16 end) {
    CondorUnit* other;
    s32 halfWidth;
    s16 otherPos;
    s16 selfPos;
    s16 hit;
    s16 i;

    D_8012B85C = 0;
    for (other = &D_800BE8C0[first], i = first; i < end; other++, i++) {
        if (other->flags != 0) {
            halfWidth = (other->width + 0x1C) >> 1;
            otherPos = other->unk48;
            selfPos = self->unk48;
            hit = 0;
            if (otherPos < selfPos) {
                hit = otherPos >= selfPos - halfWidth;
            } else if (selfPos >= otherPos - halfWidth) {
                hit = 1;
            }
            if (hit != 0) {
                otherPos = other->unk4A;
                selfPos = self->unk4A;
                hit = 0;
                if (otherPos < selfPos) {
                    hit = otherPos >= selfPos - 0x16;
                } else if (selfPos >= otherPos - other->height) {
                    hit = 1;
                }
                if ((hit != 0) && (other != self)) {
                    D_8012B85C++;
                }
            }
        }
    }
}

s16 CondorUnitOverlapAt(CondorUnit* self, s16 index) {
    CondorUnit* other;
    s32 halfWidth;
    s16 otherPos;
    s16 selfPos;
    s16 hit;
    s16 found;

    other = &D_800BE8C0[index];
    found = -1;
    if (other->flags != 0) {
        halfWidth = (other->width + self->width) >> 1;
        otherPos = other->unk48;
        selfPos = self->unk48;
        hit = 0;
        if (otherPos < selfPos) {
            hit = otherPos >= selfPos - halfWidth;
        } else if (selfPos >= otherPos - halfWidth) {
            hit = 1;
        }
        if (hit != 0) {
            otherPos = other->unk4A;
            selfPos = self->unk4A;
            hit = 0;
            if (otherPos < selfPos) {
                hit = otherPos >= selfPos - self->height;
            } else if (selfPos >= otherPos - other->height) {
                hit = 1;
            }
            if ((hit != 0) && (other != self)) {
                found = index;
            }
        }
    }
    return found;
}

void func_800A2640(void) {
    s16 time;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_8012C5FC[i].timer != 0) {
            D_8012C5FC[i].timer++;
            time = D_8012C5FC[i].timer & 0x7FFF;
            if (time == 2) {
                if (!(D_8012C5FC[i].timer & 0x8000)) {
                    func_800A2CB4(i + 59, 0);
                } else {
                    func_800A2CB4(i + 59, 4);
                }
            }
            if (time >= 0x24) {
                D_8012C5FC[i].timer = 0;
            } else {
                D_8010BB94[i + 59].x = D_8012C5FC[i].x;
                D_8010BB94[i + 59].y = D_8012C5FC[i].y - (time >> 1);
                func_800A2B40(i + 59, 0xFFFF, 0);
            }
        }
    }
}

void func_800A2798(s32 slot, s32 value) {
    s32* dst;
    s32 digit;
    s32 i;

    digit = (value % 100) / 10;
    dst = &D_8012AF5C[slot * 2];
    if ((digit != 0) || (value >= 100)) {
        for (i = 0; i < 8; i++) {
            *dst = CONDOR_DIGITS[i][digit];
            dst += 32;
        }
    } else {
        for (i = 0; i < 8; i++) {
            *dst = 0;
            dst += 32;
        }
    }
    digit = value % 10;
    dst = &D_8012AF5C[slot * 2];
    for (i = 0; i < 8; i++) {
        dst[1] = CONDOR_DIGITS[i][digit];
        dst += 32;
    }
    D_8012AF54++;
}

extern s16 D_80129F38;

// It sets up a sprite run: the record in D_8010BB94, the draw mode, and one
// SPRT_16 per cell in both draw buffers, taken from the next free sprites.
void func_800A28E4(
    u16 run, u16 columns, u16 rows, u16 u, u16 v, u16 tpage, s32 abr, u16 x, u16 y, u16 clutX, u16 clutY, u16* origin) {
    CondorSpriteRun* entry;
    u16 semi;
    u16 rate;
    u16 clut;
    s32 row;
    s32 column;

    semi = abr;
    if (semi == 0) {
        rate = 0;
    } else {
        rate = abr - 1;
    }
    entry = &D_8010BB94[run];
    entry->columns = columns;
    entry->rows = rows;
    entry->x = 0;
    entry->y = 0;
    entry->origin = origin;
    entry->first = D_80129F38;
    if (clutY >= 0x100) {
        clut = GetClut(clutX - 0x40, clutY - 0x100);
    } else {
        clut = GetClut(clutX, clutY);
    }
    SetDrawMode(&entry->drawMode, 0, 0, GetTPage(tpage, rate, x, y), NULL);
    for (row = 0; row < entry->rows; row++) {
        for (column = 0; column < entry->columns; column++) {
            if (semi != 0) {
                SetSemiTrans(&D_8011CBBC[0].sprites[D_80129F38], 1);
                SetSemiTrans(&D_8011CBBC[1].sprites[D_80129F38], 1);
            }
            D_8011CBBC[0].sprites[D_80129F38].clut = clut;
            D_8011CBBC[1].sprites[D_80129F38].clut = clut;
            setUV0(&D_8011CBBC[0].sprites[D_80129F38], u + column * 16, v + row * 16);
            setUV0(&D_8011CBBC[1].sprites[D_80129F38], u + column * 16, v + row * 16);
            D_80129F38++;
        }
    }
}

void func_800A2B40(u16 run, u16 x, s16 y) {
    CondorSpriteRun* entry;
    SPRT_16* sprite;
    OT_TYPE* ot;
    u16* origin;
    s32 row;
    s32 col;

    ot = &D_80129F34->unk0070;
    entry = &D_8010BB94[run];
    if (x != 0xFFFF) {
        entry->x = x;
        entry->y = y;
    }
    origin = entry->origin;
    if (origin != NULL) {
        entry->x += origin[0];
        entry->y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            sprite->x0 = entry->x + col - D_8012C434;
            sprite->y0 = entry->y + row - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
}

void func_800A2CB4(u16 run, u16 row) {
    CondorSpriteRun* entry;
    SPRT_16* front;
    SPRT_16* back;
    s32 count;
    s32 i;
    u16 clut;

    entry = &D_8010BB94[run];
    count = entry->columns * entry->rows;
    front = &D_8011CBBC[0].sprites[entry->first];
    back = &D_8011CBBC[1].sprites[entry->first];
    clut = GetClut(0x380, row + 0xF0);
    for (i = 0; i < count; i++) {
        back->clut = clut;
        front->clut = clut;
        front++;
        back++;
    }
}

extern u_long D_80129F3C[];
u8 func_800A3260(u32 arg0);

// Writes one digit glyph, 8 rows of one word, into a column of the two-word-wide
// image at D_80129F3C. 0xFF is a blank.
static inline void CondorPutDigit(s32 column, u8 digit) {
    s32 i;

    if (digit != 0xFF) {
        for (i = 0; i < 8; i++) {
            D_80129F3C[i * 2 + column] = CONDOR_DIGITS[i][digit];
        }
    }
}

// Draws the two unit counts as two digits each and loads them into VRAM.
void func_800A2D68(void) {
    u8 digits[2];
    s32 i;

    for (i = 0; i < 16; i++) {
        D_80129F3C[i] = 0;
    }
    D_8012C430 = 0;
    D_8012C53C = D_8012C508;
    digits[0] = func_800A3260(10);
    digits[1] = func_800A3260(1);
    CondorPutDigit(0, digits[0]);
    CondorPutDigit(1, digits[1]);
    D_8012AF3C.x = 0x3C8;
    D_8012AF3C.y = 0x10;
    D_8012AF3C.w = 4;
    D_8012AF3C.h = 8;
    LoadImage(&D_8012AF3C, D_80129F3C);
    DrawSync(0);
    for (i = 0; i < 32; i++) {
        D_80129F3C[i] = 0;
    }
    D_8012C430 = 0;
    D_8012C53C = D_8012C50C;
    digits[0] = func_800A3260(10);
    digits[1] = func_800A3260(1);
    CondorPutDigit(0, digits[0]);
    CondorPutDigit(1, digits[1]);
    D_8012AF3C.x = 0x3C8;
    D_8012AF3C.y = 0x28;
    D_8012AF3C.w = 4;
    D_8012AF3C.h = 8;
    LoadImage(&D_8012AF3C, D_80129F3C);
    DrawSync(0);
}

extern RECT D_8012AF4C;
extern u8 D_8012BA68[];

// Draws the panel of the selected unit kind into the image at D_80129F3C, 11
// words by 16 rows, and loads it: the kind's picture and the unit's number as
// two digits. A kind of -1 gives the empty panel.
void func_800A2FD4(s16 kind, s16 index) {
    u8 digits[2];
    u_long* image;
    s32 i;
    s32 j;
    s32 n;
    s32 column;
    s32 picture;
    s32 sheet;
    s32 offset;
    s32 line;

    n = 0;
    if (kind == -1) {
        for (i = 0; i < 16; i++) {
            s32 blank = i * 0x80 + 0x7000;

            for (j = 0; j < 11; j++) {
                D_80129F3C[n++] = *(s32*)(blank + j * 4 + 0x80190040);
            }
        }
        image = D_80129F3C;
        D_8012AF4C.x = 0x3AA;
        D_8012AF4C.y = 3;
        D_8012AF4C.w = 0x16;
        D_8012AF4C.h = 0x10;
        LoadImage(&D_8012AF4C, image);
        DrawSync(0);
        return;
    }
    if (index == -1) {
        digits[0] = 0xB;
        digits[1] = 0xB;
    } else {
        D_8012C53C = D_800BE8C0[index].unk21;
        if (D_8012C3EC == 7) {
            D_8012C53C = D_8012BA68[kind];
        }
        D_8012C430 = 0;
        digits[0] = func_800A3260(10);
        digits[1] = func_800A3260(1);
        if (digits[0] == 0xFF) {
            digits[0] = 0;
        }
    }
    column = (s16)(kind / 6);
    column *= 8;
    i = (s16)(kind % 6);
    picture = 0x80199040;
    sheet = 0x80198080;
    offset = (column + i * 0x200) * 4;
    for (line = 0; line < 0x800; line += 0x80) {
        for (j = 0; j < 8; j++) {
            D_80129F3C[n++] = *(s32*)(offset + j * 4 + picture);
        }
        D_80129F3C[n++] = *(s32*)(digits[0] * 4 + line + sheet);
        D_80129F3C[n++] = *(s32*)(digits[1] * 4 + line + sheet);
        D_80129F3C[n++] = 0;
        offset += 0x80;
    }
    image = D_80129F3C;
    D_8012AF4C.x = 0x3AA;
    D_8012AF4C.y = 3;
    D_8012AF4C.w = 0x16;
    D_8012AF4C.h = 0x10;
    LoadImage(&D_8012AF4C, image);
    DrawSync(0);
}

u8 func_800A3260(u32 arg0) {
    u32 total = D_8012C53C;
    u32 count;

    if (total == 0) {
        if (D_8012C430 == 0) {
            if (arg0 != 1) {
                return -1;
            }
            return 0;
        }
        return 0;
    }

    count = total / arg0;
    if (count == 0) {
        if (D_8012C430 == 0) {
            return -1;
        }
        return 0;
    }

    D_8012C430 = (u16)D_8012C430 + 1;
    D_8012C53C = total - (count * arg0);
    return count;
}

static inline u8 CondorNextDigit(u32 divisor) {
    u32 total = D_8012C53C;
    u32 count;

    if (total == 0) {
        if (D_8012C430 == 0) {
            if (divisor != 1) {
                return -1;
            }
            return 0;
        }
        return 0;
    }

    count = total / divisor;
    if (count == 0) {
        if (D_8012C430 == 0) {
            return -1;
        }
        return 0;
    }

    D_8012C430 = (u16)D_8012C430 + 1;
    D_8012C53C = total - (count * divisor);
    return count;
}

static inline void CondorPutStatusGlyph(u8 column, u8 digit, s16 stride) {
    s32 glyph;
    s32 row;

    if (digit != 0xFF) {
        glyph = digit;
        if (glyph >= 0x80) {
            glyph = (glyph & 0x7F) + 0x100;
        }
        for (row = 0; row < 8; row++) {
            D_8012A73C[column + row * stride] = CONDOR_DIGITS[row][glyph];
        }
    }
}

void func_800A3304(CondorKind* kind) {
    u8 digits[9];
    s32 i;

    for (i = 511; i >= 0; i--) {
        D_8012A73C[i] = 0;
    }
    D_8012C430 = 0;
    D_8012C53C = D_8012C538;
    digits[0] = CondorNextDigit(1000000);
    digits[1] = CondorNextDigit(100000);
    digits[2] = CondorNextDigit(10000);
    digits[3] = CondorNextDigit(1000);
    digits[4] = CondorNextDigit(100);
    digits[5] = CondorNextDigit(10);
    digits[6] = CondorNextDigit(1);
    digits[7] = 0x8B;
    digits[8] = 0x8C;
    for (i = 0; i < 9; i++) {
        CondorPutStatusGlyph(i + 10, digits[i], 10);
    }
    D_8012C430 = 0;
    D_8012C534 = kind->unk00;
    D_8012C53C = kind->unk00;
    digits[0] = CondorNextDigit(1000);
    digits[1] = CondorNextDigit(100);
    digits[2] = CondorNextDigit(10);
    digits[3] = CondorNextDigit(1);
    digits[4] = 0x8B;
    digits[5] = 0x8C;
    for (i = 0; i < 6; i++) {
        CondorPutStatusGlyph(i + 123, digits[i], 10);
    }
    D_8012AF3C.x = 0x3E0;
    D_8012AF3C.y = 0xC0;
    D_8012AF3C.w = 20;
    D_8012AF3C.h = 32;
    LoadImage(&D_8012AF3C, D_8012A73C);
    DrawSync(0);
}

static inline void CondorPutKindGlyph(u8 column, u8 digit, s16 stride) {
    s32 glyph;
    s32 row;

    if (digit != 0xFF) {
        glyph = digit;
        if (glyph >= 0x80) {
            glyph |= 0x80;
        }
        for (row = 0; row < 8; row++) {
            D_80129F3C[column + row * stride] = CONDOR_DIGITS[row][glyph];
        }
    }
}

void func_800A3A98(s16 index) {
    u8 digits[10];
    u8 icons[28] = {10, 6, 0, 0, 0, 2, 0, 4, 0, 6, 5, 0, 5, 2, 5, 4, 5, 6, 10, 6, 10, 6, 10, 6, 10, 0, 10, 2};
    u_long* pictures;
    CondorKind* kind;
    u16 offset;
    s32 amount;
    s32 i;

    pictures = (u_long*)0x801A8040;
    offset = (icons[index * 2] << 1) | (icons[index * 2 + 1] << 9);
    D_8012AF44.x = 0x3C0;
    D_8012AF44.y = 0xC0;
    D_8012AF44.w = 0x40;
    D_8012AF44.h = 0x20;
    LoadImage(&D_8012AF44, pictures + offset);
    DrawSync(0);
    for (i = 511; i >= 0; i--) {
        D_80129F3C[i] = 0;
    }
    kind = (CondorKind*)(CONDOR_DATA[0] + (u8*)CONDOR_DATA);
    kind += index;
    amount = kind->unk02;
    D_8012C430 = 0;
    D_8012C53C = amount;
    digits[0] = CondorNextDigit(100);
    digits[1] = CondorNextDigit(10);
    digits[2] = CondorNextDigit(1);
    for (i = 0; i < 3; i++) {
        CondorPutKindGlyph(i, digits[i], 6);
    }
    D_8012C4AC = 0;
    D_8012C53C = kind->unk05;
    if (D_8012C53C == 0) {
        digits[0] = 0xFF;
        digits[1] = 14;
        for (i = 0; i < 2; i++) {
            CondorPutKindGlyph(i + 96, digits[i], 6);
        }
        D_8012C4B0 = 0;
    } else {
        D_8012C430 = 0;
        digits[0] = CondorNextDigit(100);
        digits[1] = CondorNextDigit(10);
        digits[2] = CondorNextDigit(1);
        for (i = 0; i < 3; i++) {
            CondorPutKindGlyph(i + 96, digits[i], 6);
        }
        D_8012C4B0 = 8;
        if (digits[1] != 0xFF) {
            D_8012C4B0 = 4;
        }
        if (digits[0] != 0xFF) {
            D_8012C4B0 = 0;
        }
    }
    D_8012C53C = kind->unk07;
    if (D_8012C53C < 2) {
        digits[0] = 0xFF;
        digits[1] = 0xFF;
        if (D_8012C53C == 0) {
            digits[2] = 14;
        } else {
            digits[2] = 1;
        }
        for (i = 0; i < 3; i++) {
            CondorPutKindGlyph(i - 64, digits[i], 6);
        }
    } else {
        digits[0] = 1;
        digits[1] = 13;
        digits[2] = D_8012C53C;
        for (i = 0; i < 3; i++) {
            CondorPutKindGlyph(i - 64, digits[i], 6);
        }
    }
    D_8012AF3C.x = 0x3D8;
    D_8012AF3C.y = 0xC0;
    D_8012AF3C.w = 12;
    D_8012AF3C.h = 48;
    LoadImage(&D_8012AF3C, D_80129F3C);
    DrawSync(0);
    func_800A3304(kind);
}

static inline void CondorPutPanelDigit(u8 column, u8 digit) {
    s32 row;

    if (digit != 0xFF) {
        for (row = 0; row < 8; row++) {
            D_80129F3C[row * 16 + column] = CONDOR_DIGITS[row][digit];
        }
    }
}

void func_800A427C(void) {
    u8 digits[10];
    s32 i;

    digits[0] = 0xFF;
    digits[1] = 0xFF;
    digits[2] = 0xFF;
    D_8012C430 = 0;
    D_8012C53C = D_800BE8C0[D_8012C41C].unk10;
    digits[3] = CondorNextDigit(100);
    digits[4] = CondorNextDigit(10);
    digits[5] = CondorNextDigit(1);
    digits[6] = 12;
    D_8012C430 = 0;
    D_8012C53C = D_800BE8C0[D_8012C41C].unk11;
    digits[7] = CondorNextDigit(100);
    digits[8] = CondorNextDigit(10);
    digits[9] = CondorNextDigit(1);
    for (i = 511; i >= 0; i--) {
        D_80129F3C[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        CondorPutPanelDigit(i, digits[i]);
    }
    D_8012AF3C.x = 0x3C0;
    D_8012AF3C.y = 0xD0;
    D_8012AF3C.w = 0x20;
    D_8012AF3C.h = 0x10;
    LoadImage(&D_8012AF3C, D_80129F3C);
    DrawSync(0);
    func_800A2FD4((s16)D_800BE8C0[D_8012C41C].unk06, D_8012C41C);
}

// Draws the scrolled background as 16x16 sprites: the visible rows of the two
// horizontal pages, then the rows that wrap to the top. Each group ends with
// its tile mode.
s32 func_800A46E4(OT_TYPE* ot) {
    SPRT_16* sprite;
    u32 scrollY;
    u32 scrollX;
    s32 page;
    s32 end;
    s32 firstRow;
    // Set-once named constant local: it keeps the
    // li/and pair of the original in place of an andi.
    s32 rowMask;
    s32 subX;
    s32 subY;
    s32 row;
    s32 column;
    s32 textureRow;
    s32 horizontalEnd;
    s32 x;
    s32 y;

    sprite = D_80129F34->unk5330;
    scrollX = D_8012C440;
    subX = scrollX & 0xF;
    rowMask = ~15;
    scrollY = (u16)((DVECTOR*)&D_8012C444)->vx;
    page = (scrollY >> 8) * 2;
    end = 0x100 - (scrollY & 0xF0);
    subY = D_8012C444 & 0xF;
    firstRow = scrollY & rowMask;
    if (end >= 0xE0) {
        end = 0xE0;
    }
    end += firstRow;
    y = -subY;
    for (row = firstRow; row < end; row += 0x10, y += 0x10) {
        textureRow = row;
        if (row == 0x1F0) {
            textureRow = 0x1EF;
        }
        x = -subX;
        for (column = D_8012C440 & 0xFF0; column < 0x100; column += 0x10) {
            sprite->x0 = x;
            x += 0x10;
            sprite->u0 = column;
            sprite->v0 = textureRow;
            sprite->y0 = y;
            addPrim(OT_ENTRY(ot, 4095), sprite);
            sprite++;
        }
    }
    AddPrim(OT_ENTRY(ot, 4095), &D_80129F34->tileModes[page++]);
    y = -subY;
    for (row = firstRow; row < end; row += 0x10, y += 0x10) {
        textureRow = row;
        if (row == 0x1F0) {
            textureRow = 0x1EF;
        }
        horizontalEnd = D_8012C440 + 0x40;
        x = 0x100 - D_8012C440;
        for (column = 0; column < horizontalEnd; column += 0x10) {
            sprite->x0 = x;
            x += 0x10;
            sprite->u0 = column;
            sprite->v0 = textureRow;
            sprite->y0 = y;
            addPrim(OT_ENTRY(ot, 4095), sprite);
            sprite++;
        }
    }
    AddPrim(OT_ENTRY(ot, 4095), &D_80129F34->tileModes[page++]);
    end = (firstRow & 0xF0) - 0x20;
    if (end > 0) {
        if (end >= 0xE0) {
            end = 0xE0;
        }
        y = 0x100 - (u8)D_8012C444;
        for (row = 0; row < end; row += 0x10, y += 0x10) {
            textureRow = row;
            if (row == 0x1F0) {
                textureRow = 0x1EF;
            }
            x = -subX;
            for (column = D_8012C440 & 0xFF0; column < 0x100; column += 0x10) {
                sprite->x0 = x;
                x += 0x10;
                sprite->u0 = column;
                sprite->v0 = textureRow;
                sprite->y0 = y;
                addPrim(OT_ENTRY(ot, 4095), sprite);
                sprite++;
            }
        }
        AddPrim(OT_ENTRY(ot, 4095), &D_80129F34->tileModes[page++]);
        y = 0x100 - (u8)D_8012C444;
        for (row = 0; row < end; row += 0x10, y += 0x10) {
            textureRow = row;
            if (row == 0x1F0) {
                textureRow = 0x1EF;
            }
            horizontalEnd = D_8012C440 + 0x40;
            x = 0x100 - D_8012C440;
            for (column = 0; column < horizontalEnd; column += 0x10) {
                sprite->x0 = x;
                x += 0x10;
                sprite->u0 = column;
                sprite->v0 = textureRow;
                sprite->y0 = y;
                addPrim(OT_ENTRY(ot, 4095), sprite);
                sprite++;
            }
        }
        AddPrim(OT_ENTRY(ot, 4095), &D_80129F34->tileModes[page]);
    }
    return 1;
}

void func_800A4B2C(void) {
    if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 > 0x50) {
        D_8012C488 = 1;
    } else {
        D_8012C488 = 3;
    }
    D_8012C47C = 2;
    D_8012C484 = 1;
    D_8012C480 = 1;
}

// The live draw buffer has finished its fade step. When both have, the pending
// mode becomes the mode.
static inline void CondorFadeStepDone(void) {
    if (D_8012C3F0 == 0) {
        D_8012C480 = 0;
    } else {
        D_8012C484 = 0;
    }
    if ((D_8012C480 | D_8012C484) == 0) {
        D_8012C488 = D_8012C47C;
        D_8012C47C = 0;
    }
}

void func_800A4BB0(void) {
    SPRT_16* tile;
    s32 i;

    tile = D_8011CBBC[D_8012C3F0].unk5330;
    if (D_8012C488 == 1) {
        if (tile->r0 > 0x50) {
            for (i = 0; i < 294; tile++, i++) {
                tile->r0 += 0xF0;
                tile->g0 += 0xF0;
                tile->b0 += 0xF0;
            }
        } else {
            CondorFadeStepDone();
        }
    }
    if (D_8012C488 == 3) {
        if (tile->r0 < 0x50) {
            for (i = 0; i < 294; tile++, i++) {
                tile->r0 += 0x10;
                tile->g0 += 0x10;
                tile->b0 += 0x10;
            }
        } else {
            CondorFadeStepDone();
        }
    }
    if (D_8012C488 == 2) {
        CondorFadeStepDone();
    }
}

void func_800A4DFC(void) {
    CondorShadedTriangles* tri;
    CondorFace* face;
    POLY_G3* poly;
    SPRT_16* tile;
    s32 count;
    s32 shaded;
    s32 j;
    s16 shade;
    s32 slot;
    s32 i;
    s16 max;

    if (D_8012C364 != 0) {
        for (slot = 0; slot < D_8012C364; slot++) {
            tri = D_8012C01C[slot].triangles;
            count = D_8012C01C[slot].count;
            face = D_8012C01C[slot].faces;
            shaded = count & 0x8000;
            count &= 0x7FFF;
            if (!shaded) {
                for (i = 0; i < count; tri++, face++, i++) {
                    poly = &tri->poly[D_8012C3F0];
                    poly->r0 = face->unk0[0];
                    poly->g0 = face->unk0[1];
                    poly->b0 = face->unk0[2];
                    poly->r1 = face->unk0[3];
                    poly->g1 = face->unk0[4];
                    poly->b1 = face->unk0[5];
                    poly->r2 = face->unk0[6];
                    poly->g2 = face->unk0[7];
                    poly->b2 = face->unk0[8];
                }
            } else {
                for (i = 0; i < count; tri++, face++, i++) {
                    poly = &tri->poly[D_8012C3F0];
                    max = face->unk0[0];
                    if (max < face->unk0[1]) {
                        max = face->unk0[1];
                    }
                    if (max < face->unk0[2]) {
                        max = face->unk0[2];
                    }
                    poly->b0 = max;
                    poly->r0 = poly->g0 = max >> 1;
                    max = face->unk0[3];
                    if (max < face->unk0[4]) {
                        max = face->unk0[4];
                    }
                    if (max < face->unk0[5]) {
                        max = face->unk0[5];
                    }
                    poly->b1 = max;
                    poly->r1 = poly->g1 = max >> 1;
                    max = face->unk0[6];
                    if (max < face->unk0[7]) {
                        max = face->unk0[7];
                    }
                    if (max < face->unk0[8]) {
                        max = face->unk0[8];
                    }
                    poly->b2 = max;
                    poly->r2 = poly->g2 = max >> 1;
                }
            }
        }
        D_8012C364 = 0;
    }
    switch (D_8012C47C) {
    case 1:
        tile = D_8011CBBC[D_8012C3F0].unk5330;
        shade = tile->r0;
        if (shade < 0x80) {
            for (j = 0; j < 294; tile++, j++) {
                tile->r0 += 0x10;
                tile->g0 += 0x10;
                tile->b0 += 0x10;
            }
        } else {
            CondorFadeStepDone();
        }
        break;
    case 2:
        func_800A4BB0();
        break;
    case 3:
        tile = D_8011CBBC[D_8012C3F0].unk5330;
        if (tile->r0 > 0x30) {
            for (j = 0; j < 294; tile++, j++) {
                tile->r0 += 0xF0;
                tile->g0 += 0xF0;
                tile->b0 += 0xF0;
            }
        } else {
            CondorFadeStepDone();
        }
        break;
    }
}

void CondorPlaySound(s16 arg0, s16 arg1) {
    g_AkaoCmd.opcode = arg1 + 39;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = arg0;
    AkaoExec();
}

// The sound helpers below are inline copies of CondorPlaySound's command. The
// address of g_AkaoCmd stays out of a register only when the stores come from an
// inlined body, so the two commands of a unit sound are helpers too.
static inline void CondorSound(s16 sound, s16 channel) {
    g_AkaoCmd.opcode = channel + 39;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = sound;
    AkaoExec();
}

s32 func_800A5258(void) {
    CondorSelection* entry;
    CondorUnit* unit;
    s16 i;
    u32 j;
    s16 remaining;
    u16 sum;
    u16 step;

    switch (D_8012C42C) {
    case 1:
        entry = D_8012BA88;
        remaining = D_8012C008;
        for (i = 0; i < D_8012C008; entry++, i++) {
            if ((entry->dx | entry->dy) == 0) {
                remaining--;
            } else {
                for (j = 0; (u16)j < 8; j++) {
                    if (entry->x == entry->target.vx) {
                        entry->dx = 0;
                    } else {
                        sum = entry->dx + entry->fractionX;
                        step = sum >> 8;
                        entry->fractionX = sum;
                        sum = step;
                        if (sum != 0) {
                            if (sum >= 0x80) {
                                sum = step | 0xFF00;
                            }
                            entry->x += sum;
                        }
                    }
                    if (entry->y == entry->target.vy) {
                        entry->dy = 0;
                    } else {
                        sum = entry->dy + entry->fractionY;
                        step = sum >> 8;
                        entry->fractionY = sum;
                        sum = step;
                        if (sum != 0) {
                            if (sum >= 0x80) {
                                sum = step | 0xFF00;
                            }
                            entry->y += sum;
                        }
                    }
                }
                unit = entry->unit;
                unit->unk50 = entry->x;
                unit->unk52 = entry->y;
            }
        }
        if (remaining == 0) {
            D_8012C42C = 2;
        }
        break;
    case 2:
        if (D_8012C398 & 0x2000) {
            CondorSound(1, 4);
            D_8012C00C++;
            if (D_8012C00C >= D_8012C008) {
                D_8012C00C = 0;
            }
            D_8012C41C = D_8012BA88[D_8012C00C].unit - D_800BE8C0;
            func_800A2FD4((s16)D_800BE8C0[D_8012C41C].unk06, D_8012C41C);
            func_800A427C();
        }
        if (D_8012C398 & 0x8000) {
            CondorSound(1, 4);
            D_8012C00C--;
            if (D_8012C00C < 0) {
                D_8012C00C = D_8012C008 - 1;
            }
            D_8012C41C = D_8012BA88[D_8012C00C].unit - D_800BE8C0;
            func_800A2FD4((s16)D_800BE8C0[D_8012C41C].unk06, D_8012C41C);
            func_800A427C();
        }
        if (D_8012C39C & 0x60) {
            if (D_8012C39C & 0x20) {
                D_8012C010 = 1;
                CondorSound(1, 4);
            } else {
                D_8012C010 = 2;
                CondorSound(4, 4);
            }
            entry = D_8012BA88;
            for (i = 0; i < D_8012C008; entry++, i++) {
                unit = entry->unit;
                func_800A73AC(unit->unk50, unit->unk52, entry->savedPosition.vx, entry->savedPosition.vy);
                entry->dx = D_8012C544;
                entry->dy = D_8012C548;
                entry->target.vx = entry->savedPosition.vx;
                entry->target.vy = entry->savedPosition.vy;
                entry->target.vz = entry->savedPosition.vz;
                entry->fractionY = 0;
                entry->fractionX = 0;
                unit->unk54 = entry->savedPosition.vz;
            }
            D_8012C42C = 3;
        } else {
            // Retail retains this loop while neither button is pressed.
            for (i = 0; i < D_8012C008; i++) {
            }
        }
        break;
    case 3:
        entry = D_8012BA88;
        remaining = D_8012C008;
        for (i = 0; i < D_8012C008; entry++, i++) {
            if ((entry->dx | entry->dy) == 0) {
                remaining--;
            } else {
                for (j = 0; (u16)j < 8; j++) {
                    if (entry->x == entry->target.vx) {
                        entry->dx = 0;
                    } else {
                        sum = entry->dx + entry->fractionX;
                        step = sum >> 8;
                        entry->fractionX = sum;
                        sum = step;
                        if (sum != 0) {
                            if (sum >= 0x80) {
                                sum = step | 0xFF00;
                            }
                            entry->x += sum;
                        }
                    }
                    if (entry->y == entry->target.vy) {
                        entry->dy = 0;
                    } else {
                        sum = entry->dy + entry->fractionY;
                        step = sum >> 8;
                        entry->fractionY = sum;
                        sum = step;
                        if (sum != 0) {
                            if (sum >= 0x80) {
                                sum = step | 0xFF00;
                            }
                            entry->y += sum;
                        }
                    }
                }
                unit = entry->unit;
                unit->unk50 = entry->x;
                unit->unk52 = entry->y;
            }
        }
        if (remaining == 0) {
            entry = D_8012BA88;
            for (i = 0; i < D_8012C008; entry++, i++) {
                unit = entry->unit;
                unit->unk50 = entry->savedPosition.vx;
                unit->unk52 = entry->savedPosition.vy;
                unit->unk54 = entry->savedPosition.vz;
                unit->unk62 = entry->unk20;
                unit->unk34 = entry->angle;
            }
            if (D_8012C010 == 1) {
                D_8012C41C = D_8012BA88[D_8012C00C].index;
            } else {
                D_8012C41C = D_8012C018;
            }
            func_800A2FD4((s16)D_800BE8C0[D_8012C41C].unk06, D_8012C41C);
            func_800A427C();
            D_8012C3EC = 0;
            D_8012C42C = 0;
            if (D_8012C3E8 == 1) {
                if (D_8012C010 == D_8012C3E8 && D_800BE8C0[D_8012C41C].unk06 < 16) {
                    func_800A93A0();
                } else {
                    D_8012C47C = 1;
                    D_8012C484 = 1;
                    D_8012C480 = 1;
                }
            }
            if (D_8012C3E8 == 3) {
                if (D_8012C010 == 1) {
                    *(u16*)&D_8012C420 = D_8012C41C;
                }
                D_8012C41C = D_8012C018;
            }
            D_8012C014++;
        }
        break;
    }
}

static inline void CondorSoundAt(s16 sound, s16 channel, u16 x) {
    g_AkaoCmd.opcode = channel + 39;
    g_AkaoCmd.params[1] = sound;
    g_AkaoCmd.params[0] = (x & 0x1FF) >> 2;
    AkaoExec();
}

static inline void CondorSoundPan(s16 sound, s16 channel, s32 pan) {
    g_AkaoCmd.opcode = channel + 39;
    g_AkaoCmd.params[0] = pan;
    g_AkaoCmd.params[1] = sound;
    AkaoExec();
}

// Clears channel 3, then plays the sound there, panned by the unit's x.
static inline void CondorUnitSound(CondorUnit* unit, s16 sound) {
    s16 channel = 3;
    u16 x = unit->unk48;

    CondorSound(0, channel);
    CondorSoundAt(sound, channel, x);
}

// The same on a channel the caller picks.
static inline void CondorUnitSoundOn(CondorUnit* unit, s16 sound, s16 channel) {
    u16 x = unit->unk48;

    CondorSound(0, channel);
    CondorSoundAt(sound, channel, x);
}

extern s32 D_8012C390;
extern s32 D_8012C408;
extern s16 D_8012C410;
extern u16 D_8012C44C;
extern u16 D_8012C450;
extern u16 D_8012C48C;
void func_800ABA58(s32 pad);
void CondorClearSelection(void);

extern u16 D_8012C458;
extern u16 D_8012C45C;
void func_800B7874(void);
void func_800B9668(void);

// Gives the 294 map tiles of the live buffer full brightness and the map palette.
static inline void CondorResetTiles(void) {
    CondorDrawBuffer* buffer;
    SPRT_16* tile;
    u16 clut;
    s32 row;
    s32 column;

    buffer = D_80129F34;
    clut = GetClut(0, 0x1F0);
    tile = buffer->unk5330;
    for (row = 0; row < 14; row++) {
        for (column = 0; column < 21; tile++, column++) {
            tile->clut = clut;
            tile->r0 = tile->g0 = tile->b0 = 0x80;
        }
    }
}

// Leaves the pause screen: it loads the map image and its palette again and
// draws three frames with the screen off.
s32 func_800A5B64(void) {
    D_8012C42C = 1;
    if (D_8012C39C & 0x100) {
        CondorSound(1, 4);
        DrawSync(0);
        VSync(0);
        SetDispMask(0);
        D_8012AF3C.x = 0x140;
        D_8012AF3C.w = 0xA0;
        D_8012AF3C.y = 0;
        D_8012AF3C.h = 0xDC;
        D_8012C434 = D_8012C458;
        D_8012C438 = D_8012C45C;
        LoadImage(&D_8012AF3C, (u_long*)0x80150220);
        DrawSync(0);
        D_8012AF3C.x = 0;
        D_8012AF3C.y = 0x1F0;
        D_8012AF3C.w = 0x100;
        D_8012AF3C.h = 1;
        LoadImage(&D_8012AF3C, (u_long*)0x80150014);
        DrawSync(0);
        D_8012C3EC = 0;
        CondorResetTiles();
        func_800B7874();
        func_800B9668();
        CondorResetTiles();
        func_800B7874();
        func_800B9668();
        CondorResetTiles();
        func_800B7874();
        func_800B9668();
        VSync(0);
        SetDispMask(1);
        D_8012C42C = 0;
    }
}

s32 func_800A5E04(void) {
    D_8012C42C = 1;
    if (D_8012C390 & 0xF000) {
        func_800ABA58(D_8012C390);
        func_800ABA58(D_8012C390);
        func_800ABA58(D_8012C390);
        func_800ABA58(D_8012C390);
        if (D_8012C390 & 0x80) {
            func_800ABA58(D_8012C390);
            func_800ABA58(D_8012C390);
            func_800ABA58(D_8012C390);
            func_800ABA58(D_8012C390);
        }
    }
    if (D_8012C39C & 0x800) {
        CondorSound(1, 4);
        if (D_8012C40C != D_8012C410) {
            D_8012C408 = 1;
        } else {
            D_8012C3EC = 0;
            D_8012C42C = 0;
            D_8012C488 = D_8012C48C;
            if (D_8012C488 == 1) {
                D_8012C47C = 1;
                D_8012C484 = 1;
                D_8012C480 = 1;
            } else {
                if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 > 0x50) {
                    D_8012C488 = 1;
                } else {
                    D_8012C488 = 3;
                }
                D_8012C47C = 2;
                D_8012C484 = 1;
                D_8012C480 = 1;
            }
            func_800A2D68();
            CondorClearSelection();
            D_8012C428 = 1;
            ((u16*)D_8012C3A4)[0] = D_8012C44C + D_8012C434;
            ((u16*)D_8012C3A4)[1] = D_8012C450 + D_8012C438;
        }
    }
}

void func_800A6048(void) {
    if (D_8012C39C & 0x20) {
        if (D_8012C4F4 == 0) {
            CondorSound(1, 4);
            D_8012C408 = 3;
        } else {
            CondorSound(4, 4);
            D_8012C47C = 1;
            D_8012C484 = 1;
            D_8012C480 = 1;
            D_8012C3EC = 0;
            D_8012C42C = 0;
            D_8012AF58 = 12;
        }
    }
    if (D_8012C39C & 0x40) {
        CondorSound(4, 4);
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C3EC = 0;
        D_8012C42C = 0;
        D_8012AF58 = 12;
    }
    if (D_8012C39C & 0x1000) {
        CondorSound(1, 4);
        D_8012C4F4 -= 16;
        if (D_8012C4F4 < 0) {
            D_8012C4F4 = 16;
        }
    }
    if (D_8012C39C & 0x4000) {
        CondorSound(1, 4);
        D_8012C4F4 += 16;
        if (D_8012C4F4 > 16) {
            D_8012C4F4 = 0;
        }
    }
    D_8010BB94[6].y = D_8012C438 + (D_8012C4F4 + 76);
}

s32 func_800A6298(void) {
    s32 i;

    if (D_8012C4C0 < D_8012C4C4) {
        D_8012C4C0++;
    } else {
        D_8012C4C0 = D_8012C4C4;
    }
    for (i = 0; i < D_8012C4C0; i++) {
        func_800A71D8();
        if (D_8012C3EC == 0) {
            D_8012C41C = D_8012C4E0;
            func_800AB5BC();
            func_800A427C();
            if (D_8012C5CC == 0) {
                D_8012C41C = -1;
                D_8012C428 = 1;
                D_8012C41C = func_800A1EEC(D_8012C3A4);
                func_800A93A0();
            } else if (D_8012C5CC == 1) {
                D_8012C3EC = 5;
                D_800BE8C0[D_8012C424].unk2D = 1;
                D_8012C3E8 = 1;
            } else {
                D_8012C3EC = 0;
                D_8012C5CC = 0;
                D_8012C42C = 0;
                D_8012C3E8 = 2;
            }
            return 0;
        }
    }
    return 0;
}

s32 func_800A6430(void) {
    s32 i;

    if (D_8012C5C4 != 0) {
        D_8010BB94[10].x = 0xFFF8;
        D_8010BB94[10].y = 0xFFE0 - (((u32)D_8012C5C4 >> 2) % 3);
    } else {
        if (D_8012C4C0 < D_8012C4C4) {
            D_8012C4C0++;
        } else {
            D_8012C4C0 = D_8012C4C4;
        }
        for (i = 0; i < D_8012C4C0; i++) {
            if (D_8012C57C == 4) {
                D_8012C3EC = 0;
            } else {
                func_800A71D8();
            }
            if (D_8012C3EC == 0) {
                D_8012C47C = 1;
                D_8012C484 = 1;
                D_8012C480 = 1;
                D_8012C42C = 0;
                D_8012C41C = -1;
                D_8012C428 = 1;
                D_8012C41C = func_800A1EEC(D_8012C3A4);
                func_800A427C();
                return 0;
            }
        }
    }
    return 0;
}

extern u16 D_8012C43C;

s32 func_800A65BC(void) {
    s16 step;
    s32 i;

    D_8012C42C = 1;
    step = D_8012C5D0;
    if (step == 0) {
        if (D_8012C43C < 0x80) {
            for (i = 0; i < 294; i++) {
                (D_8011CBBC[D_8012C3F0].unk5330 + i)->r0 = D_8012C43C;
                (D_8011CBBC[D_8012C3F0].unk5330 + i)->g0 = D_8012C43C;
                (D_8011CBBC[D_8012C3F0].unk5330 + i)->b0 = D_8012C43C;
            }
            D_8012C43C += 2;
        } else {
            D_8012C43C = 0x80;
            if (D_8011CBBC[0].unk5330[0].clut == D_8011CBBC[1].unk5330[0].clut) {
                D_8012C47C = 1;
                D_8012C484 = 1;
                D_8012C480 = 1;
                D_8012C5D0++;
            }
        }
    } else if (step == 1) {
        if (D_8012C404 == 1 || (D_8012C4B8 -= 2) == -24) {
            D_8012C5D0++;
        }
    } else {
        func_800AB71C(0x4000, D_8012C3A4);
        func_800AB71C(0x4000, D_8012C3A4);
        func_800AB71C(0x4000, D_8012C3A4);
        if (D_8012C438 >= 0x148) {
            D_8012C3EC = 0;
            D_8012C42C = 0;
        }
    }
}

void func_800A6808(CondorUnit* unit) {
    switch (unit->unk06) {
    case 19:
        CondorUnitSound(unit, 0xE3);
        break;
    case 4:
        CondorUnitSound(unit, 0xE4);
        break;
    case 12:
    case 13:
    case 18:
        CondorUnitSound(unit, 0xE1);
        break;
    case 17:
        CondorUnitSound(unit, 0xE8);
        break;
    default:
        CondorUnitSound(unit, 0xE2);
        break;
    }
}

static inline s32 CondorFindFreeTimedSprite(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_8012C5FC[i].timer == 0) {
            return i;
        }
    }
    return 0xFF;
}

static inline s16 CondorFindFreeTimedSpriteIndex(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_8012C5FC[i].timer == 0) {
            return i;
        }
    }
    return 0xFF;
}

s16 func_800A698C(s32 first, s32 second) {
    CondorUnit* unit;
    CondorUnit* other;
    CondorUnit* shot;
    s16 slot;
    s16 total;
    s16 index;

    unit = &D_800BE8C0[first];
    other = &D_800BE8C0[second];
    total = unit->unk2D;
    switch (total) {
    case 1:
        unit->state = 2;
        unit->unk04 |= 2;
        func_800AC498(unit);
        unit->unk2D = 2;
        func_800A6808(unit);
        unit->unk44 = 0xFF;
        slot = func_800B17A0(unit, (s16)unit->unk06);
        if (slot != -1) {
            shot = &D_800BE8C0[slot];
            unit->unk44 = slot;
            shot->state = 7;
            shot->unk1A = 1;
            shot->unk18 = 1;
            shot->unk43 = first;
            if ((s16)func_800AC498(shot) == 0) {
                shot->flags = 0;
            }
        }
        break;
    case 2:
        if (unit->unk2C == 0xFF) {
            unit->state = 0;
            func_800AC498(unit);
            unit->unk2D = 3;
            if (other->flags == 0 || other->unk05 != 0) {
                unit->unk2D = 5;
            }
            if (D_8012C3EC == 5) {
                if (unit->unk44 != 0xFF) {
                    D_800BE8C0[unit->unk44].flags = 0;
                }
            }
        } else if (D_8012C3EC == 5) {
            if (unit->unk44 != 0xFF) {
                CondorUnit* projectile = &D_800BE8C0[unit->unk44];
                if (projectile->flags != 0) {
                    func_800B3644(projectile);
                }
            }
        }
        break;
    case 3:
        slot = CondorFindFreeTimedSpriteIndex();
        if (slot != 0xFF) {
            u8* table;
            u8 percent;
            u16 damage;

            D_8012C5FC[slot].timer = 1;
            table = (u8*)CONDOR_DATA + CONDOR_DATA[12];
            percent = table[unit->unk43 * 20 + other->unk43];
            if (percent != 0) {
                damage = (unit->unk12 * percent) / 100;
            } else {
                damage = 0;
            }
            damage &= 0xFF;
            D_8012C5FC[slot].unk2 = damage;
            D_8012C5FC[slot].x = other->unk48;
            D_8012C5FC[slot].y = other->unk4A;
            func_800A2798(slot, D_8012C5FC[slot].unk2);
        }
        other->unk04 |= 2;
        if (other->state != 2 && other->state != 3) {
            other->state = 3;
            func_800AC498(other);
            unit->unk2D = 4;
        } else {
            unit->unk2D = 5;
        }
        break;
    case 4:
        if (other->unk2C == 0xFF || other->state != 3) {
            if (other->state != 2 && other->state != 3) {
                other->state = 0;
                func_800AC498(other);
            }
            unit->unk2D = 5;
        }
        break;
    case 5:
        unit->unk2D = 0;
        unit->unk2E = 0x78;
        unit->state = 0;
        func_800AC498(unit);
        {
            u8* table = (u8*)CONDOR_DATA + CONDOR_DATA[12];
            u8 percent = table[unit->unk43 * 20 + other->unk43];
            u8 damage;

            total = other->unk10;
            if (percent != 0) {
                damage = (unit->unk12 * percent) / 100;
            } else {
                damage = 0;
            }
            total -= damage;
        }
        if (total < 0) {
            total = 0;
        }
        other->unk10 = total;
        if (D_8012C41C != -1) {
            func_800A427C();
        }
        if (other->flags != 0 && other->unk05 == 0) {
            if (total == 0) {
                if (other->unk06 >= 0x10) {
                    if (D_8012C41C == -1) {
                        D_8012C41C = unit - D_800BE8C0;
                        func_800A427C();
                        D_8012C41C = -1;
                    }
                    index = unit - D_800BE8C0;
                    D_8012C5CC = 0xB;
                    D_8012C5D0 = 0;
                    D_8012C4E0 = index;
                    D_8012AF58 = 0xA;
                    func_800A2FD4((s16)D_800BE8C0[index].unk06, index);
                    D_8012C4E4 = 0;
                    D_8012C4F8 = -8;
                    D_8012C4F0 = -8;
                    D_8012C4FC = 1;
                    D_8012C4F4 = 1;
                    CondorPlaySound(2, 1);
                    CondorPlaySound(0, 2);
                    CondorPlaySound(0, 3);
                    CondorPlaySound(0, 4);
                    D_8012C42C = 1;
                    D_8012C5D0 = 0;
                    D_8012C4B8 = -0x20;
                    func_800A4B2C();
                    D_8012C3EC = 0x11;
                }
                if (other == &D_800BE8C0[unit->unk41]) {
                    unit->unk41 = 0xFF;
                    unit->unk28 = 0;
                    unit->unk26 = 0;
                    unit->unk5A = 0;
                    unit->unk58 = 0;
                    unit->unk04 &= 0xFC;
                }
                if (other->unk05 == 0) {
                    other->unk05 = 0xFF;
                    if (other->unk06 < 0x10) {
                        D_8012C508--;
                    } else {
                        D_8012C50C--;
                    }
                    func_800A2D68();
                }
            } else {
                if (other->state != 2 && other->state != 3) {
                    other->state = 0;
                    func_800AC498(other);
                }
                return 1;
            }
        }
        return 2;
    }
    return 0;
}

void func_800A709C(s32 first, s32 second) {
    D_8012C3EC = 0;
    D_8012C42C = 0;
    D_800BE8C0[first].unk2D = 0;
    D_800BE8C0[second].unk2D = 0;
    if (D_8012C4BC == 0) {
        D_8012C41C = D_8012C424;
        if ((D_800BE8C0[D_8012C41C].flags != 0) && (D_800BE8C0[D_8012C41C].unk05 == 0)) {
            D_8012C428 = 0;
            if (CondorUnitIsActive(&D_800BE8C0[D_8012C41C])) {
                func_800A93A0();
                D_8012C4BC = 0;
                return;
            }
        }
    } else {
        D_8012C3E8 = 1;
        D_8012C41C = -1;
    }
    D_8012C47C = 1;
    D_8012C484 = 1;
    D_8012C480 = 1;
    D_8012C4BC = 0;
}

extern s32 D_8012C3A0;
extern s32 D_8012C54C;
extern s32 D_8012C550;
extern s32 D_8012C554;
extern s32 D_8012C558;
extern s32 D_8012C55C;
extern s32 D_8012C560;
extern s32 D_8012C564;
extern s32 D_8012C568;
void func_800AB6B0(s32 arg0);

void func_800A71D8(void) {
    D_8012C3A0 = 0;
    D_8012C55C += D_8012C54C;
    D_8012C560 += D_8012C550;
    if (D_8012C54C == 0) {
        D_8012C554 = 0;
    } else if (D_8012C55C & 0xFF00) {
        if (D_8012C564 == 0) {
            D_8012C3A0 = 0x2000;
        } else {
            D_8012C3A0 = 0x8000;
        }
        if (D_8012C554 != 0) {
            D_8012C554--;
        } else {
            D_8012C55C = 0;
            D_8012C54C = 0;
        }
    }
    if (D_8012C550 == 0) {
        D_8012C558 = 0;
    } else if (D_8012C560 & 0xFF00) {
        if (D_8012C568 != 0) {
            D_8012C3A0 |= 0x1000;
        } else {
            D_8012C3A0 |= 0x4000;
        }
        if (D_8012C558 != 0) {
            D_8012C558--;
        } else {
            D_8012C560 = 0;
            D_8012C550 = 0;
        }
    }
    D_8012C55C &= 0xFF;
    D_8012C560 &= 0xFF;
    func_800AB6B0(D_8012C3A0);
    if (((D_8012C554 | D_8012C558) & 0xFFFF) == 0) {
        D_8012C3EC = 0;
    }
}

void func_800A73AC(s32 x0, s32 y0, s32 x1, s32 y1) {
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
}

s16 func_800A7584(s16* dir) {
    s16 x;
    s16 y;
    s16 ySign;
    s16 angle; // the quadrant bits first, then the result

    ySign = 0;
    x = dir[0];
    angle = 0;
    if (x < 0) {
        x = -x;
        angle = 1;
    }
    y = dir[1];
    if (y < 0) {
        y = -y;
        ySign = 2;
    }
    angle |= ySign;
    switch (angle) {
    case 0:
        if (x == 0x100) {
            angle = (y << 1) + 0xC00;
        } else {
            angle = 0x1000 - (x << 1);
        }
        break;
    case 1:
        if (y == 0x100) {
            angle = x << 1;
        } else {
            angle = 0x400 - (y << 1);
        }
        break;
    case 2:
        if (y == 0x100) {
            angle = (x << 1) + 0x800;
        } else {
            angle = 0xC00 - (y << 1);
        }
        break;
    case 3:
        if (x == 0x100) {
            angle = (y << 1) + 0x400;
        } else {
            angle = 0x800 - (x << 1);
        }
        break;
    default:
        angle = 0;
        break;
    }
    return angle;
}

void CondorAngleToVector(s32 angle) {
    u16 frac;

    frac = angle & 0x1FF;
    frac >>= 1;
    switch (angle & 0xE00) {
    case 0x200:
        D_8012C544 = -0x100;
        D_8012C548 = 0xFF - frac;
        break;
    case 0x400:
        D_8012C544 = -0x100;
        D_8012C548 = -frac;
        break;
    case 0x600:
        D_8012C544 = frac - 0xFF;
        D_8012C548 = -0x100;
        break;
    case 0x800:
        D_8012C544 = frac;
        D_8012C548 = -0x100;
        break;
    case 0xA00:
        D_8012C544 = 0x100;
        D_8012C548 = frac - 0xFF;
        break;
    case 0xC00:
        D_8012C544 = 0x100;
        D_8012C548 = frac;
        break;
    case 0xE00:
        D_8012C544 = 0xFF - frac;
        D_8012C548 = 0x100;
        break;
    case 0:
        D_8012C544 = -frac;
        D_8012C548 = 0x100;
        break;
    }
}

void func_800A77EC(void) {
    s32 i;
    s16 done;
    s32 timedOut;
    s32 attacker;

    switch (D_8012C3EC) {
    case 2:
        func_800A6298();
        break;
    case 3:
        func_800A6430();
        break;
    case 4:
        func_800A65BC();
        break;
    case 5: {
        s32 defender;
        s16 result;

        attacker = D_8012C424;
        D_8012C5CC = 0;
        defender = D_800BE8C0[attacker].unk41;
        if (CondorUnitIsActive(&D_800BE8C0[attacker])) {
            result = func_800A698C(attacker, defender);
        } else {
            result = 1;
        }
        if (result == 2) {
            func_800A709C(attacker, defender);
        }
        if (result == 1) {
            D_8012C3EC = 6;
            D_800BE8C0[D_800BE8C0[D_8012C424].unk41].unk2D = 1;
        }
        break;
    }
    case 6: {
        s32 defender;
        s16 result;

        defender = D_8012C424;
        attacker = D_800BE8C0[defender].unk41;
        if (CondorUnitIsActive(&D_800BE8C0[defender])) {
            result = func_800A698C(attacker, defender);
            if (result == 2) {
                func_800A709C(attacker, defender);
            }
            if (result != 1) {
                break;
            }
        }
        func_800A709C(attacker, defender);
        break;
    }
    case 7:
        func_800AE384();
        break;
    case 8:
        func_800AEB90();
        break;
    case 9:
        func_800A5E04();
        break;
    case 10:
        func_800A6048();
        break;
    case 11: {
        s16 timer = D_8012C5D0 + 1;

        timedOut = timer > 600;
        D_8012C5D0 = timer;
        D_8012C4B8++;
        done = timedOut;
        if (D_8012C4B8 >= 64) {
            D_8012C4B8 = 64;
            if (D_8012C39C & 0x60) {
                done = timedOut + 1;
            }
        }
        if (done) {
            D_8012C408 = 4;
        }
        break;
    }
    case 12:
        if (D_8012C5D0 < 360) {
            D_8012C5D0++;
            D_8012C4B8++;
            if (D_8012C4B8 >= 64) {
                D_8012C4B8 = 64;
            }
        } else {
            D_8012C408 = 5;
        }
        break;
    case 13:
        if (D_8012C4C0 < D_8012C4C4) {
            D_8012C4C0++;
        } else {
            D_8012C4C0 = D_8012C4C4;
        }
        for (i = 0; i < D_8012C4C0; i++) {
            func_800A71D8();
        }
        break;
    case 14:
        func_800A5B64();
        break;
    case 16:
        func_800AEDE0();
        break;
    case 17:
        D_8012C4B8 += 4;
        if (D_8012C4B8 < D_8012C4DC) {
            break;
        }
        D_8012C4B8 = D_8012C4DC;
    case 1:
        D_8012C3EC = 0;
        break;
    }
}

// The direction from one point to another, as an angle. The slope code is the
// body of func_800A73AC.
s16 func_800A7BF4(SVECTOR* from, SVECTOR* to) {
    SVECTOR dir;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;

    x0 = from->vx + 0x4000;
    x1 = to->vx + 0x4000;
    y0 = from->vy + 0x4000;
    y1 = to->vy + 0x4000;
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
    dir.vx = D_8012C544;
    dir.vy = D_8012C548;
    dir.vz = 0;
    return func_800A7584(&dir.vx);
}

extern s16 D_8012C5A4;
extern s16 D_8012C5A8;
extern s16 D_8012C5AC;

// Whether an angle lies outside the arc between two others. An arc of half a
// turn or more is taken the other way round.
static inline s32 CondorAngleOutside(s16 angle, s16 first, s16 second) {
    s16 high;
    s16 low;

    if (first >= second) {
        high = first;
        low = second;
    } else {
        high = second;
        low = first;
    }
    if (high - low < 0x800) {
        if (high < angle || angle < low) {
            return 1;
        }
    } else if (angle < high && low < angle) {
        return 1;
    }
    return 0;
}

s16 func_800A7E20(CondorZone* zone, s16 x, s16 y) {
    SVECTOR point;

    point.vx = x;
    point.vy = y;
    point.vz = 0;
    D_8012C5A4 = func_800A7BF4(&zone->unk28, &point);
    D_8012C5A8 = func_800A7BF4(&zone->unk28, &zone->unk30);
    D_8012C5AC = func_800A7BF4(&zone->unk28, &zone->unk38) + 8;
    if (CondorAngleOutside(D_8012C5A4, D_8012C5A8, D_8012C5AC)) {
        return 1;
    }
    D_8012C5A4 = func_800A7BF4(&zone->unk30, &point);
    D_8012C5A8 = func_800A7BF4(&zone->unk30, &zone->unk38);
    D_8012C5AC = func_800A7BF4(&zone->unk30, &zone->unk28);
    return CondorAngleOutside(D_8012C5A4, D_8012C5A8, D_8012C5AC);
}

s16 func_800A8004(CondorUnit* unit) {
    CondorZone* zone;
    u16 x;
    u16 y;
    u16 right;
    u16 down;
    s16 i;

    zone = D_8010C33C;
    x = unit->unk50;
    y = unit->unk52;
    right = x + 0x4000;
    down = y + 0x4000;
    for (i = 0; i < D_8012C518; i++, zone++) {
        if (((s16)right >= zone->left) && ((s16)right <= zone->right) && ((s16)down >= zone->top) &&
            ((s16)down <= zone->bottom) && (func_800A7E20(zone, x, y) == 0)) {
            unit->unk60 = zone->unk48;
            unit->unk64 = zone->unk4A;
            return i;
        }
    }
    return -1;
}

// The zone's index when the unit stands inside it, or -1. The test is the one
// func_800A8004 makes for every zone.
static inline s16 CondorUnitInZone(CondorUnit* unit, s16 index) {
    CondorZone* zone;
    u16 x;
    u16 y;
    u16 right;
    u16 down;

    x = unit->unk50;
    y = unit->unk52;
    right = x + 0x4000;
    down = y + 0x4000;
    zone = &D_8010C33C[index];
    if (((s16)right < zone->left) || ((s16)right > zone->right) || ((s16)down < zone->top) ||
        ((s16)down > zone->bottom) || (func_800A7E20(zone, x, y) != 0)) {
        return -1;
    }
    return index;
}

// The zone the unit stands in: the three neighbours of its last zone first,
// then a search of all zones.
s16 func_800A8158(CondorUnit* unit) {
    s32 zone;

    zone = CondorUnitInZone(unit, D_8010C33C[unit->unk0A].unk20);
    if (zone == -1) {
        zone = CondorUnitInZone(unit, D_8010C33C[unit->unk0A].unk22);
        if (zone == -1) {
            zone = CondorUnitInZone(unit, D_8010C33C[unit->unk0A].unk24);
            if (zone == -1) {
                return func_800A8004(unit);
            }
        }
    }
    return zone;
}

// Which of the three sides of a zone has no neighbour: 1 to 3, or 0 for none.
static inline s16 CondorZoneOpenSide(CondorZone* zone) {
    if (zone->unk20 == -1) {
        return 1;
    }
    if (zone->unk22 == -1) {
        return 2;
    }
    if (zone->unk24 == -1) {
        return 3;
    }
    return 0;
}

s32 func_800A8454(CondorUnit* unit) {
    SVECTOR pos;
    SVECTOR target;
    CondorZone* zone;
    s16 side;
    s16 angle;
    s16 turn;

    zone = &D_8010C33C[unit->unk0A];
    pos.vx = unit->unk50;
    pos.vy = unit->unk52;
    pos.vz = 0;
    target.vx = D_8012C59C.vx;
    target.vy = D_8012C59C.vy;
    target.vz = 0;
    side = CondorZoneOpenSide(zone);
    switch (side) {
    case 1:
        angle = func_800A7BF4(&zone->unk28, &zone->unk30);
        break;
    case 2:
        angle = func_800A7BF4(&zone->unk30, &zone->unk38);
        break;
    case 3:
        angle = func_800A7BF4(&zone->unk38, &zone->unk28);
        break;
    }
    if (side == 0) {
        return 0;
    }
    turn = 0x1000 - (func_800A7584((s16*)&unit->unk58) & 0xFFF);
    turn += angle;
    if (((s16)(turn + 0x400) & 0xFFF) >= 0x800) {
        angle = ((angle + 0x800) & 0xFFF) - 0x40;
    } else {
        angle += 0x40;
    }
    CondorAngleToVector((s16)angle);
    unit->unk58 = D_8012C544;
    unit->unk5A = D_8012C548;
    return 1;
}

// Checks whether another unit blocks movement along the selected sides.
static inline s32 CondorBlockedBefore(
    u16 pos, u16 otherPos, s32 span, s16 cross, s16 otherCross, s32 crossSpan, s32 otherCrossSpan, s32 flag) {
    if ((s16)pos > (s16)otherPos) {
        if ((s16)otherPos == (s16)pos - span) {
            if (cross >= otherCross) {
                if (cross - crossSpan < otherCross) {
                    return 0;
                }
            } else if (otherCross - otherCrossSpan < cross) {
                return 0;
            }
        }
    }
    return flag;
}

static inline s32 CondorBlockedAfter(
    u16 pos, u16 otherPos, s32 otherSpan, s16 cross, s16 otherCross, s32 crossSpan, s32 otherCrossSpan, s32 flag) {
    if ((s16)pos < (s16)otherPos) {
        if ((s16)pos == (s16)otherPos - otherSpan) {
            s32 overlap;

            if (cross >= otherCross) {
                overlap = cross - crossSpan < otherCross;
            } else {
                overlap = otherCross - otherCrossSpan < cross;
            }
            if (overlap) {
                return 0;
            }
        }
    }
    return flag;
}

s16 func_800A85DC(CondorUnit* unit, CondorUnit* other, s16 sides) {
    s32 vertical;
    s32 horizontal;
    u16 x;
    u16 y;
    u16 otherX;
    u16 otherY;
    s32 height;
    s32 otherHeight;
    u32 halfWidth;
    s16 direction;

    vertical = sides & 3;
    horizontal = sides & 12;
    direction = sides - 1;
    x = unit->unk48;
    y = unit->unk4A;
    otherX = other->unk48;
    otherY = other->unk4A;
    height = unit->height;
    otherHeight = other->height;
    halfWidth = (u32)(unit->width + other->width) >> 1;
    switch (direction) {
    case 0:
        vertical = CondorBlockedBefore(y, otherY, height, x, otherX, halfWidth, halfWidth, 1);
        return vertical | horizontal;
    case 1:
        vertical = CondorBlockedAfter(y, otherY, otherHeight, x, otherX, halfWidth, halfWidth, 2);
        break;
    case 3:
        vertical = CondorBlockedBefore(x, otherX, halfWidth, y, otherY, height, otherHeight, 4);
        break;
    case 7:
        vertical = CondorBlockedAfter(x, otherX, halfWidth, y, otherY, height, otherHeight, 8);
        break;
    case 4:
        vertical = CondorBlockedBefore(y, otherY, height, x, otherX, halfWidth, halfWidth, 1);
        horizontal = CondorBlockedBefore(x, otherX, halfWidth, y, otherY, height, otherHeight, 4);
        break;
    case 8:
        vertical = CondorBlockedBefore(y, otherY, height, x, otherX, halfWidth, halfWidth, 1);
        horizontal = CondorBlockedAfter(x, otherX, halfWidth, y, otherY, height, otherHeight, 8);
        break;
    case 5:
        vertical = CondorBlockedAfter(y, otherY, otherHeight, x, otherX, halfWidth, halfWidth, 2);
        horizontal = CondorBlockedBefore(x, otherX, halfWidth, y, otherY, height, otherHeight, 4);
        break;
    case 9:
        vertical = CondorBlockedAfter(y, otherY, otherHeight, x, otherX, halfWidth, halfWidth, 2);
        horizontal = CondorBlockedAfter(x, otherX, halfWidth, y, otherY, height, otherHeight, 8);
        break;
    }
    return vertical | horizontal;
}

// It tests the unit's step against every unit of the hit list and slides the
// unit one pixel along the side that blocks it. Returns 0x80 when nothing is in
// the way, 1 when the unit slid, 0 when it stays.
s16 func_800A8AA8(CondorUnit* unit) {
    s16 sides;
    s16 blocked;
    s16 count;
    s16 i;

    count = 0;
    blocked = 0;
    sides = 0;
    if ((s16)unit->unk5A != 0) {
        if ((s16)unit->unk5A < 0) {
            sides = 1;
        } else {
            sides = 2;
        }
    }
    if ((s16)unit->unk58 != 0) {
        if ((s16)unit->unk58 < 0) {
            sides |= 4;
        } else {
            sides |= 8;
        }
    }
    for (i = 0; i < D_8012B85C; i++) {
        blocked |= func_800A85DC(unit, D_8012B75C[i].unit, sides);
        if (blocked != 0) {
            count++;
        }
    }
    if ((blocked == 0) && (count == 0)) {
        if (!(unit->flags & 8)) {
            return 0x80;
        }
        blocked = unit->unk42;
    }
    if ((blocked & 3) && (blocked & 0xC)) {
        return 0;
    }
    if (sides != blocked) {
        i = 1;
        switch (blocked) {
        case 1:
        case 2:
            if ((s16)unit->unk5A < 0) {
                unit->unk4A--;
                unit->unk52--;
            }
            if ((s16)unit->unk5A > 0) {
                unit->unk4A++;
                unit->unk52++;
            }
            break;
        case 4:
        case 8:
            if ((s16)unit->unk58 < 0) {
                unit->unk48--;
                unit->unk50--;
            }
            if ((s16)unit->unk58 > 0) {
                unit->unk48++;
                unit->unk50++;
            }
            break;
        case 0:
        default:
            i = 0;
            break;
        }
    } else {
        return 0;
    }
    if (i != 0) {
        unit->unk42 = blocked;
        unit->flags |= 8;
    }
    return i;
}

// Opens the selection panel and moves the selected units into its rows.
extern u8 D_8012C67C[];
extern u8 D_8012C69C[];
s32 func_800A9B20(u8* first, u8* second);
void CondorUpdateUnits(void);

void func_800A8D08(void) {
    CondorSelection* record = D_8012BA88;
    CondorHit* hit = D_8012B75C;
    CondorUnit* unit;
    s16 count;
    s16 halfWidth;
    s16 width;
    s16 x;
    s16 y;
    s16 nextX;
    s16 nextY;
    s16 firstX;
    s16 i;
    s16 selected;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;

    count = D_8012B85C;
    D_8012C014 = 0;
    D_8012C010 = 0;
    D_8012C00C = 0;
    D_8012C008 = count;
    if (count >= 8) {
        halfWidth = 96;
        D_8012C4D4 = 256;
        D_8012C4D8 = (s16)(count / 7) * 32 + 48;
    } else {
        halfWidth = (count / 2) * 32;
        D_8012C4D4 = count * 32 + 32;
        if (!(count & 1)) {
            halfWidth -= 16;
            D_8012C4D4 = count * 32 + 16;
        }
        D_8012C4D8 = 48;
    }
    if (D_8012C3E8 != 3) {
        x = ((u16*)D_8012C3A4)[0];
        y = ((u16*)D_8012C3A4)[1];
    } else {
        x = ((u16*)D_8012C3AC)[0];
        y = ((u16*)D_8012C3AC)[1];
    }
    if (x - D_8012C434 - halfWidth < 65) {
        x = halfWidth + D_8012C434 + 64;
    } else {
        width = D_8012C4D4;
        if (x + width - D_8012C434 - halfWidth >= 272) {
            x = halfWidth + (D_8012C434 + 320 - width) - 8;
        }
    }
    nextX = x - (s16)(halfWidth + 256);
    nextY = y - 496;
    D_8012C4CC = x - halfWidth - 16;
    D_8012C4D0 = y - 16;
    firstX = nextX;
    for (i = 0; i < D_8012C008; record++, i++, hit++) {
        unit = hit->unit;
        if (unit - D_800BE8C0 == D_8012C41C) {
            D_8012C00C = i;
        }
        record->x = record->savedPosition.vx = unit->unk50;
        record->y = record->savedPosition.vy = unit->unk52;
        record->z = record->savedPosition.vz = unit->unk54;
        record->unit = hit->unit;
        record->index = unit - D_800BE8C0;
        record->unk20 = unit->unk62;
        record->angle = unit->unk34;
        x1 = nextX + 256;
        y1 = nextY + 512;
        x0 = unit->unk48;
        y0 = unit->unk4A;
        D_8012C560 = 0;
        D_8012C55C = 0;
        D_8012C568 = 0;
        D_8012C564 = 0;
        D_8012C554 = x1 - x0;
        if (D_8012C554 < 0) {
            D_8012C564 = 1;
            D_8012C554 = -D_8012C554;
        }
        D_8012C558 = y1 - y0;
        if (D_8012C558 < 0) {
            D_8012C568 = 1;
            D_8012C558 = -D_8012C558;
        }
        if (D_8012C554 >= D_8012C558) {
            D_8012C544 = 0x100;
            if ((D_8012C558 << 8) == 0) {
                D_8012C548 = 1;
            } else {
                D_8012C548 = (D_8012C558 << 8) / D_8012C554;
            }
            if (D_8012C548 == 0) {
                D_8012C548 = 1;
            }
        } else {
            D_8012C548 = 0x100;
            if ((D_8012C554 << 8) == 0) {
                D_8012C544 = 1;
            } else {
                D_8012C544 = (D_8012C554 << 8) / D_8012C558;
            }
            if (D_8012C544 == 0) {
                D_8012C544 = 1;
            }
        }
        if (D_8012C564 != 0) {
            D_8012C544 = -D_8012C544;
        }
        if (D_8012C568 != 0) {
            D_8012C548 = -D_8012C548;
        }
        record->dx = D_8012C544;
        record->dy = D_8012C548;
        record->fractionX = record->fractionY = 0;
        record->target.vx = nextX;
        record->target.vy = nextY;
        unit->unk54 = D_8012C388 - 80;
        unit->unk62 = 0;
        nextX += 32;
        if (i == 6 || i == 13) {
            nextX = firstX;
            nextY += 32;
        }
    }
    D_8012C3EC = 15;
    D_8012C42C = 1;
    if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 > 80) {
        D_8012C488 = 1;
    } else {
        D_8012C488 = 3;
    }
    D_8012C47C = 2;
    D_8012C484 = 1;
    D_8012C480 = 1;
    D_8012C018 = D_8012C41C;
    record = &D_8012BA88[D_8012C00C];
    selected = record->unit - D_800BE8C0;
    D_8012C41C = selected;
    func_800A2FD4((s16)D_800BE8C0[selected].unk06, selected);
    func_800A427C();
    while (D_8012C014 == 0) {
        func_800A9B20(D_8012C67C, D_8012C69C);
        func_800B7874();
        func_800A5258();
        CondorUpdateUnits();
        func_800B9668();
    }
}

s32 func_800A93A0(void) {
    if (D_8012C404 == 1) {
        return 1;
    }
    if (D_8012C41C == -1) {
        return 0;
    }
    func_800A427C();
    D_8012C3E8 = 2;
    D_8012C4E4 = 0;
    D_8012C4F8 = -8;
    D_8012C4F0 = -8;
    D_8012C4FC = 1;
    D_8012C4F4 = 1;
    if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 > 0x50) {
        D_8012C488 = 1;
    } else {
        D_8012C488 = 3;
    }
    D_8012C47C = 2;
    D_8012C484 = 1;
    D_8012C480 = 1;
    func_800AB5BC();
    return 0;
}

s32 CondorTrySpawn(void) {
    CondorPoint at;

    if (D_8012C3EC == 0) {
        if ((D_8012C5CC == 0) && (D_8012C41C == -1)) {
            if (D_8012C508 < 0x14) {
                if (D_8012C404 == 1) {
                    if (((s16*)D_8012C3A4)[1] >= 0x2A0) {
                        return 1;
                    }
                } else if (((s16*)D_8012C3A4)[1] >= D_8012C530) {
                    return 1;
                }
                {
                    at.z = -0x28;
                    at.x = *(u16*)D_8012C3A4;
                    at.y = 0x400 - ((u16*)D_8012C3A4)[1];
                    if (func_800AC5C0(0, &at) != 1) {
                        D_8012C5C0 = 1;
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

void CondorClearSelection(void) {
    D_8012C41C = -1;
    D_8012C524 = 256;
    D_8012C528 = 0;
}

static inline void CondorShadeTiles(s32 paletteY, s32 shade) {
    CondorDrawBuffer* buffer;
    SPRT_16* tile;
    u16 clut;
    s32 row;
    s32 column;

    buffer = D_80129F34;
    clut = GetClut(0, paletteY);
    tile = buffer->unk5330;
    for (row = 0; row < 14; row++) {
        for (column = 0; column < 21; tile++, column++) {
            tile->clut = clut;
            tile->r0 = tile->g0 = tile->b0 = shade;
        }
    }
}

void func_800A95E8(void) {
    u16 palette[256];
    s16 i;

    for (i = 0; i < 256; i++) {
        palette[i] = 0;
    }
    g_AkaoCmd.opcode = 43;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 1;
    AkaoExec();
    g_AkaoCmd.opcode = 40;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = 41;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = 42;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    D_8012AF3C.x = 0x140;
    D_8012AF3C.w = 0xA0;
    D_8012AF3C.y = 0;
    D_8012AF3C.h = 0xDC;
    D_8012C458 = D_8012C434;
    D_8012C45C = D_8012C438;
    StoreImage(&D_8012AF3C, (u_long*)0x80150220);
    DrawSync(0);
    D_8012AF3C.x = 0;
    D_8012AF3C.y = 0x1F0;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 1;
    StoreImage(&D_8012AF3C, (u_long*)0x80150014);
    DrawSync(0);
    D_8012AF3C.x = 0;
    D_8012AF3C.y = 0x1F0;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 1;
    LoadImage(&D_8012AF3C, (u_long*)palette);
    DrawSync(0);
    CondorShadeTiles(0x1F8, 0x80);
    func_800B7874();
    func_800B9668();
    CondorShadeTiles(0x1F8, 0x80);
    func_800B7874();
    func_800B9668();
    CondorShadeTiles(0x1F8, 0x80);
    func_800B7874();
    func_800B9668();
    D_8012C3EC = 14;
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    D_8012C438 = 6;
    D_8012C434 = 0;
    D_8012AF3C.x = 0x140;
    D_8012AF3C.w = 0xA0;
    D_8012AF3C.y = 0;
    D_8012AF3C.h = 0xDC;
    LoadImage(&D_8012AF3C, (u_long*)0x80168220);
    DrawSync(0);
    D_8012AF3C.x = 0;
    D_8012AF3C.y = 0x1F0;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 1;
    LoadImage(&D_8012AF3C, (u_long*)0x80168014);
    DrawSync(0);
    CondorShadeTiles(0x1F0, 0xA0);
    func_800B7874();
    func_800B9668();
    CondorShadeTiles(0x1F0, 0xA0);
    func_800B7874();
    func_800B9668();
    CondorShadeTiles(0x1F0, 0xA0);
    func_800B7874();
    func_800B9668();
    VSync(0);
    SetDispMask(1);
}

// Handles the input frame, unit selection, cursor movement and menu transitions.
extern u16 D_8012C454;
extern s32 D_8012C394;
extern s16 D_8012C4E8;
extern u16 D_8012C3C4[2];
extern s16 D_8012C5D4;
s32 func_800AC68C(s16 kind, CondorPoint* at);
void func_800AB5BC(void);
void func_800AD288(void);
void func_800AD02C(void);
static inline void CondorScrollTo(s32 x0, s32 y0, s32 x1, s32 y1) {
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
}

static inline void CondorScrollDifference(s32 dx, s32 y0, s32 y1) {
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = dx;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
}

static inline void CondorMoveCursor(void) {
    D_8012C454 += 1;
    if ((u16)D_8012C454 >= 0x11U) {
        D_8012C454 = 0x10;
    }
    func_800AB6B0(D_8012C390);
    if ((u16)D_8012C454 >= 3U) {
        func_800AB6B0(D_8012C390);
        if ((u16)D_8012C454 >= 4U) {
            func_800AB6B0(D_8012C390);
            func_800AB6B0(D_8012C390);
        }
    }
}

s32 func_800A9B20(u8* first, u8* second) {
    CondorPoint spawn;
    CondorUnit* unit;
    s32 pressed;
    s32 previous;
    s32 newPress;
    s32 heldDirection;
    s32 exiting;
    s32 mode;
    s32 hitCount;
    s32 direction;
    s32 wasMoving;
    s16 hit;
    s16 delay;
    s16 unitX;
    s16 unitY;
    s32 scrollDX;
    s32 from;
    s32 to;
    u8 marker;

    pressed = InputReadPadsRaw();
    previous = D_8012C394;
    D_8012C390 = pressed;
    D_8012C394 = pressed;
    D_8012C398 = 0;
    newPress = (pressed ^ previous) & pressed;
    exiting = 0;
    if (D_8012C408 != 0) {
        exiting = D_8012C408;
    }
    heldDirection = pressed & 0xF00F;
    D_8012C39C = newPress;
    if (heldDirection != 0) {
        if (newPress & 0xF00F) {
            D_8012C4E8 = 0xA;
            D_8012C398 = newPress;
        }
        delay = D_8012C4E8 - 1;
        D_8012C4E8 = delay;
        if (delay < 0) {
            D_8012C4E8 = 3;
            D_8012C398 = heldDirection;
        }
    } else {
        D_8012C4E8 = 0xA;
    }
    if (D_8012C3EC != 0) {
        func_800A77EC();
    } else if (D_8012C5CC != 0) {
        if (D_8012C39C & 0xA0) {
            if (D_8012C39C & 0x20) {
                D_8012C4BC = 0;
            } else {
                D_8012C4BC = 1;
            }
            unit = &D_800BE8C0[D_8012C4E0];
            CondorScrollTo(((s16*)D_8012C3A4)[0], ((s16*)D_8012C3A4)[1], unit->unk48, unit->unk4A);
            D_8012C3EC = 2;
            D_8012C4C0 = 1;
            D_8012C4C4 = 0x10;
            D_8012C54C = D_8012C544;
            D_8012C550 = D_8012C548;
        }
        if (D_8012C39C & 0x50) {
            D_8012C47C = 1;
            D_8012C484 = 1;
            D_8012C480 = 1;
            D_8012C42C = 0;
            D_8012C5CC = 0;
            func_800A2FD4((s16)D_800BE8C0[D_8012C41C].unk06, D_8012C41C);
        }
    } else {
        if (D_8012C39C & 0x20) {
            mode = D_8012C3E8;
            switch (mode) {
            case 3:
                if (*(u16*)&D_8012C5C0 != 0) {
                    g_AkaoCmd.opcode = 0x2B;
                    D_8012C5C0 = 0;
                    g_AkaoCmd.params[0] = 0x40;
                    g_AkaoCmd.params[1] = 1;
                    AkaoExec();
                    D_8012C010 = 0;
                    func_800AD288();
                    if (D_8012C010 != 2) {
                        // from and to hold the X pair, then the Y pair.
                        from = ((DVECTOR*)D_8012C3AC)->vx;
                        to = ((s16*)D_8012C3A4)[0];
                        scrollDX = to - from;
                        from = ((DVECTOR*)D_8012C3AC)->vy;
                        to = ((s16*)D_8012C3A4)[1];
                        D_8012C41C = -1;
                        D_8012C42C = 1;
                        D_8012C5C4 = 0x1E;
                        D_8010BB94[10].x = 0xFFF8;
                        D_8010BB94[10].y = 0xFFE7;
                        D_8012C524 = 0x100;
                        D_8012C528 = 0;
                        D_8012C3EC = mode;
                        D_8012C3E8 = 1;
                        CondorScrollDifference(scrollDX, from, to);
                        D_8012C4C0 = 1;
                        D_8012C4C4 = 0x10;
                        D_8012C54C = D_8012C544;
                        D_8012C550 = D_8012C548;
                    }
                } else {
                    g_AkaoCmd.opcode = 0x2B;
                    g_AkaoCmd.params[0] = 0x40;
                    g_AkaoCmd.params[1] = mode;
                    AkaoExec();
                }
                break;
            case 2:
                g_AkaoCmd.opcode = 0x2B;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 1;
                AkaoExec();
                g_AkaoCmd.opcode = 0x28;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                g_AkaoCmd.opcode = 0x29;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                g_AkaoCmd.opcode = 0x2A;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                func_800AD02C();
                break;
            case 1:
                if (D_8012C41C != -1) {
                    g_AkaoCmd.opcode = 0x2B;
                    g_AkaoCmd.params[0] = 0x40;
                    g_AkaoCmd.params[1] = mode;
                    AkaoExec();
                    func_800A1EEC(D_8012C3A4);
                    hitCount = D_8012B85C;
                    if (hitCount != 0) {
                        if (hitCount == mode) {
                            if (((u16)D_800BE8C0[D_8012C41C].unk06 < 0x10U) && (D_8012C404 != hitCount) &&
                                (D_8012C41C != -1)) {
                                func_800A427C();
                                D_8012C3E8 = 2;
                                D_8012C4E4 = 0;
                                D_8012C4F8 = -8;
                                D_8012C4F0 = -8;
                                D_8012C4FC = 1;
                                D_8012C4F4 = 1;
                                if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 >= 0x51U) {
                                    D_8012C488 = 1;
                                } else {
                                    D_8012C488 = 3;
                                }
                                D_8012C47C = 2;
                                D_8012C484 = 1;
                                D_8012C480 = 1;
                                func_800AB5BC();
                            }
                        } else {
                            func_800A8D08();
                        }
                    }
                } else {
                    D_8012C498 = 0xC0;
                    if (*(u16*)&D_8012C5C0 != 0) {
                        D_8012C464 = (u16)D_8012C464 + 1;
                    } else {
                        g_AkaoCmd.opcode = 0x2B;
                        g_AkaoCmd.params[0] = 0x40;
                        g_AkaoCmd.params[1] = 3;
                        AkaoExec();
                    }
                }
                break;
            }
        }
        if (D_8012C39C & 0x40) {
            if (D_8012C404 == 1) {
                g_AkaoCmd.opcode = 0x2B;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 1;
                AkaoExec();
                D_8012C3EC = 10;
                D_8012C42C = 1;
                D_8012C41C = -1;
                if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 > 80) {
                    D_8012C488 = 1;
                } else {
                    D_8012C488 = 3;
                }
                D_8012C47C = 2;
                D_8012C484 = 1;
                D_8012C480 = 1;
                D_8012AF3C.x = 960;
                D_8012AF3C.y = 224;
                D_8012C4F4 = 16;
                D_8012AF3C.w = 64;
                D_8012AF3C.h = 16;
                D_8010BB94[6].x = D_8012C434 + 48;
                D_8010BB94[6].y = D_8012C438 + 92;
                LoadImage(&D_8012AF3C, (u_long*)0x80196840);
                func_800A2FD4(-1, 0);
            } else {
                switch (D_8012C3E8) {
                case 2:
                    g_AkaoCmd.opcode = 0x2B;
                    g_AkaoCmd.params[0] = 0x40;
                    g_AkaoCmd.params[1] = 4;
                    AkaoExec();
                    D_8012C3E8 = 1;
                    D_8012C47C = 1;
                    D_8012C484 = 1;
                    D_8012C480 = 1;
                    break;
                case 3:
                    g_AkaoCmd.opcode = 0x2B;
                    g_AkaoCmd.params[0] = 0x40;
                    g_AkaoCmd.params[1] = 4;
                    AkaoExec();
                    D_8012C3EC = 2;
                    CondorScrollTo(((DVECTOR*)D_8012C3AC)->vx, ((DVECTOR*)D_8012C3AC)->vy, ((s16*)D_8012C3A4)[0],
                                   ((s16*)D_8012C3A4)[1]);
                    D_8012C4C0 = 1;
                    D_8012C4C4 = 16;
                    D_8012C54C = D_8012C544;
                    D_8012C550 = D_8012C548;
                    break;
                }
            }
        }
        if (D_8012C3E8 < 2) {
            D_8012C5C0 = 0;
            if (D_8012C390 & 0xF000) {
                CondorMoveCursor();
                if (D_8012C390 & 0x80) {
                    CondorMoveCursor();
                }
                CondorTrySpawn();
                D_8012C41C = -1;
                D_8012C524 = 0x100;
                D_8012C528 = 0;
                D_8012C428 = 1;
            } else {
                wasMoving = D_8012C428;
                D_8012C454 = 0;
                if (wasMoving == 1) {
                    D_8012C428 = 0;
                    D_8012C41C = func_800A1EEC(D_8012C3A4);
                    func_800A427C();
                    D_8012C3C4[0] = (u16)((s16*)D_8012C3A4)[0];
                    D_8012C3C4[1] = (u16)((s16*)D_8012C3A4)[1];
                    if (D_8012C41C != -1) {
                        if (D_800BE8C0[D_8012C41C].flags == 0) {
                            D_8012C41C = -1;
                        }
                        if (D_8012C41C != -1) {
                            if (D_8012C41C >= 0x14) {
                                *(s32*)&D_8012C51C = (s32)wasMoving;
                            } else {
                                *(s32*)&D_8012C51C = 0;
                            }

                            unitX = D_800BE8C0[D_8012C41C].unk48;
                            direction = (unitX < (s16)D_8012C3C4[0]) << 0xF;
                            if ((s16)D_8012C3C4[0] < unitX) {
                                direction |= 0x2000;
                            }
                            unitY = D_800BE8C0[D_8012C41C].unk4A;
                            if (unitY < (s16)D_8012C3C4[1]) {
                                direction |= 0x1000;
                            }
                            if ((s16)D_8012C3C4[1] < unitY) {
                                direction |= 0x4000;
                            }
                            D_8012C3C4[0] = (u16)((s16*)D_8012C3A4)[0];
                            D_8012C3C4[1] = (s16)((s16*)D_8012C3A4)[1];
                            if (direction != 0) {
                                func_800AB6B0(direction);
                            }

                            ((s16*)D_8012C3A4)[0] = (s16)D_800BE8C0[D_8012C41C].unk48;
                            ((s16*)D_8012C3A4)[1] = (u16)D_800BE8C0[D_8012C41C].unk4A;
                        }
                    }
                }
                CondorTrySpawn();
                if (D_8012C41C != -1) {
                    D_8012C3C4[0] = (u16)((s16*)D_8012C3A4)[0];
                    D_8012C3C4[1] = (s16)((s16*)D_8012C3A4)[1];
                    unitX = D_800BE8C0[D_8012C41C].unk48;
                    direction = (unitX < (s16)(u16)((s16*)D_8012C3A4)[0]) << 0xF;
                    if ((s16)(u16)((s16*)D_8012C3A4)[0] < unitX) {
                        direction |= 0x2000;
                    }
                    unitY = D_800BE8C0[D_8012C41C].unk4A;
                    if (unitY < (s16)((s16*)D_8012C3A4)[1]) {
                        direction |= 0x1000;
                    }
                    if ((s16)((s16*)D_8012C3A4)[1] < unitY) {
                        direction |= 0x4000;
                    }
                    D_8012C3C4[0] = (u16)((s16*)D_8012C3A4)[0];
                    D_8012C3C4[1] = (s16)((s16*)D_8012C3A4)[1];
                    if (direction != 0) {
                        func_800AB6B0(direction);
                    }

                    ((s16*)D_8012C3A4)[0] = (s16)D_800BE8C0[D_8012C41C].unk48;
                    ((s16*)D_8012C3A4)[1] = (u16)D_800BE8C0[D_8012C41C].unk4A;
                }
            }
        } else if (D_8012C3E8 == 2) {
            if (D_8012C398 & 0x1000) {
                g_AkaoCmd.opcode = 0x2B;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 1;
                AkaoExec();
                if (D_8012C4E4 == 0) {
                    D_8012C4E4 = (s16)D_8012C56C;
                    D_8012C4F4 = (u16)D_8012C4FC + (D_8012C56C * 0x10);
                }
                D_8012C4E4 = (u16)D_8012C4E4 - 1;
                D_8012C4F4 = (u16)D_8012C4F4 - 0x10;
            }
            if (D_8012C398 & 0x4000) {
                g_AkaoCmd.opcode = 0x2B;
                g_AkaoCmd.params[0] = 0x40;
                g_AkaoCmd.params[1] = 1;
                AkaoExec();
                if (D_8012C4E4 == (D_8012C56C - 1)) {
                    D_8012C4E4 = -1;
                    D_8012C4F4 = (u16)D_8012C4FC - 0x10;
                }
                D_8012C4E4 = (u16)D_8012C4E4 + 1;
                D_8012C4F4 = (u16)D_8012C4F4 + 0x10;
            }
        } else {
            D_8012C5C0 = 0;
            if (D_8012C390 & 0xF000) {
                CondorMoveCursor();
                if (D_8012C390 & 0x80) {
                    CondorMoveCursor();
                }
                D_8012C57C = 3;
            } else {
                D_8012C454 = 0;
                hit = func_800A1EEC((s32*)&D_8012C3AC);
                *(u16*)&D_8012C420 = hit;
                if (hit != -1) {
                    ((DVECTOR*)D_8012C3AC)->vx = D_800BE8C0[hit].unk48;
                    ((DVECTOR*)D_8012C3AC)->vy = D_800BE8C0[hit].unk4A;
                    if (D_8012C41C != hit) {
                        if (D_800BE8C0[hit].unk06 < 16) {
                            if (D_800BE8C0[D_8012C41C].unk06 == 12) {
                                D_8012C57C = 2;
                            } else {
                                D_8012C57C = 3;
                            }
                        } else {
                            D_8012C57C = 0;
                        }
                    } else {
                        D_8012C57C = 4;
                    }
                } else {
                    D_8012C57C = 3;
                }
            }
            if (D_8012C3EC == 0) {
                spawn.z = -0x28;
                spawn.x = (u16)((DVECTOR*)D_8012C3AC)->vx;
                spawn.y = 0x400 - (u16)((DVECTOR*)D_8012C3AC)->vy;
                if ((s16)func_800AC68C(0, &spawn) != 1) {
                    D_8012C5C0 = 1;
                }
            }
        }
        if ((D_8012C39C & 0x800) && (D_8012C3EC == 0) && (D_8012C404 != 1)) {
            g_AkaoCmd.opcode = 0x2B;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 1;
            AkaoExec();
            D_8012C3EC = 9;
            D_8012C47C = 3;
            D_8012C484 = 1;
            D_8012C480 = 1;
            D_8012C48C = (u16)D_8012C488;
            D_8012C410 = (s16)(u16)D_8012C40C;
            func_800A2D68();
            g_AkaoCmd.opcode = 0x28;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            g_AkaoCmd.opcode = 0x29;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            g_AkaoCmd.opcode = 0x2A;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            D_8012C44C = (u16)((s16*)D_8012C3A4)[0] - D_8012C434;
            D_8012C450 = (u16)((s16*)D_8012C3A4)[1] - D_8012C438;
            ((s16*)D_8012C3A4)[0] = (s16)(D_8012C434 + 0xA0);
            ((s16*)D_8012C3A4)[1] = D_8012C438 + 0x68;
        }
        if ((D_8012C39C & 0x100) && (D_8012C3E8 < 2) && (D_8012C3EC == 0) && (D_8012C404 != 1)) {
            func_800A95E8();
        }
        if (D_8012C39C & 1) {
            g_AkaoCmd.opcode = 0x2B;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 1;
            AkaoExec();
            if (D_8012C5D4 >= 2) {
                D_8012C5D4 -= 1;
            }
        }
        if (D_8012C39C & 2) {
            g_AkaoCmd.opcode = 0x2B;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 1;
            AkaoExec();
            if (D_8012C5D4 < 4) {
                D_8012C5D4 += 1;
            }
        }
        if (D_8012C39C & 4) {
            g_AkaoCmd.opcode = 0x2B;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 1;
            AkaoExec();
            if (D_8012C5D4 >= 2) {
                D_8012C5D4 -= 1;
            }
        }
        if (D_8012C39C & 8) {
            g_AkaoCmd.opcode = 0x2B;
            g_AkaoCmd.params[0] = 0x40;
            g_AkaoCmd.params[1] = 1;
            AkaoExec();
            if (D_8012C5D4 < 4) {
                D_8012C5D4 += 1;
            }
        }
    }
    SetRotMatrix((MATRIX*)first);
    SetTransMatrix((MATRIX*)first);
    return exiting;
}

void func_800AB5BC(void) {
    switch (D_800BE8C0[D_8012C41C].unk13) {
    case 0:
        D_8012C56C = 1;
        D_8012C570 = 2;
        break;
    case 3:
    case 4:
        D_8012C56C = 2;
        D_8012C570 = 5;
        D_8012C574 = 2;
        break;
    case 1:
    case 2:
    case 5:
        D_8012C56C = 1;
        D_8012C570 = 3;
        break;
    case 6:
        D_8012C56C = 2;
        D_8012C570 = 3;
        D_8012C574 = 0;
        break;
    case 7:
    default:
        D_8012C56C = 0;
        break;
    }
}

void func_800AB6B0(s32 arg0) {
    s32* table = D_8012C3A4;

    if (D_8012C5CC == 0) {
        table = D_8012C3AC;
    }
    if ((D_8012C3E8 != 3) && (D_8012C3EC == 0)) {
        table = D_8012C3A4;
    }
    func_800AB71C(arg0, table);
}

// The map scroll in whole steps: [0] across, [1] down.
extern s32 D_8012C6EC[3];

// Moves a point on the map with the pad. The point moves on the screen while
// it is on its own half; past the middle the map scrolls under it, and the
// point moves again when the map is at its edge.
void func_800AB71C(s32 pad, s32* pos) {
    s16 screen[2];
    s32 moved;

    screen[0] = ((u16*)pos)[0] - D_8012C434;
    screen[1] = ((u16*)pos)[1] - D_8012C438;
    if (pad & 0x1000) {
        moved = 0;
        if (screen[1] > 0x68) {
            moved = 1;
        } else {
            D_8012C438--;
            if (D_8012C438 > 0x8000) {
                D_8012C438 = 0;
                moved = 1;
            } else {
                D_8012C6EC[1]++;
            }
        }
        if (moved) {
            screen[1]--;
            if (screen[1] < 0) {
                screen[1] = 0;
            }
        }
    }
    if (pad & 0x4000) {
        moved = 0;
        if (screen[1] < 0x68) {
            moved = 1;
        } else {
            D_8012C438++;
            if (D_8012C438 > 0x324) {
                D_8012C438 = 0x324;
                moved = 1;
            } else {
                D_8012C6EC[1]--;
            }
        }
        if (moved) {
            screen[1]++;
            if (screen[1] > 0xCB) {
                screen[1] = 0xCC;
            }
        }
    }
    if (pad & 0x8000) {
        moved = 0;
        if (screen[0] > 0xA0) {
            moved = 1;
        } else {
            D_8012C434--;
            if (D_8012C434 > 0x8000) {
                D_8012C434 = 0;
                D_8012C6EC[0] &= ~7;
                moved = 1;
            } else {
                D_8012C6EC[0]++;
            }
        }
        if (moved) {
            screen[0]--;
            if (screen[0] < 0) {
                screen[0] = 0;
            }
        }
    }
    if (pad & 0x2000) {
        moved = 0;
        if (screen[0] < 0xA0) {
            moved = 1;
        } else {
            D_8012C434++;
            if (D_8012C434 > 0xC0) {
                D_8012C434 = 0xC0;
                D_8012C6EC[0] &= ~7;
                moved = 1;
            } else {
                D_8012C6EC[0]--;
            }
        }
        if (moved) {
            screen[0]++;
            if (screen[0] > 0x13F) {
                screen[0] = 0x140;
            }
        }
    }
    ((u16*)pos)[0] = screen[0] + D_8012C434;
    ((u16*)pos)[1] = screen[1] + D_8012C438;
}

void func_800ABA58(s32 pad) {
    if (pad & 0x1000) {
        D_8012C438--;
        if (D_8012C438 > 0x8000) {
            D_8012C438 = 0;
        } else {
            D_8012C6EC[1]++;
        }
    }
    if (pad & 0x4000) {
        D_8012C438++;
        if (D_8012C438 > 0x324) {
            D_8012C438 = 0x324;
        } else {
            D_8012C6EC[1]--;
        }
    }
    if (pad & 0x8000) {
        D_8012C434--;
        if (D_8012C434 > 0x8000) {
            D_8012C434 = 0;
            D_8012C6EC[0] &= ~7;
        } else {
            D_8012C6EC[0]++;
        }
    }
    if (pad & 0x2000) {
        D_8012C434++;
        if (D_8012C434 > 0xC0) {
            D_8012C434 = 0xC0;
            D_8012C6EC[0] &= ~7;
        } else {
            D_8012C6EC[0]--;
        }
    }
}

// It builds the triangle list of one model slot from the model data: the colours
// of each triangle, then its three vertices. One variable per step of the header
// walk: retail keeps the base, the vertex offset and the vertex list apart.
void func_800ABC18(CondorUnit* unit, s16 index) {
    CondorTriangles* tri;
    CondorVertex* vertices;
    CondorVertex* vertex;
    CondorFace* face;
    POLY_GT3* poly;
    u16* data;
    u16* ptr;
    u8* model;
    s32 offset;
    s32 count;
    s32 i;

    tri = D_80107C28[index].triangles;
    data = (u16*)0x801B0000;
    ptr = &data[*(s32*)((data[unit->unk06] & ~3) + (s32)&((s32*)data)[unit->unk2B]) >> 1];
    model = (u8*)ptr;
    count = *model;
    ptr++;
    offset = *ptr;
    ptr++;
    D_8012C368[index].triangles = tri;
    D_80107C28[index].count = count;
    D_8012C368[index].count = count;
    vertices = (CondorVertex*)(offset + (s32)model);
    face = (CondorFace*)ptr;
    for (i = 0; i < count; tri++, i++, face++) {
        if (index == 0) {
            poly = &tri->poly[D_8012C3F0];
            poly->r0 = poly->r1 = poly->r2 = unit->unk05;
            poly->g0 = poly->b0 = poly->g1 = poly->b1 = poly->g2 = poly->b2 = 0;
        } else {
            tri->poly[0].r0 = tri->poly[0].r1 = tri->poly[0].r2 = 0x40;
            tri->poly[0].g0 = tri->poly[0].b0 = tri->poly[0].g1 = tri->poly[0].b1 = tri->poly[0].g2 = tri->poly[0].b2 =
                0;
            tri->poly[1].r0 = tri->poly[1].r1 = tri->poly[1].r2 = 0x40;
            tri->poly[1].g0 = tri->poly[1].b0 = tri->poly[1].g1 = tri->poly[1].b1 = tri->poly[1].g2 = tri->poly[1].b2 =
                0;
        }
        vertex = &vertices[face->vertex[0]];
        tri->vertex[0].vx = vertex->vx;
        tri->vertex[0].vy = vertex->vy;
        tri->vertex[0].vz = vertex->vz;
        vertex = &vertices[face->vertex[1]];
        tri->vertex[1].vx = vertex->vx;
        tri->vertex[1].vy = vertex->vy;
        tri->vertex[1].vz = vertex->vz;
        vertex = &vertices[face->vertex[2]];
        tri->vertex[2].vx = vertex->vx;
        tri->vertex[2].vy = vertex->vy;
        tri->vertex[2].vz = vertex->vz;
    }
}

// It builds the triangle list of a unit's shaded model and adds the model to
// the draw list: the colours of each triangle, then its three vertices. With
// D_8012C4C8 set, each corner gets one shade: blue is the largest of its three
// colour bytes, red and green are half of that.
void func_800ABE54(CondorUnit* unit) {
    CondorShadedTriangles* tri;
    CondorVertex* vertices;
    CondorVertex* vertex;
    CondorFace* face;
    POLY_G3* poly;
    u16* data;
    u16* ptr;
    u8* model;
    s32 offset;
    s32 count;
    s32 index;
    s32 i;
    s16 max;

    data = (u16*)0x801B0000;
    ptr = &data[*(s32*)((data[unit->unk06] & ~3) + (s32)&((s32*)data)[unit->unk2B]) >> 1];
    index = unit->unk08;
    tri = D_800C0990[index].triangles;
    model = (u8*)ptr;
    count = *model;
    ptr++;
    offset = *ptr;
    ptr++;
    face = (CondorFace*)ptr;
    D_8012C01C[D_8012C364].triangles = tri;
    D_800C0990[index].count = count;
    D_8012C01C[D_8012C364].faces = face;
    D_8012C01C[D_8012C364].count = count;
    vertices = (CondorVertex*)(offset + (s32)model);
    if (D_8012C4C8 != 0) {
        D_8012C01C[D_8012C364].count = count | 0x8000;
    }
    D_8012C364++;
    for (i = 0; i < count; tri++, face++, i++) {
        poly = &tri->poly[D_8012C3F0];
        if (D_8012C4C8 == 0) {
            poly->r0 = face->unk0[0];
            poly->g0 = face->unk0[1];
            poly->b0 = face->unk0[2];
            poly->r1 = face->unk0[3];
            poly->g1 = face->unk0[4];
            poly->b1 = face->unk0[5];
            poly->r2 = face->unk0[6];
            poly->g2 = face->unk0[7];
            poly->b2 = face->unk0[8];
        } else {
            max = face->unk0[0];
            if (max < face->unk0[1]) {
                max = face->unk0[1];
            }
            if (max < face->unk0[2]) {
                max = face->unk0[2];
            }
            poly->b0 = max;
            poly->r0 = poly->g0 = max >> 1;
            max = face->unk0[3];
            if (max < face->unk0[4]) {
                max = face->unk0[4];
            }
            if (max < face->unk0[5]) {
                max = face->unk0[5];
            }
            poly->b1 = max;
            poly->r1 = poly->g1 = max >> 1;
            max = face->unk0[6];
            if (max < face->unk0[7]) {
                max = face->unk0[7];
            }
            if (max < face->unk0[8]) {
                max = face->unk0[8];
            }
            poly->b2 = max;
            poly->r2 = poly->g2 = max >> 1;
        }
        vertex = &vertices[face->vertex[0]];
        tri->vertex[0].vx = vertex->vx;
        tri->vertex[0].vy = vertex->vy;
        tri->vertex[0].vz = vertex->vz;
        vertex = &vertices[face->vertex[1]];
        tri->vertex[1].vx = vertex->vx;
        tri->vertex[1].vy = vertex->vy;
        tri->vertex[1].vz = vertex->vz;
        vertex = &vertices[face->vertex[2]];
        tri->vertex[2].vx = vertex->vx;
        tri->vertex[2].vy = vertex->vy;
        tri->vertex[2].vz = vertex->vz;
    }
}

// The body of func_800A73AC: the step towards a point, 0x100 on the longer axis.
static inline void CondorSlope(s32 x0, s32 y0, s32 x1, s32 y1) {
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
}

// It takes the next point of the unit's path from the data file and turns the
// unit towards it. Kinds under 16 have no path and face down. A point of 0xFF
// ends the path.
void func_800AC1A8(CondorUnit* unit) {
    u16* path;
    u16 point;

    unit->unk3A = 0;
    unit->unk3B = 0;
    unit->unk58 = 0;
    unit->unk5A = 0;
    unit->unk5C = 0;
    if (unit->unk06 < 0x10) {
        unit->unk5A = 0x100;
        unit->unk26 = 0;
        unit->unk28 = 0;
        unit->unk24 = 0;
        unit->unk34 = func_800A7584((s16*)&unit->unk58);
    } else {
        path = (u16*)((u8*)CONDOR_DATA + CONDOR_DATA[2]);
        path += unit->unk24 >> 8;
        path = (u16*)((u8*)CONDOR_DATA + *path);
        path += unit->unk24 & 0xFF;
        point = *path;
        if ((point & 0xFF) != 0xFF) {
            unit->unk24++;
            unit->unk26 = (point & 0xFF) * 16;
            unit->unk28 = 0x400 - (point >> 8) * 16;
            CondorSlope(unit->unk48, unit->unk4A, unit->unk26, unit->unk28);
            unit->unk58 = D_8012C544;
            unit->unk5A = D_8012C548;
            unit->unk34 = func_800A7584((s16*)&unit->unk58);
        } else {
            unit->unk34 = 0x800;
            unit->unk04 &= 0xFE;
        }
    }
    unit->unk38 = 0;
    unit->unk36 = 0;
}

u32 func_800AC498(CondorUnit* unit) {
    u8* data;
    s32 offset;
    s32 value;
    u16 frame;
    s32 hidden;

    value = unit->unk06;
    data = (u8*)CONDOR_DATA;
    unit->unk2B = 0;
    unit->unk2C = 0;
    unit->unk2D = 0;
    unit->unk2E = 0;
    unit->unk2F = 0;
    unit->unk32 = 0;
    offset = CONDOR_DATA[3];
    offset += value * 16;
    offset += unit->state * 2;
    unit->unk30 = *(u16*)(data + offset);
    if ((unit->unk30 & 0xFF) == 0xFF) {
        return 0;
    }
    frame = *(u16*)(data + (u16)(unit->unk30 + unit->unk32));
    if (frame == 0xFFFF) {
        unit->unk2C = 0xFF;
        func_800ABE54(unit);
        value = 0;
    } else {
        if (frame == 0xFFFE) {
            unit->unk32 = 0;
            frame = *(u16*)(data + unit->unk30);
        }
        hidden = frame & 0x80;
        value = frame & 0xFF;
        if (hidden) {
            value = 0;
        }
        unit->unk2B = value;
        unit->unk2C = frame >> 8;
        if (!hidden) {
            func_800ABE54(unit);
        }
        unit->unk32 += 2;
        value = frame;
    }
    return value;
}

s16 func_800AC5C0(s16 kind, CondorPoint* at) {
    CondorUnit unit;
    CondorUnit* probe;
    u16* data;
    u8* entry;

    probe = &unit;
    probe->unk48 = at->x;
    probe->unk4A = 0x400 - (u16)at->y;
    probe->unk4C = D_8012C388;
    data = CONDOR_DATA;
    entry = (u8*)data + data[0];
    entry += kind * 32;
    probe->unk50 = at->x - 0x100;
    probe->unk52 = 0x200 - (u16)at->y;
    probe->unk54 = D_8012C388;
    probe->width = entry[0xD];
    probe->height = entry[0xE];
    func_800A2414(probe, 0, 0x27);
    if (D_8012B85C == 0) {
        return func_800A8004(probe) == -1;
    }
    return 1;
}

s32 func_800AC68C(s16 kind, CondorPoint* at) {
    CondorUnit unit;
    u16* data;
    u8* entry;

    unit.unk48 = at->x;
    unit.unk4A = 0x400 - (u16)at->y;
    unit.unk4C = D_8012C388;
    data = CONDOR_DATA;
    entry = (u8*)data + data[0];
    entry += kind * 32;
    unit.unk50 = at->x - 0x100;
    unit.unk52 = 0x200 - (u16)at->y;
    unit.unk54 = D_8012C388;
    unit.width = entry[0xD];
    unit.height = entry[0xE];
    return func_800A8004(&unit) == -1;
}

extern s16 D_8012C448;

// Sets up a unit from a spawn record and the kind table of the data file. A
// unit in one of the first 40 slots, or with bit 7 of `slot` set, must stand
// clear of the others and inside a zone. It returns 1 when the place is taken.
s16 func_800AC72C(CondorUnit* unit, CondorSpawn* spawn, s32 slot, s16* pos) {
    CondorZone* zone;
    u16* data;
    u8* entry;
    s32 scale;
    s16 number;

    data = CONDOR_DATA;
    entry = (u8*)data + data[0];
    entry += spawn->kind * 32;
    unit->unk48 = pos[0];
    unit->unk4A = 0x400 - (u16)pos[1];
    unit->unk4C = D_8012C388;
    unit->unk50 = pos[0] - 0x100;
    unit->unk52 = 0x200 - (u16)pos[1];
    unit->unk54 = D_8012C388;
    unit->width = entry[0xD];
    unit->height = entry[0xE];
    unit->unk60 = 0;
    unit->unk62 = 0;
    unit->unk64 = 0;
    number = slot & 0x7F;
    if ((number < 40) || (slot & 0x80)) {
        func_800A2414(unit, 0, 0x27);
        if (D_8012B85C != 0) {
            return 1;
        }
        unit->unk0A = func_800A8004(unit);
        if ((s16)unit->unk0A == -1) {
            return 1;
        }
        zone = &D_8010C33C[unit->unk0A];
        unit->unk60 = zone->unk48;
        unit->unk64 = zone->unk4A;
        unit->unk54 = D_8012C388;
    }
    scale = *(s32*)&D_8012C388 / (u16)D_8012C448;
    unit->unk54 = D_8012C388;
    unit->unk68 = scale;
    unit->unk6C = scale;
    unit->unk70 = scale;
    unit->unk02 = 0;
    unit->unk03 = 0;
    unit->unk04 = 0;
    unit->unk05 = 0;
    unit->unk08 = number;
    unit->flags = 1;
    unit->unk06 = spawn->kind;
    unit->unk0C = spawn->unk4;
    unit->unk0E = *(u16*)entry;
    unit->unk10 = entry[2];
    unit->unk11 = entry[2];
    unit->unk12 = entry[5];
    unit->unk13 = entry[6];
    unit->unk14 = entry[7] * 16;
    unit->unk16 = entry[0xA];
    unit->unk17 = entry[0xB];
    unit->unk18 = entry[0xC] + number + 1;
    unit->unk20 = spawn->unk6;
    unit->unk1E = 0;
    unit->unk21 = D_8012BA68[unit->unk06];
    unit->timer = 0;
    unit->unk1A = entry[0xC];
    unit->unk24 = spawn->unk3 << 8;
    unit->unk38 = rand() & 0x3FF;
    unit->state = 0;
    func_800AC498(unit);
    unit->unk2C += number & 7;
    unit->unk3C = entry[0xF];
    unit->unk3D = entry[0x10];
    unit->unk3E = entry[0x10];
    unit->unk40 = 0xFF;
    unit->unk41 = 0xFF;
    unit->unk43 = unit->unk06;
    func_800AC1A8(unit);
    if ((unit->unk26 == unit->unk48) && (unit->unk28 == unit->unk4A)) {
        func_800AC1A8(unit);
    }
    if ((unit - D_800BE8C0) >= 20) {
        unit->unk0E = 0;
    }
    return 0;
}

// A unit in the list at D_800BE814, 8 bytes. func_800B6CF8 writes one for each
// live unit and func_800ACAA4 spawns from them. The list ends at an `x` of -1.
typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u16 kind;
    /* 0x6 */ u16 unk6;
} CondorSavedUnit;

extern CondorSavedUnit D_800BE814[];

// Spawns the first units: from the start list of the data file when
// D_8012C404 is 0, from the list at D_800BE814 when it is 2.
void func_800ACAA4(void) {
    SVECTOR unused; // never read; the frame has room for it
    s16 pos[2];
    CondorUnit* unit;
    CondorSpawn* spawn;
    CondorSavedUnit* saved;
    s32 slot;
    s16 result;
    u8 number;

    if (D_8012C404 == 0) {
        unit = D_800BE8C0;
        for (spawn = (CondorSpawn*)(D_80180000[4] + 0x80180000); spawn->kind != 0xFF; spawn++) {
            slot = D_8012C508;
            D_800BE8BC->kind = spawn->kind;
            D_800BE8BC->unk1 = spawn->unk1;
            D_800BE8BC->unk2 = spawn->unk2;
            D_800BE8BC->unk3 = spawn->unk3;
            D_800BE8BC->unk4 = spawn->unk4;
            D_800BE8BC->unk6 = spawn->unk6;
            pos[0] = D_800BE8BC->unk1 * 16;
            pos[1] = D_800BE8BC->unk2 * 16;
            if (func_800AC72C(unit, D_800BE8BC, slot, pos) == 0) {
                number = D_8012BA68[unit->unk06];
                unit->unk21 = number;
                number++;
                if (number >= 100) {
                    number = 1;
                }
                D_8012BA68[unit->unk06] = number;
                unit++;
                D_8012C508++;
            }
        }
    }
    if (D_8012C404 == 2) {
        unit = D_800BE8C0;
        for (saved = D_800BE814; saved->x != -1; saved++) {
            slot = D_8012C508;
            D_800BE8BC->kind = saved->kind;
            D_800BE8BC->unk1 = 0;
            D_800BE8BC->unk2 = 0;
            D_800BE8BC->unk3 = 0;
            D_800BE8BC->unk4 = 0;
            D_800BE8BC->unk6 = 0;
            pos[0] = saved->x;
            pos[1] = saved->y;
            result = func_800AC72C(unit, D_800BE8BC, slot, pos);
            if (unit->flags != 0) {
                unit->unk36 = unit->unk34 = saved->unk6;
            }
            if (result == 0) {
                number = D_8012BA68[unit->unk06];
                unit->unk21 = number;
                number++;
                if (number >= 100) {
                    number = 1;
                }
                D_8012BA68[unit->unk06] = number;
                unit++;
                D_8012C508++;
            }
        }
    }
    func_800A2D68();
}

extern s32 D_8012C5B0;
extern s16 D_8012C5D4;
extern u16 D_8012C5E0;
extern s16 D_8012C5E4;

// The first free unit slot among the 20 that hold attackers, or 0xFFFF.
static inline u16 CondorFindFreeAttacker(void) {
    CondorUnit* unit;
    s32 i;

    for (unit = &D_800BE8C0[20], i = 20; i < 40; i++, unit++) {
        if (unit->flags == 0) {
            return i;
        }
    }
    return 0xFFFF;
}

// It sends in the next attacker of the wave list when its time has come.
void func_800ACDB0(void) {
    s16 pos[2];
    CondorUnit* unit;
    CondorSpawn* spawn;
    s32 time;
    u16 slot;
    u8 number;

    if (D_8012C404 != 1) {
        spawn = (CondorSpawn*)((u8*)CONDOR_DATA + CONDOR_DATA[D_8012C40C + 5]);
        spawn += D_8012C510;
        if ((spawn->kind != 0xFF) && (D_8012C50C < 20)) {
            D_8012C5B0 = D_8012C5D4 + D_8012C5B0;
            time = D_8012C5B0;
            if (time != 0) {
                time /= 60;
            }
            D_8012C5E4 = time;
            D_8012C5E0 = spawn->unk4;
            if (time >= spawn->unk4) {
                slot = CondorFindFreeAttacker();
                if (slot != 0xFFFF) {
                    D_800BE8BC->kind = spawn->kind;
                    D_800BE8BC->unk1 = spawn->unk1;
                    D_800BE8BC->unk2 = spawn->unk2;
                    D_800BE8BC->unk3 = spawn->unk3;
                    D_800BE8BC->unk4 = spawn->unk4;
                    D_800BE8BC->unk6 = spawn->unk6;
                    pos[0] = D_800BE8BC->unk1 * 16;
                    pos[1] = D_800BE8BC->unk2 * 16;
                    unit = &D_800BE8C0[slot];
                    if (func_800AC72C(unit, D_800BE8BC, slot, pos) == 0) {
                        D_8012C50C++;
                        func_800A2D68();
                        number = D_8012BA68[unit->unk06];
                        unit->unk21 = number;
                        number++;
                        if (number >= 100) {
                            number = 1;
                        }
                        D_8012BA68[unit->unk06] = number;
                        D_8012C510++;
                    }
                }
            }
        }
    }
}

extern u16 D_8012C460;
extern s16 D_8012C468;
extern s16 D_8012C470;
extern u16 D_8012C5DC;
void CondorRemoveSelectedUnit(void);

// Drops the selection and goes back to the first input mode.
static inline void CondorDeselect(void) {
    D_8012C3E8 = 1;
    D_8012C47C = 1;
    D_8012C484 = 1;
    D_8012C480 = 1;
    D_8012C41C = -1;
    D_8012C428 = 1;
}

void func_800AD02C(void) {
    CondorUnit* unit;
    u8 mode;

    if (D_8012C56C == 0) {
        D_8012C570 = 7;
    }
    mode = D_8012C570;
    if (D_8012C4E4 == 1) {
        mode = D_8012C574;
    }
    if (D_8012C4E4 == 2) {
        mode = D_8012C578;
    }
    unit = &D_800BE8C0[D_8012C41C];
    switch (mode) {
    case 0:
        if (!(unit->unk24 & 0x80)) {
            unit->unk02 = 10;
            unit->unk34 = 0;
            unit->unk28 = 0;
            unit->unk26 = 0;
            unit->unk5A = 0;
            unit->unk58 = 0;
            CondorDeselect();
        } else {
            CondorSound(3, 4);
        }
        break;
    case 1:
        CondorDeselect();
        break;
    case 2:
        CondorRemoveSelectedUnit();
        CondorDeselect();
        break;
    case 3:
        D_8012C3E8 = 3;
        D_8012C57C = 3;
        ((DVECTOR*)D_8012C3AC)->vx = ((DVECTOR*)D_8012C3A4)->vx;
        ((DVECTOR*)D_8012C3AC)->vy = ((DVECTOR*)D_8012C3A4)->vy;
        break;
    case 4:
        CondorDeselect();
        break;
    case 5:
        D_8012C460 = D_800BE8C0[D_8012C41C].unk36;
        D_8012C470 = 0;
        D_8012C468 = (D_8012C460 + 0x200) & 0xFFF;
        D_8012C5DC = unit->unk14;
        D_8012C3EC = 16;
        break;
    default:
        CondorDeselect();
        break;
    }
}

void func_800AD288(void) {
    u8 mode;

    if (D_8012C56C == 0) {
        D_8012C570 = 7;
    }
    mode = D_8012C570;
    if (D_8012C4E4 == 1) {
        mode = D_8012C574;
    }
    if (D_8012C4E4 == 2) {
        mode = D_8012C578;
    }
    switch (mode) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        func_800AD578(D_8012C41C);
        break;
    case 4:
    case 5:
    case 6:
        break;
    }
}

// Points the unit at D_8012C3AC and sets its direction and angle. The slope
// code is the body of func_800A73AC.
void func_800AD32C(CondorUnit* unit) {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;

    unit->unk58 = 0;
    unit->unk5A = 0;
    unit->unk5C = 0;
    unit->unk26 = ((DVECTOR*)D_8012C3AC)->vx;
    unit->unk28 = ((DVECTOR*)D_8012C3AC)->vy;
    x0 = unit->unk48;
    y0 = unit->unk4A;
    x1 = unit->unk26;
    y1 = unit->unk28;
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
    unit->unk58 = D_8012C544;
    unit->unk5A = D_8012C548;
    unit->unk34 = func_800A7584((s16*)&unit->unk58);
    unit->unk38 = 0;
}

void func_800AD578(s32 index) {
    CondorUnit* unit = &D_800BE8C0[index];

    unit->unk03 = D_8012C57C;
    D_8012C010 = 0;
    switch (D_8012C57C) {
    case 0:
    case 1:
        func_800A1EEC(D_8012C3AC);
        if (D_8012B85C >= 2) {
            func_800A8D08();
        }
        if (D_8012C010 != 2) {
            unit->unk02 = 3;
            unit->unk04 = 3;
            unit->unk40 = D_8012C420;
            func_800AD32C(unit);
        }
        break;
    case 2:
        func_800A1EEC(D_8012C3AC);
        if (D_8012B85C >= 2) {
            func_800A8D08();
        }
        if (D_8012C010 != 2) {
            unit->unk02 = 5;
            unit->unk04 = 5;
            unit->unk40 = D_8012C420;
            func_800AD32C(unit);
        }
        break;
    case 3:
        unit->unk02 = 1;
        unit->unk04 = 1;
        unit->unk40 = D_8012C420;
        func_800AD32C(unit);
        unit->unk41 = 0xFF;
        unit->unk2D = 0;
        unit->unk2E = 0;
        unit->unk2F = 0;
        unit->unk40 = 0xFF;
        unit->flags &= 0xD3;
        break;
    case 4:
        unit->unk02 = 0;
        unit->unk04 = 0;
        unit->unk26 = 0;
        unit->unk28 = 0;
        unit->unk40 = 0xFF;
        break;
    case 5:
        unit->unk02 = 6;
        unit->unk04 = 9;
        func_800AD32C(unit);
        unit->unk40 = 0xFF;
        break;
    case 6:
        unit->unk02 = 7;
        unit->unk04 = 17;
        func_800AD32C(unit);
        unit->unk40 = 0xFF;
        break;
    }
}

void CondorAngleToVectorScaled(s32 angle, s16 len);
extern s16 D_8012C418;
extern s16 D_8012C46C;
extern s16 D_8012C478;
extern s16 D_8012C4EC;
extern s16 D_8012C474;
extern s16 D_8012C500;
extern s16 D_8012C504;
extern u16 D_8012C49C;
extern u16 D_8012C4A0;
extern u8 D_8012C580[11];
extern SVECTOR D_8012C724;
extern SVECTOR D_8012C72C;
extern VECTOR D_8012C734;
extern VECTOR D_8012C744;

static inline s16 CondorKindTooExpensive(u16 cost) {
    if ((u32)D_8012C538 < cost) {
        return 1;
    }
    return 0;
}

static inline void CondorSaveSelectionPosition(CondorUnit* unit) {
    D_8012C754[0] = *(u16*)&unit->unk50;
    D_8012C754[1] = *(u16*)&unit->unk52;
    D_8012C754[2] = *(u16*)&unit->unk54 - 280;
}

static inline s32 CondorSelectionScale(void) { return *(s32*)&D_8012C388 / (u16)D_8012C448; }

s16 func_800AD73C(void) {
    SVECTOR position;
    u8 kinds0[11] = {1, 2, 3, 4, 12, 13, 5, 7, 0, 0, 0};
    u8 kinds1[11] = {1, 2, 3, 4, 12, 13, 5, 7, 8, 0, 0};
    u8 kinds2[11] = {1, 2, 3, 4, 12, 13, 5, 6, 7, 0, 0};
    u8 kinds3[11] = {1, 2, 3, 4, 12, 13, 5, 6, 7, 8, 0};
    CondorUnit* unit;
    CondorUnit* units;
    CondorUnit* markers;
    CondorKind* table;
    u16* header;
    s16 expensive;
    u8 kind;
    u8* kinds;
    s16 i;
    s16 choice;
    s16 selected;
    s32 angle;
    s32 slot;
    s32 scale;

    switch ((u16)D_8012C418 & 3) {
    case 0:
        kinds = kinds0;
        D_8012C500 = 8;
        D_8012C504 = 0x200;
        break;
    case 1:
        kinds = kinds1;
        D_8012C500 = 9;
        D_8012C504 = 0x1C7;
        break;
    case 2:
        kinds = kinds2;
        D_8012C500 = 9;
        D_8012C504 = 0x1C7;
        break;
    default:
        kinds = kinds3;
        D_8012C500 = 10;
        D_8012C504 = 0x199;
        break;
    }
    i = 0;
    do {
        kind = *kinds;
        D_8012C580[i] = kind;
        kinds++;
        i++;
    } while (i < 11);
    D_8012C42C = 1;
    if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 >= 0x51) {
        D_8012C488 = 1;
        angle = 0;
        slot = 52;
    } else {
        D_8012C488 = 3;
        angle = 0;
        slot = 52;
    }
    D_8012C47C = 2;
    D_8012C484 = 1;
    D_8012C480 = 1;
    D_8012C72C.vx = 0xB8;
    D_8012C734.vz = *(s32*)&D_8012C388 * 2;
    D_8012C470 = 0;
    D_8012C468 = 0;
    D_8012C46C = 0;
    D_8012C4A0 = 0;
    D_8012C49C = 0;
    D_8012C478 = 0;
    D_8012C724.vx = 0;
    D_8012C724.vy = 0;
    D_8012C724.vz = 0;
    D_8012C734.vx = 0;
    D_8012C734.vy = 0;
    D_8012C72C.vy = 0;
    D_8012C72C.vz = 0;
    D_8012C744.vx = *(s32*)&D_8012C388;
    D_8012C744.vy = *(s32*)&D_8012C388;
    D_8012C744.vz = *(s32*)&D_8012C388;
    units = D_800BE8C0;
    unit = &units[52];
    i = D_8012C4EC;
    D_800BE8BC->kind = D_8012C580[i];
    D_800BE8BC->unk3 = 0;
    D_800BE8BC->unk4 = 0;
    position.vx = ((DVECTOR*)D_8012C3A4)->vx;
    position.vy = 0x400 - (u16)((DVECTOR*)D_8012C3A4)->vy;
    position.vz = -40;
    if (func_800AC72C(unit, D_800BE8BC, 180, (s16*)&position) == 1) {
        CondorSound(3, 4);
        units[52].flags = 0;
        return 1;
    }
    CondorSound(1, 4);
    table = (CondorKind*)(D_80180000[0] + 0x80180000);
    D_800BE8C0[52].unk5A = 0;
    D_800BE8C0[52].unk58 = 0;
    D_800BE8C0[52].unk64 = 0;
    D_800BE8C0[52].unk60 = 0;
    D_800BE8C0[52].unk2B = 0;
    table += D_800BE8BC->kind;
    expensive = CondorKindTooExpensive(table->unk00);
    D_8012C4C8 = expensive;
    func_800ABE54(unit);
    CondorSaveSelectionPosition(unit);
    D_8012C4C8 = 0;
    CondorAngleToVectorScaled(-(angle * (u16)D_8012C504) & 0xFFF, 140);
    slot++;
    D_8012C3EC = 7;
    unit->unk52 = 0;
    unit->unk50 = D_8012C544;
    unit->unk54 = -D_8012C548;
    func_800A2FD4(D_800BE8BC->kind, (s16)((u16)D_8012C474 + 1));
    angle++;
    unit++;
    func_800A3A98(D_800BE8BC->kind);
    for (i = 1; i < D_8012C500; i++) {
        selected = i + (u16)D_8012C4EC;
        choice = selected;
        if (selected >= D_8012C500) {
            choice = selected - D_8012C500;
        }
        D_800BE8BC->kind = D_8012C580[choice];
        func_800AC72C(unit, D_800BE8BC, (u16)slot, (s16*)&position);
        header = D_80180000;
        unit->unk2B = 0;
        unit->unk5A = 0;
        unit->unk58 = 0;
        unit->unk64 = 0;
        unit->unk60 = 0;
        table = (CondorKind*)(*header + 0x80180000);
        table += D_800BE8BC->kind;
        expensive = CondorKindTooExpensive(table->unk00);
        D_8012C4C8 = expensive;
        func_800ABE54(unit);
        D_8012C4C8 = 0;
        CondorAngleToVectorScaled(-(angle * (u16)D_8012C504) & 0xFFF, 140);
        unit->unk50 = D_8012C544;
        unit->unk52 = 0;
        unit->unk54 = -D_8012C548;
        unit++;
        slot++;
        angle++;
    }
    markers = D_800BE8C0;
    D_800BE8BC->kind = 17;
    func_800AC72C(&markers[66], D_800BE8BC, 66, (s16*)&position);
    scale = CondorSelectionScale();
    D_800BE8C0[66].unk52 = 24;
    ((SVECTOR*)&D_800BE8C0[66].unk50)->vz = -64;
    D_800BE8C0[66].unk5A = 0;
    D_800BE8C0[66].unk58 = 0;
    D_800BE8C0[66].unk64 = 0;
    D_800BE8C0[66].unk60 = 0;
    D_800BE8C0[66].unk2B = 0;
    D_800BE8C0[66].unk50 = 12;
    scale /= 2;
    D_800BE8C0[66].unk70 = scale;
    D_800BE8C0[66].unk6C = scale;
    D_800BE8C0[66].unk68 = scale;
    D_800BE8BC->kind = 18;
    func_800AC72C(&markers[65], D_800BE8BC, 65, (s16*)&position);
    scale = CondorSelectionScale();
    D_800BE8C0[65].unk52 = 24;
    ((SVECTOR*)&D_800BE8C0[65].unk50)->vz = -64;
    D_800BE8C0[65].unk5A = 0;
    D_800BE8C0[65].unk58 = 0;
    D_800BE8C0[65].unk64 = 0;
    D_800BE8C0[65].unk60 = 0;
    D_800BE8C0[65].unk2B = 0;
    D_800BE8C0[65].unk50 = 34;
    scale /= 2;
    D_800BE8C0[65].unk70 = scale;
    D_800BE8C0[65].unk6C = scale;
    D_800BE8C0[65].unk68 = scale;
    D_800BE8BC->kind = 19;
    func_800AC72C(&markers[64], D_800BE8BC, 64, (s16*)&position);
    scale = CondorSelectionScale();
    D_800BE8C0[64].unk50 = 56;
    D_800BE8C0[64].unk52 = 24;
    ((SVECTOR*)&D_800BE8C0[64].unk50)->vz = -64;
    D_800BE8C0[64].unk5A = 0;
    D_800BE8C0[64].unk58 = 0;
    D_800BE8C0[64].unk64 = 0;
    D_800BE8C0[64].unk60 = 0;
    D_800BE8C0[64].unk2B = 0;
    D_8012C3EC = 7;
    scale /= 2;
    D_800BE8C0[64].unk70 = scale;
    D_800BE8C0[64].unk6C = scale;
    D_800BE8C0[64].unk68 = scale;
    return 0;
}

extern s16 D_8012C474;
extern s16 D_8012C500;

// The first free unit slot among the 20 that hold defenders, or 0xFFFF.
static inline u16 CondorFindFreeDefender(void) {
    CondorUnit* unit;
    s32 i;

    for (unit = D_800BE8C0, i = 0; i < 20; i++, unit++) {
        if (unit->flags == 0) {
            return i;
        }
    }
    return 0xFFFF;
}

// It places a new defender of the given kind at the cursor. Returns 1 when the
// place is taken. Retail reads `unit` without a value when no slot is free.
s32 func_800AE0D0(u8 kind) {
    SVECTOR pos;
    CondorUnit* unit;
    CondorUnit* other;
    u16 slot;
    u8 number;
    s32 i;

    slot = CondorFindFreeDefender();
#ifdef PLATFORM_PSYZ
    // A full defender pool has no unit to initialise.
    if (slot == 0xFFFF) {
        CondorSound(3, 4);
        D_8012C3EC = 0;
        return 1;
    }
#endif
    if (slot != 0xFFFF) {
        D_8012C3EC = 8;
        D_8012C474 = slot;
        D_800BE8BC->kind = kind;
        D_800BE8BC->unk3 = 0;
        D_800BE8BC->unk4 = 0;
        pos.vz = 0x28;
        pos.vx = ((DVECTOR*)D_8012C3A4)->vx;
        pos.vy = 0x400 - (u16)((DVECTOR*)D_8012C3A4)->vy;
        unit = &D_800BE8C0[slot];
        if (func_800AC72C(unit, D_800BE8BC, slot, (s16*)&pos) == 1) {
            CondorSound(3, 4);
            unit->flags = 0;
            D_8012C3EC = 0;
            return 1;
        }
        CondorSound(1, 4);
        unit->unk58 = unit->unk5A = 0;
        D_8012C538 -= D_8012C534;
        D_8012C508++;
        number = D_8012BA68[unit->unk06];
        unit->unk21 = number;
        number++;
        if (number >= 100) {
            number = 1;
        }
        D_8012BA68[unit->unk06] = number;
        D_8012C41C = slot;
        func_800A427C();
    }
    if ((unit->unk13 == 3) || (unit->unk13 == 4)) {
        D_8012C3EC = 8;
        D_8012C5DC = unit->unk14;
        D_8012C468 = 0x200;
        D_8012C470 = 0;
    } else {
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C42C = 0;
        for (other = &D_800BE8C0[52], i = 0; i < D_8012C500; i++, other++) {
            other->flags = 0;
        }
        if (D_8012C404 == 1) {
            D_8012AF58 = 12;
        }
        D_8012C3EC = 0;
    }
    return 0;
}

extern s16 D_8012C46C;
extern s16 D_8012C478;
extern u16 D_8012C49C;
extern u16 D_8012C4A0;
extern s16 D_8012C504;
extern s16 D_8012C4EC;
extern u8 D_8012C580[];

// The menu slot that a ring angle points at. The angle is masked here and by the
// caller; the end angle of the ring counts as slot 0.
static inline s16 CondorRingSlot(s16 angle) {
    s16 slot;

    angle &= 0xFFF;
    if (angle == 0) {
        slot = 0;
    } else {
        slot = angle / D_8012C504;
    }
    if (angle == D_8012C500) {
        slot = 0;
    }
    return slot;
}

static inline void CondorClearMenuUnits(void) {
    CondorUnit* unit;
    s32 i;

    for (unit = &D_800BE8C0[52], i = 0; i < D_8012C500; i++, unit++) {
        unit->flags = 0;
    }
}

// The unit menu ring: turns the ring with the pad, snaps it to a slot, and
// places or cancels the selected unit. `i` also holds the ring angle.
void func_800AE384(void) {
    CondorUnit* unit;
    s16 i;
    u16 rotation;
    s16 reverse;
    s16 oldSlot;
    s16 newSlot;
    s16 slot;
    s16 first;

    unit = &D_800BE8C0[52];
    D_8012C4A0 += 16;
    rotation = D_8012C49C + 32;
    D_8012C49C = rotation;
    first = 52;
    for (i = 0; i < D_8012C500; i++, unit++) {
        unit->unk62 = rotation;
    }
    reverse = -D_8012C4A0;
    D_800BE8C0[66].unk62 = reverse;
    D_800BE8C0[65].unk62 = reverse;
    D_800BE8C0[64].unk62 = reverse;
    if (D_8012C390 & 0x8000) {
        D_8012C46C = -48;
    }
    if (D_8012C390 & 0x2000) {
        D_8012C46C = 48;
    }
    if (D_8012C46C != 0) {
        if (!(D_8012C390 & 0xA000)) {
            if (D_8012C46C > 0) {
                i = D_8012C468 & 0xFFF;
                oldSlot = CondorRingSlot(i);
                newSlot = CondorRingSlot(i + D_8012C46C);
                if (oldSlot != newSlot) {
                    D_8012C46C = (oldSlot + 1) * D_8012C504 - i;
                    D_8012C468 += D_8012C46C;
                    D_8012C72C.vy += D_8012C46C;
                    D_8012C46C = 0;
                } else {
                    D_8012C468 += D_8012C46C;
                    D_8012C72C.vy += D_8012C46C;
                }
            } else {
                i = D_8012C468 & 0xFFF;
                oldSlot = CondorRingSlot(i);
                newSlot = CondorRingSlot(i + D_8012C46C);
                if (oldSlot == newSlot) {
                    D_8012C468 += D_8012C46C;
                    D_8012C72C.vy += D_8012C46C;
                } else {
                    if (oldSlot != 0) {
                        D_8012C46C = -(i % D_8012C504);
                        D_8012C468 += D_8012C46C;
                        D_8012C72C.vy += D_8012C46C;
                    } else {
                        D_8012C468 = 0;
                        D_8012C72C.vy = 0;
                    }
                    D_8012C46C = 0;
                }
            }
        } else {
            D_8012C468 += D_8012C46C;
            D_8012C72C.vy += D_8012C46C;
        }
    }
    slot = (D_8012C468 & 0xFFF) / D_8012C504;
    if (slot == D_8012C500) {
        slot = 0;
    }
    if (slot != D_8012C470) {
        g_AkaoCmd.opcode = 40;
        g_AkaoCmd.params[0] = 64;
        D_8012C470 = slot;
        g_AkaoCmd.params[1] = 1;
        AkaoExec();
        slot += D_8012C4EC;
        if (slot >= D_8012C500) {
            slot -= D_8012C500;
        }
        func_800A2FD4(D_8012C580[slot], (s16)((u16)D_8012C474 + 1));
        func_800A3A98(D_8012C580[slot]);
    }
    if (!(D_8012C390 & 0xA000)) {
        D_800BE8C0[first + slot].unk62 = 0;
        switch (D_8012C580[slot]) {
        case 2:
        case 3:
        case 4:
            D_8012C478 = D_8012C580[slot] - 1;
            break;
        default:
            D_8012C478 = 0;
            break;
        }
    } else {
        D_8012C478 = 0;
    }
    if (D_8012C39C & 0x20) {
        if (D_8012C580[slot] != 9 && (u32)D_8012C538 >= (u32)D_8012C534) {
            CondorClearMenuUnits();
            if (D_8012C404 == 1) {
                D_8012AF58 = 12;
            }
            func_800AE0D0(D_8012C580[slot]);
            func_800A2D68();
        } else {
            CondorSoundPan(3, 4, 64);
        }
    }
    if (D_8012C39C & 0x40) {
        CondorSoundPan(4, 4, 64);
        CondorClearMenuUnits();
        if (D_8012C404 == 1) {
            D_8012AF58 = 12;
        }
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C42C = 0;
        D_8012C3EC = 0;
    }
}

extern u16 D_8012C70E;

void func_800AEB90(void) {
    CondorUnit* unit;
    s16 count;

    unit = &D_800BE8C0[D_8012C41C];
    if (D_8012C390 & 0x8000) {
        D_8012C468 -= 0x20;
        if (D_8012C468 < 0) {
            D_8012C468 = 0;
        }
    }
    if (D_8012C390 & 0x2000) {
        D_8012C468 += 0x20;
        if (D_8012C468 > 0x400) {
            D_8012C468 = 0x400;
        }
    }
    unit->unk34 = D_8012C468 - 0x200;
    unit->unk36 = D_8012C468 - 0x200;
    D_8012C70E = D_8012C468 - 0x200;
    if (D_8012C39C & 0x20) {
        CondorSound(1, 4);
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C3EC = 0;
        D_8012C42C = 0;
    }
    if (D_8012C39C & 0x40) {
        CondorSound(4, 4);
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C3EC = 0;
        D_8012C42C = 0;
        D_8012C538 += D_8012C534;
        D_800BE8C0[D_8012C41C].flags = 0;
        D_8012C508--;
        count = D_8012BA68[unit->unk06];
        count--;
        if (count == 0) {
            count = 99;
        }
        D_8012BA68[unit->unk06] = count;
        func_800A2D68();
    }
}

void func_800AEDE0(void) {
    CondorUnit* unit;

    unit = &D_800BE8C0[D_8012C41C];
    if (D_8012C390 & 0x8000) {
        D_8012C468 -= 0x20;
        if (D_8012C468 < 0) {
            D_8012C468 = 0;
        }
    }
    if (D_8012C390 & 0x2000) {
        D_8012C468 += 0x20;
        if (D_8012C468 > 0x400) {
            D_8012C468 = 0x400;
        }
    }
    unit->unk34 = D_8012C468 - 0x200;
    unit->unk36 = D_8012C468 - 0x200;
    D_8012C70E = D_8012C468 - 0x200;
    if (D_8012C39C & 0x20) {
        CondorSound(1, 4);
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C3EC = 0;
        D_8012C42C = 0;
        unit->unk14 = D_8012C5DC;
        D_8012C3E8 = 1;
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C41C = -1;
        D_8012C428 = 1;
    }
    if (D_8012C39C & 0x40) {
        CondorSound(4, 4);
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C3EC = 0;
        D_8012C42C = 0;
        D_8012C3E8 = 1;
        D_8012C47C = 1;
        D_8012C484 = 1;
        D_8012C480 = 1;
        D_8012C41C = -1;
        D_8012C428 = 1;
        unit->unk34 = D_8012C460;
        unit->unk36 = D_8012C460;
    }
}

void CondorRemoveSelectedUnit(void) {
    D_800BE8C0[D_8012C41C].unk05 = 0xFF;
    D_8012C508 = D_8012C508 - 1;
    func_800A2D68();
}

void func_800AF08C(CondorUnit* unit) {
    s32 amount;
    s16 slot;
    s16 total;

    amount = unit->unk2E;
    unit->state = 3;
    func_800AC498(unit);
    slot = CondorFindFreeTimedSprite();
    if (slot != 0xFF) {
        D_8012C5FC[slot].timer = 1;
        D_8012C5FC[slot].unk2 = amount;
        D_8012C5FC[slot].x = unit->unk48;
        D_8012C5FC[slot].y = unit->unk4A;
        func_800A2798(slot, amount);
    }
    total = unit->unk10;
    total -= amount;
    if (total < 0) {
        total = 0;
    }
    unit->unk10 = total;
    if (D_8012C41C != -1) {
        func_800A427C();
    }
    if (total == 0) {
        if (unit->unk05 == 0) {
            unit->unk05 = 0xFF;
            if (unit->unk06 < 0x10) {
                D_8012C508--;
            } else {
                D_8012C50C--;
            }
            func_800A2D68();
        }
    } else {
        CondorUnitSound(unit, 0xE1);
    }
}

s32 func_800AF278(CondorUnit* unit) {
    CondorUnit* other;
    s16 i;

    func_800A2068(unit, 0x14, 0x28);
    if (D_8012B85C != 0) {
        for (i = 0; i < D_8012B85C; i++) {
            other = D_8012B75C[i].unit;
            switch (unit->unk2B) {
            case 4:
            case 5:
                other->flags |= 0x10;
                if (other->timer == 0) {
                    other->timer = 0x28;
                }
                other->unk18 = 0;
                {
                    u8* table = (u8*)CONDOR_DATA + CONDOR_DATA[12];
                    u8 percent = table[(unit->unk43 * 20) + other->unk43];
                    u8 damage;

                    if (percent != 0) {
                        damage = (unit->unk12 * percent) / 100;
                    } else {
                        damage = 0;
                    }
                    other->unk2E = damage;
                    func_800AF08C(other);
                }
                return 1;
            default:
                if (!(other->flags & 0x10) && (other->timer == 0)) {
                    other->flags |= 0x10;
                    other->timer = 0x28;
                    other->unk18 = 0;
                    {
                        u8* table = (u8*)CONDOR_DATA + CONDOR_DATA[12];
                        u8 percent = table[(unit->unk43 * 20) + other->unk43];
                        u8 damage;

                        if (percent != 0) {
                            damage = (unit->unk12 * percent) / 100;
                        } else {
                            damage = 0;
                        }
                        other->unk2E = damage;
                        func_800AF08C(other);
                    }
                }
                break;
            }
        }
    }
    return 0;
}

s32 func_800AF470(CondorUnit* unit) {
    CondorUnit* other;
    u8* table;
    u8 percent;
    u8 damage;
    s16 i;

    func_800A2068(unit, 0, 0x14);
    if (D_8012B85C != 0) {
        for (i = 0; i < D_8012B85C; i++) {
            other = D_8012B75C[i].unit;
            if (!(other->flags & 0x10)) {
                other->flags |= 0x10;
                if (other->timer == 0) {
                    other->timer = 0x28;
                }
                other->unk18 = 0;
                table = (u8*)CONDOR_DATA + CONDOR_DATA[12];
                percent = table[(unit->unk43 * 20) + other->unk43];
                if (percent != 0) {
                    damage = (unit->unk12 * percent) / 100;
                } else {
                    damage = 0;
                }
                other->unk2E = damage;
                func_800AF08C(other);
                return 1;
            }
        }
    }
    return 0;
}

void func_800AF5A8(POLY_FT4* packet, CondorMark* effect) {
    CondorUnit impact;
    // Each frame stores the blend mode, duration, and image index.
    s16 frames[12][3] = {{4, 1, 0}, {1, 1, 0}, {0, 1, 0}, {0, 2, 1}, {0, 2, 2}, {0, 2, 3},
                         {0, 4, 4}, {0, 6, 5}, {0, 6, 6}, {1, 6, 7}, {4, 6, 7}, {4, 1, 7}};
    s16 blendMode;
    s32 state;
    s16 timer;
    u16 depth;
    state = effect->unk8;
    if (state >= 0x40U) {
        effect->unk8 = 0xFFU;
        effect->unk9 = 0U;
    } else if (state < 0xBU) {
        if (effect->unk9 == 0) {
            effect->unk8++;
            // The animation reads the low byte of the duration and image words.
            timer = *((u8*)frames + 2 + effect->unk8 * 6);
            timer--;
            effect->unk9 = timer;
            effect->unkA = *((u8*)frames + 4 + effect->unk8 * 6);
            packet->clut = GetClut(0x340, 0xF1);
        } else {
            timer = effect->unk9;
            timer--;
            effect->unk9 = timer;
        }
        blendMode = frames[effect->unk8][0];
        if (blendMode == 0) {
            SetSemiTrans(packet, 0);
        }
        if (blendMode == 1) {
            SetSemiTrans(packet, 1);
            packet->tpage = GetTPage(0, 1, 0x340, 0);
        }
        if (blendMode == 4) {
            SetSemiTrans(packet, 1);
            packet->tpage = GetTPage(0, 3, 0x340, 0);
        }
        packet->u0 = ((effect->unkA & 3) << 6);
        packet->v0 = ((effect->unkA & 4) * 8);
        packet->u1 = (((effect->unkA & 3) << 6) + 0x3F);
        packet->v1 = ((effect->unkA & 4) * 8);
        packet->u2 = ((effect->unkA & 3) << 6);
        packet->v2 = (((effect->unkA & 4) * 8) + 0x1F);
        packet->u3 = (((effect->unkA & 3) << 6) + 0x3F);
        packet->v3 = (((effect->unkA & 4) * 8) + 0x1F);
        packet->x0 = (s16)(effect->unk0 + 0x80);
        packet->y0 = (s16)(effect->unk2 + 0x68);
        packet->x1 = (s16)(effect->unk0 + 0xC0);
        packet->y1 = (s16)(effect->unk2 + 0x68);
        packet->x2 = (s16)(effect->unk0 + 0x80);
        packet->y2 = (s16)(effect->unk2 + 0x88);
        packet->x3 = (s16)(effect->unk0 + 0xC0);
        packet->y3 = (s16)(effect->unk2 + 0x88);
        AddPrim(&D_80129F34->unk0070, packet);
    } else {
        effect->unk8++;
    }
    if (effect->unk8 == 0xC) {
        impact.unk48 = effect->unk0 + 0x100;
        impact.unk4A = effect->unk2 + 0x210;
        depth = effect->unk4;
        impact.width = 0x40;
        impact.height = 0x20;
        impact.unk4C = depth;
        impact.unk12 = effect->unkB;
        impact.unk43 = effect->unkC;
        func_800AF278(&impact);
    }
}

void func_800AF98C(POLY_FT4* packet, CondorMark* effect) {
    CondorUnit impact;
    // Each frame stores the blend mode, duration, and image index.
    s16 frames[12][3] = {{4, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 2, 1}, {4, 2, 2}, {4, 2, 3},
                         {4, 4, 4}, {4, 6, 5}, {4, 6, 6}, {4, 3, 7}, {4, 2, 7}, {4, 1, 7}};
    s16 blendMode;
    s32 state;
    s16 timer;
    u16 depth;
    state = effect->unk8;
    if (state >= 0x40U) {
        effect->unk8 = 0xFFU;
        effect->unk9 = 0U;
    } else if (state < 0xBU) {
        if (effect->unk9 == 0) {
            effect->unk8++;
            // The animation reads the low byte of the duration and image words.
            timer = *((u8*)frames + 2 + effect->unk8 * 6);
            timer--;
            effect->unk9 = timer;
            effect->unkA = *((u8*)frames + 4 + effect->unk8 * 6);
            packet->clut = GetClut(0x340, 0xF3);
        } else {
            timer = effect->unk9;
            timer--;
            effect->unk9 = timer;
        }
        blendMode = frames[effect->unk8][0];
        if (blendMode == 0) {
            SetSemiTrans(packet, 0);
        }
        if (blendMode == 1) {
            SetSemiTrans(packet, 1);
            packet->tpage = GetTPage(0, 1, 0x340, 0);
        }
        if (blendMode == 4) {
            SetSemiTrans(packet, 1);
            packet->tpage = GetTPage(0, 3, 0x340, 0);
        }
        packet->u0 = ((effect->unkA & 3) << 6);
        packet->v0 = ((effect->unkA & 4) * 8) + 0x40;
        packet->u1 = (((effect->unkA & 3) << 6) + 0x3F);
        packet->v1 = ((effect->unkA & 4) * 8) + 0x40;
        packet->u2 = ((effect->unkA & 3) << 6);
        packet->v2 = (((effect->unkA & 4) * 8) + 0x5F);
        packet->u3 = (((effect->unkA & 3) << 6) + 0x3F);
        packet->v3 = (((effect->unkA & 4) * 8) + 0x5F);
        packet->x0 = (s16)(effect->unk0 + 0x80);
        packet->y0 = (s16)(effect->unk2 + 0x68);
        packet->x1 = (s16)(effect->unk0 + 0xC0);
        packet->y1 = (s16)(effect->unk2 + 0x68);
        packet->x2 = (s16)(effect->unk0 + 0x80);
        packet->y2 = (s16)(effect->unk2 + 0x88);
        packet->x3 = (s16)(effect->unk0 + 0xC0);
        packet->y3 = (s16)(effect->unk2 + 0x88);
        AddPrim(&D_80129F34->unk0070, packet);
    } else {
        effect->unk8++;
    }
    if (effect->unk8 == 0xA) {
        impact.unk48 = effect->unk0 + 0x100;
        impact.unk4A = effect->unk2 + 0x210;
        depth = effect->unk4;
        impact.width = 0x20;
        impact.height = 0x20;
        impact.unk4C = depth;
        impact.unk12 = effect->unkB;
        impact.unk43 = effect->unkC;
        func_800AF278(&impact);
    }
}

s32 func_800AFD74(CondorUnit* unit) {
    CondorMark* mark;
    s16 i;

    for (mark = D_8011CB3C, i = 0; i < 8; i++, mark++) {
        if (mark->unk8 == 0xFF) {
            CondorUnitSoundOn(unit, 0xF, 2);
            D_8011CB3C[i].unk8 = 0;
            D_8011CB3C[i].unk0 = unit->unk50;
            D_8011CB3C[i].unk2 = unit->unk52;
            D_8011CB3C[i].unk4 = unit->unk54;
            D_8011CB3C[i].unkB = unit->unk12;
            D_8011CB3C[i].unkC = unit->unk43;
            return 1;
        }
    }
    return 0;
}

static inline s16 CondorShotLanded(CondorUnit* unit) {
    s16 landed = 0;

    if (unit->unk28 < unit->unk52 + 0x200) {
        landed = 1;
    } else {
        if (unit->unk26 == unit->unk48) {
            unit->unk58 = 0;
        }
        if (unit->unk28 == unit->unk4A) {
            unit->unk5A = 0;
        }
        if (!(unit->unk58 | unit->unk5A)) {
            landed = 1;
        }
    }
    return landed;
}

// Retail leaves the delay slots of the branches to the exit empty where the next
// instruction writes $v0. So the function has a return type and no return value.
s32 func_800AFED4(CondorUnit* unit) {
    s16 hit;

    func_800B4720(unit);
    switch (unit->unk2B) {
    case 0:
    case 1:
        unit->unk60 += 0x80;
        func_800AF278(unit);
        break;
    case 2:
    case 3:
        unit->unk60 += 0x200;
        unit->unk52 = ((s16)unit->unk0E >> 8) + unit->unk52;
        unit->unk0E += 0x14;
        break;
    case 4:
    case 5:
        func_800B4720(unit);
        func_800B4720(unit);
        unit->unk60 = 0x200;
        if (unit->unk10 >= 4) {
            if (unit->unk43 == 4) {
                hit = func_800AF278(unit);
            } else {
                hit = func_800AF470(unit);
            }
            if (hit) {
                unit->unk10 = 2;
            }
        }
        unit->unk10--;
        if (unit->unk10 == 0) {
            unit->flags = 0;
        }
        break;
    }
    switch (unit->unk2B) {
    case 0:
    case 1:
        unit->unk10--;
        if (unit->unk10 == 0) {
            unit->flags = 0;
            unit->unk05 = 0;
            CondorSound(0, 2);
        }
        break;
    case 2:
    case 3:
        if (CondorShotLanded(unit)) {
            unit->flags = 0;
            unit->unk05 = 0;
            func_800AFD74(unit);
        }
        break;
    }
}

s32 func_800B00F4(void) {
    CondorUnit* unit;
    s16 i;

    if (D_8012C3E8 < 2 && D_8012C42C == 0 && D_8012C3EC != 7) {
        for (i = 40, unit = &D_800BE8C0[40]; i < 70; unit++, i++) {
            if (unit->flags == 0) {
                continue;
            }
            unit->unk18--;
            if (unit->unk18 != 0) {
                continue;
            }
            unit->unk18 = unit->unk1A;
            if (unit->unk06 == 0x18) {
                func_800AFED4(unit);
                continue;
            }
            if (unit->state == 7) {
                CondorUnit* owner = &D_800BE8C0[unit->unk43];

                if (owner->unk05 != 0) {
                    unit->flags = 0;
                }
                if (owner->state != 2) {
                    unit->flags = 0;
                }
            }
            if (unit->unk06 == 0xB && func_800A2068(unit, 20, 40) != -1) {
                CondorUnit* other;

                unit->flags = 0;
                unit->unk05 = 0;
                func_800AFD74(unit);
                other = &D_800BE8C0[unit->unk41];
                if (other->flags != 0 && other->unk06 == 0xD) {
                    other->unk24 &= 0x7F;
                }
            }
            func_800B3644(unit);
            if (unit->unk2C == 0xFF) {
                unit->flags = 0;
                unit->unk05 = 0;
            }
        }
    }
}

void CondorAngleToVectorScaled(s32 angle, s16 len) {
    s32 step;
    s32 sn;
    s32 oct;
    s32 cs;

    step = angle & 0x3FF;
    sn = (rsin(step) * len) >> 12;
    oct = angle & 0xC00;
    cs = (rcos(step) * len) >> 12;
    switch (oct) {
    case 0x0:
        D_8012C544 = -sn;
        D_8012C548 = cs;
        break;
    case 0x400:
        D_8012C544 = -cs;
        D_8012C548 = -sn;
        break;
    case 0x800:
        D_8012C544 = sn;
        D_8012C548 = -cs;
        break;
    case 0xC00:
        D_8012C544 = cs;
        D_8012C548 = sn;
        break;
    default:
        D_8012C544 = sn;
        D_8012C548 = cs;
        break;
    }
}

void func_800B0404(CondorUnit* owner, CondorUnit* unit) {
    switch (owner->unk06) {
    case 4:
    case 19:
        unit->unk2B = 4;
        unit->height = 2;
        unit->width = 2;
        unit->unk4A -= 0x10;
        unit->unk52 -= 0x10;
        CondorUnitSound(unit, 0xE4);
        break;
    case 5:
        unit->unk2B = 0;
        CondorSoundAt(0xF3, 2, unit->unk48);
        break;
    case 6:
        unit->unk2B = 0;
        func_800B0604(unit, 0);
        func_800B0604(unit, 1);
        CondorSoundAt(0xE6, 2, unit->unk48);
        break;
    case 7:
        unit->unk2B = 2;
        unit->unk4A -= 0x28;
        unit->unk52 -= 0x28;
        CondorSoundPan(0xE7, 2, (unit->unk48 & 0x1FF) >> 2);
        break;
    case 8:
        unit->unk2B = 3;
        unit->unk4A -= 0x28;
        unit->unk52 -= 0x28;
        CondorSoundPan(0xE7, 2, (unit->unk48 & 0x1FF) >> 2);
        break;
    case 24:
        if (unit->unk2B == 0) {
            unit->unk48 -= 0x10;
            unit->unk50 -= 0x10;
        } else {
            unit->unk48 += 0x10;
            unit->unk50 += 0x10;
        }
        unit->unk2B = 0;
        break;
    }
}

// The first free unit slot among the 29 that hold shots, or 0xFFFF.
static inline u16 CondorFindFreeShot(void) {
    CondorUnit* unit;
    s32 i;

    for (unit = &D_800BE8C0[40], i = 40; i < 69; i++, unit++) {
        if (unit->flags == 0) {
            return i;
        }
    }
    return 0xFFFF;
}

// D_8012C544 and D_8012C548 get the vector of length len at angle (12-bit).
static inline void CondorScaledVector(s32 angle, s16 len) {
    s32 step;
    s32 sn;
    s32 oct;
    s32 cs;

    step = angle & 0x3FF;
    sn = (rsin(step) * len) >> 12;
    oct = angle & 0xC00;
    cs = (rcos(step) * len) >> 12;
    switch (oct) {
    case 0x0:
        D_8012C544 = -sn;
        D_8012C548 = cs;
        break;
    case 0x400:
        D_8012C544 = -cs;
        D_8012C548 = -sn;
        break;
    case 0x800:
        D_8012C544 = sn;
        D_8012C548 = -cs;
        break;
    case 0xC00:
        D_8012C544 = cs;
        D_8012C548 = sn;
        break;
    default:
        D_8012C544 = sn;
        D_8012C548 = cs;
        break;
    }
}

// D_8012C544 and D_8012C548 get the step from (x0, y0) to (x1, y1): 0x100 on the
// longer axis and the ratio on the other, with the signs of the direction.
static inline void CondorDirectionBetween(s32 x0, s32 y0, s32 x1, s32 y1) {
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
}

s16 func_800B0604(CondorUnit* unit, s32 kind) {
    CondorUnit* shot;
    s16 offset[2];
    u16 slot;
    s32 model;
    s16 fall;
    s16 distance;
    s16 i;
    s32 angle;
    s32 power;
    s16 copied;
    s16 type;

    slot = CondorFindFreeShot();
    if (slot != 0xFFFF) {
        type = kind;
        copied = type < 2;
        if (copied) {
            model = 24;
        } else {
            model = kind;
        }
        D_800BE8BC->kind = model;
        D_800BE8BC->unk4 = D_800BE8BC->unk3 = 0;
        D_800BE8BC->unk1 = D_800BE8BC->unk2 = 0;
        shot = &D_800BE8C0[slot];
        offset[0] = D_800BE8BC->unk1;
        offset[1] = D_800BE8BC->unk2;
        func_800AC72C(shot, D_800BE8BC, slot, offset);
        shot->unk48 = unit->unk48;
        shot->unk4A = unit->unk4A;
        shot->unk4C = unit->unk4C;
        shot->unk50 = unit->unk50;
        shot->unk52 = unit->unk52;
        shot->unk54 = unit->unk54;
        angle = unit->unk34;
        shot->unk4C = (s16)shot->unk4C - 20;
        shot->unk34 = angle;
        shot->unk54 = (s16)shot->unk54 - 20;
        power = unit->unk12;
        shot->unk18 = 1;
        shot->unk1A = 1;
        shot->unk12 = power;
        shot->unk43 = (u8)unit->unk06;
        if (type < 25) {
            if (copied) {
                shot->unk2B = kind;
                shot->unk10 = unit->unk10;
                shot->unk43 = unit->unk43;
            } else {
                shot->unk10 = unit->unk14;
            }
            func_800B0404(unit, shot);
            {
                u16 frame;
                u16* anim;
                s32 skip;

                anim = (u16*)((u16)(shot->unk30 + shot->unk32) + 0x80180000);
                frame = *anim;
                if (frame == 0xFFFF) {
                    shot->unk2C = 0xFF;
                    func_800ABE54(shot);
                } else {
                    if (frame == 0xFFFE) {
                        shot->unk32 = 0;
                        anim = (u16*)(shot->unk30 + 0x80180000);
                        frame = *anim;
                    }
                    skip = frame & 0x80;
                    model = frame & 0xFF;
                    if (skip != 0) {
                        model = 0;
                    }
                    shot->unk2B = model;
                    shot->unk2C = frame >> 8;
                    if (skip == 0) {
                        func_800ABE54(shot);
                    }
                    shot->unk32 += 2;
                }
            }
        }
        shot->unk11 = shot->unk10;
        switch (shot->unk2B) {
        case 2:
        case 3:
            CondorScaledVector(shot->unk34, unit->unk14);
            break;
        default:
            CondorScaledVector(shot->unk34, 100);
            break;
        }
        shot->unk26 = shot->unk48 + (u16)D_8012C544;
        shot->unk28 = shot->unk4A + (u16)D_8012C548;
        CondorDirectionBetween(shot->unk48, shot->unk4A, shot->unk26, shot->unk28);
        shot->unk58 = D_8012C544;
        shot->unk5A = D_8012C548;
        switch (shot->unk2B) {
        case 2:
        case 3:
            if ((s16)shot->unk58 == 0x100) {
                distance = shot->unk48 - shot->unk26;
            } else {
                distance = shot->unk4A - shot->unk28;
            }
            if (distance < 0) {
                distance = -distance;
            }
            fall = 0;
            for (i = 0; i < distance / 2; i++) {
                fall += 20;
            }
            shot->unk0E = distance * 2 - fall;
            break;
        }
        return (s16)slot;
    }
    return -1;
}

static inline void CondorPreviewVector(s16 angle, s16 len) {
    s32 step;
    s32 sn;
    s32 oct;
    s32 cs;

    step = angle & 0x3FF;
    sn = (rsin(step) * len) >> 12;
    oct = angle & 0xC00;
    cs = (rcos(step) * len) >> 12;
    switch (oct) {
    case 0x0:
        D_8012C544 = -sn;
        D_8012C548 = cs;
        break;
    case 0x400:
        D_8012C544 = -cs;
        D_8012C548 = -sn;
        break;
    case 0x800:
        D_8012C544 = sn;
        D_8012C548 = -cs;
        break;
    case 0xC00:
        D_8012C544 = cs;
        D_8012C548 = sn;
        break;
    default:
        D_8012C544 = sn;
        D_8012C548 = cs;
        break;
    }
}

static inline void CondorPreviewMovement(s32 x0, s32 y0, s32 x1, s32 y1) {
    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
}

void func_800B0D50(void) {
    CondorUnit* preview;
    CondorUnit* unit;
    s32 angle;

    if (D_8012C41C != -1) {
        preview = &D_800BE8C0[69];
        unit = &D_800BE8C0[D_8012C41C];
        D_800BE8C0[69].unk48 = unit->unk48;
        D_800BE8C0[69].unk4A = unit->unk4A;
        D_800BE8C0[69].unk4C = unit->unk4C;
        D_800BE8C0[69].unk50 = unit->unk50;
        D_800BE8C0[69].unk52 = unit->unk52;
        D_800BE8C0[69].unk54 = unit->unk54;
        angle = unit->unk34;
        ((SVECTOR*)&D_800BE8C0[69].unk48)->vz -= 10;
        ((SVECTOR*)&D_800BE8C0[69].unk50)->vz -= 10;
        D_800BE8C0[69].unk34 = angle;
        D_800BE8C0[69].unk52 -= D_8012C760[unit->unk06];
        D_800BE8C0[69].unk60 = 0;
        D_800BE8C0[69].unk62 = 0;
        D_800BE8C0[69].unk64 = angle;
        D_800BE8C0[69].unk36 = 0;
        if (D_8012C3EC == 0) {
            CondorPreviewVector(angle, 100);
            preview->unk26 = preview->unk48 + D_8012C544;
            preview->unk28 = preview->unk4A + D_8012C548;
            CondorPreviewMovement(preview->unk48, preview->unk4A, preview->unk26, preview->unk28);
            preview->unk58 = D_8012C544;
            preview->unk5A = D_8012C548;
        }
    } else {
        D_800BE8C0[69].unk48 = D_800BE8C0[69].unk50 = 0x400;
        D_800BE8C0[69].unk60 = 0;
        D_800BE8C0[69].unk62 = 0;
        D_800BE8C0[69].unk64 = 0;
        D_800BE8C0[68].unk48 = D_800BE8C0[68].unk50 = 0x400;
        D_800BE8C0[68].unk60 = 0;
        D_800BE8C0[68].unk62 = 0;
        D_800BE8C0[68].unk64 = 0;
        D_800BE8C0[67].unk48 = D_800BE8C0[67].unk50 = 0x400;
        D_800BE8C0[67].unk60 = 0;
        D_800BE8C0[67].unk62 = 0;
        D_800BE8C0[67].unk64 = 0;
    }
    if (D_8012C3EC == 8 || D_8012C3EC == 16) {
        unit = &D_800BE8C0[D_8012C41C];
        switch (unit->unk06) {
        case 5:
            preview = &D_800BE8C0[68];
            D_800BE8C0[68].unk2B = 0;
            func_800ABC18(preview, 1);
            D_800BE8C0[68].unk70 = *(s32*)&D_8012C388 / (u16)D_8012C448;
            break;
        case 6:
            preview = &D_800BE8C0[68];
            D_800BE8C0[68].unk2B = 0;
            func_800ABC18(preview, 1);
            D_800BE8C0[68].unk70 = (*(s32*)&D_8012C388 / (u16)D_8012C448) * 100 / 75;
            break;
        case 7:
        case 8:
        default:
            preview = &D_800C0828[0];
            D_800C0828[0].unk2B = 1;
            func_800ABC18(preview, 2);
            break;
        }
        preview->unk48 = unit->unk48;
        preview->unk4A = unit->unk4A;
        preview->unk4C = unit->unk4C;
        preview->unk50 = unit->unk50;
        preview->unk52 = unit->unk52;
        preview->unk54 = unit->unk54;
        preview->unk34 = unit->unk34;
        preview->unk4C = (s16)preview->unk4C - 10;
        preview->unk54 = (s16)preview->unk54 - 10;
        preview->unk62 = 0;
        preview->unk64 = 0;
        preview->unk36 = 0;
        preview->unk60 = 0x400;
        if (preview - D_800BE8C0 == 68) {
            preview->unk62 = unit->unk34;
        } else {
            CondorPreviewVector(unit->unk36, D_8012C5DC);
            preview->unk50 = unit->unk50 + D_8012C544;
            preview->unk52 = unit->unk52 + D_8012C548 - 40;
            if (unit->unk06 == 8) {
                preview->unk68 = (*(s32*)&D_8012C388 / (u16)D_8012C448) * 2;
            } else {
                preview->unk68 = *(s32*)&D_8012C388 / (u16)D_8012C448;
            }
        }
    }
}

// Sets up units 67 to 69. The field stores go through D_800C0828: retail writes
// them by address while a register holds the unit, which one symbol cannot give.
void func_800B1620(void) {
    CondorUnit* unit;
    s16 offset[3];

    D_800BE8BC->unk4 = D_800BE8BC->unk3 = 0;
    D_800BE8BC->unk1 = D_800BE8BC->unk2 = 0;
    offset[0] = offset[1] = offset[2] = 0;
    D_800BE8BC->kind = 0x1A;
    unit = &D_800BE8C0[69];
    func_800AC72C(unit, D_800BE8BC, 69, offset);
    unit--;
    D_800BE8BC->kind = 0x1B;
    func_800AC72C(unit, D_800BE8BC, 68, offset);
    D_800C0828[1].unk2B = 0;
    func_800ABC18(unit, 1);
    unit--;
    D_800BE8BC->kind = 0x1B;
    func_800AC72C(unit, D_800BE8BC, 67, offset);
    D_800C0828[0].unk2B = 1;
    func_800ABC18(unit, 2);
    D_800C0828[2].unk48 = D_800C0828[2].unk50 = 0x400;
    D_800C0828[2].unk60 = 0;
    D_800C0828[2].unk62 = 0;
    D_800C0828[2].unk64 = 0;
    D_800C0828[1].unk48 = D_800C0828[1].unk50 = 0x400;
    D_800C0828[1].unk60 = 0;
    D_800C0828[1].unk62 = 0;
    D_800C0828[1].unk64 = 0;
    D_800C0828[0].unk48 = D_800C0828[0].unk50 = 0x400;
    D_800C0828[0].unk60 = 0;
    D_800C0828[0].unk62 = 0;
    D_800C0828[0].unk64 = 0;
}

s32 func_800B17A0(CondorUnit* src, u8 kind) {
    CondorUnit* shot;
    s16 offset[2];
    u16 slot;
    s32 result;

    slot = CondorFindFreeShot();
    if (slot == 0xFFFF) {
        result = -1;
    } else {
        D_800BE8BC->kind = kind;
        D_800BE8BC->unk4 = D_800BE8BC->unk3 = 0;
        D_800BE8BC->unk1 = D_800BE8BC->unk2 = 0;
        offset[0] = D_800BE8BC->unk1;
        offset[1] = D_800BE8BC->unk2;
        shot = &D_800BE8C0[slot];
        func_800AC72C(shot, D_800BE8BC, slot, offset);
        shot->unk48 = src->unk48;
        shot->unk4A = src->unk4A;
        shot->unk4C = src->unk4C;
        shot->unk50 = src->unk50;
        shot->unk52 = src->unk52;
        shot->unk54 = src->unk54;
        shot->unk34 = src->unk34;
        result = (s16)slot;
    }
    return result;
}

// Sets up one draw buffer: the tile modes, the sprites, the unit polygons, the
// marks, the panel quad and its four vertices, the fade line and the zone fills.
void func_800B18E0(CondorDrawBuffer* buffer, u16 tpage, u16 clut, s16 index) {
    SPRT_16* sprite;
    CondorUnit* unit;
    CondorShadedTriangles* shaded;
    CondorTriangles* textured;
    POLY_G3* polyG3;
    POLY_GT3* polyGT3;
    POLY_FT4* polyFT4;
    POLY_F4* polyF4;
    CondorQuad* panel;
    CondorMark* mark;
    s16 depth;
    s32 row;
    s32 i;

    D_8012C434 = 0x60;
    D_8012C438 = 0;
    D_8012C43C = 0;
    SetDrawMode(&buffer->tileModes[0], 0, 0, GetTPage(1, 0, 0x140, 0), NULL);
    SetDrawMode(&buffer->tileModes[1], 0, 0, GetTPage(1, 0, 0x1C0, 0), NULL);
    SetDrawMode(&buffer->tileModes[2], 0, 0, GetTPage(1, 0, 0x140, 0x100), NULL);
    SetDrawMode(&buffer->tileModes[3], 0, 0, GetTPage(1, 0, 0x1C0, 0x100), NULL);
    SetDrawMode(&buffer->tileModes[4], 0, 0, GetTPage(1, 0, 0x240, 0), NULL);
    SetDrawMode(&buffer->tileModes[5], 0, 0, GetTPage(1, 0, 0x2C0, 0), NULL);
    SetDrawMode(&buffer->tileModes[6], 0, 0, GetTPage(1, 0, 0x240, 0x100), NULL);
    SetDrawMode(&buffer->tileModes[7], 0, 0, GetTPage(1, 0, 0x2C0, 0x100), NULL);
    sprite = buffer->unk5330;
    for (row = 0; row < 14; row++) {
        for (i = 0; i < 21; sprite++, i++) {
            SetSprt16(sprite);
            SetSemiTrans(sprite, 0);
            sprite->clut = GetClut(0, 0x1F0);
            sprite->u0 = 0;
            sprite->v0 = 0;
            sprite->r0 = 0;
            sprite->g0 = 0;
            sprite->b0 = 0;
        }
    }
    unit = D_800BE8C0;
    for (row = 0; row < 70; row++) {
        shaded = D_800C0990[row].triangles;
        for (i = 0; i < 52; i++, shaded++) {
            polyG3 = &shaded->poly[index];
            SetPolyG3(polyG3);
            SetSemiTrans(polyG3, 0);
        }
        unit->flags = 0;
        unit++;
    }
    for (row = 0; row < 3; row++) {
        textured = D_80107C28[row].triangles;
        for (i = 0; i < 52; i++, textured++) {
            polyGT3 = &textured->poly[index];
            SetPolyGT3(polyGT3);
            SetSemiTrans(polyGT3, 1);
            polyGT3->u0 = polyGT3->u1 = polyGT3->u2 = 0x20;
            polyGT3->v0 = polyGT3->v1 = polyGT3->v2 = 0x10;
            polyGT3->tpage = GetTPage(0, 1, 0x340, 0);
            polyGT3->clut = GetClut(0x340, 0xF1);
        }
    }
    sprite = buffer->sprites;
    for (i = 0; i < 300; sprite++, i++) {
        SetSprt16(sprite);
        SetShadeTex(sprite, 1);
        sprite->r0 = 0xFF;
        sprite->g0 = 0xFF;
        sprite->b0 = 0xFF;
    }
    polyFT4 = buffer->marks;
    mark = D_8011CB3C;
    for (i = 0; i < 8; i++) {
        mark->unk8 = 0xFF;
        mark->unk9 = 0;
        SetPolyFT4(polyFT4);
        SetShadeTex(polyFT4, 0);
        SetSemiTrans(polyFT4, 0);
        polyFT4->r0 = 0x80;
        polyFT4->g0 = 0x80;
        polyFT4->b0 = 0x80;
        polyFT4->tpage = GetTPage(0, 0, 0x340, 0);
        polyFT4->clut = GetClut(0x340, 0xF1);
        polyFT4->u0 = 0;
        polyFT4->v0 = 0;
        polyFT4->u1 = 0x3F;
        polyFT4->v1 = 0;
        polyFT4->u2 = 0;
        polyFT4->v2 = 0x20;
        polyFT4->u3 = 0x3F;
        polyFT4->v3 = 0x20;
        polyFT4++;
        mark++;
    }
    polyFT4 = &buffer->unk6974;
    SetPolyFT4(polyFT4);
    SetShadeTex(polyFT4, 0);
    SetSemiTrans(polyFT4, 1);
    buffer->unk6974.r0 = 0x80;
    buffer->unk6974.g0 = 0x80;
    buffer->unk6974.b0 = 0x80;
    buffer->unk6974.tpage = GetTPage(0, 0, 0x380, 0);
    buffer->unk6974.clut = GetClut(0x380, 0xF2);
    buffer->unk6974.v0 = 0x30;
    buffer->unk6974.v1 = 0x30;
    buffer->unk6974.u0 = 0;
    buffer->unk6974.u1 = 0x5F;
    buffer->unk6974.u2 = 0;
    buffer->unk6974.v2 = 0x70;
    buffer->unk6974.u3 = 0x5F;
    buffer->unk6974.v3 = 0x70;
    panel = &buffer->quad;
    polyF4 = &panel->poly[index];
    SetPolyF4(polyF4);
    SetShadeTex(polyF4, 0);
    SetSemiTrans(polyF4, 1);
    polyF4->r0 = 0x40;
    polyF4->g0 = 0x40;
    polyF4->b0 = 0x40;
    depth = D_8012C388;
    buffer->quadVertex[0].vx = -0x20;
    buffer->quadVertex[0].vy = -8;
    buffer->quadVertex[0].vz = depth;
    buffer->quadVertex[1].vx = 0x20;
    buffer->quadVertex[1].vy = -8;
    buffer->quadVertex[1].vz = depth;
    buffer->quadVertex[2].vx = -0x20;
    buffer->quadVertex[2].vy = 8;
    buffer->quadVertex[2].vz = depth;
    buffer->quadVertex[3].vx = 0x20;
    buffer->quadVertex[3].vy = 8;
    buffer->quadVertex[3].vz = depth;
    SetDrawMode(&panel->mode, 0, 0, GetTPage(0, 2, 0x350, 0x10), NULL);
    for (i = 15; i >= 0; i--) {
        D_8012C5FC[i].timer = 0;
    }
    SetLineF2(&buffer->fade);
    SetShadeTex(&buffer->fade, 0);
    SetSemiTrans(&buffer->fade, 1);
    buffer->fade.r0 = 0;
    buffer->fade.g0 = 0;
    buffer->fade.b0 = 0;
    buffer->fade.x0 = 0;
    buffer->fade.w = 0x200;
    buffer->fade.h = 0x200;
    buffer->fade.y0 = 0x200;
    for (i = 0; i < 4; i++) {
        SetPolyF3(&buffer->zoneFill[i]);
        SetShadeTex(&buffer->zoneFill[i], 0);
        SetSemiTrans(&buffer->zoneFill[i], 1);
        switch (i) {
        case 0:
            setRGB0(&buffer->zoneFill[0], 0xC0, 0xC0, 0xC0);
            break;
        case 1:
            setRGB0(&buffer->zoneFill[1], 0x60, 0x10, 0x10);
            break;
        case 2:
            setRGB0(&buffer->zoneFill[2], 0x10, 0x60, 0x10);
            break;
        case 3:
            setRGB0(&buffer->zoneFill[3], 0x10, 0x60, 0x60);
            break;
        }
    }
}

static inline s16 CondorSignedCoordinate(s16 value) {
    if (value & 0x8000) {
        return value - 0x10000;
    }
    return value;
}

static inline s16 CondorMinimum3(s16 first, s16 second, s16 third) {
    if (first <= second) {
        if (third >= first) {
            return first;
        }
        return third;
    }
    if (third >= second) {
        return second;
    }
    return third;
}

static inline s16 CondorMaximum3(s16 first, s16 second, s16 third) {
    if (first >= second) {
        if (first >= third) {
            return first;
        }
        return third;
    }
    if (second < third) {
        return third;
    }
    return second;
}

// The unused transform locals retain the retail frame; their original types are unknown.
void func_800B1FD0(CondorZone* zone) {
    MATRIX transforms[2];
    VECTOR scale;
    SVECTOR rotation;
    SVECTOR position;
    MATRIX matrix;
    SVECTOR normal;
    s16 thirdX;
    s16 thirdY;
    s16 secondX;
    s16 secondY;
    s16 firstX;
    s16 firstY;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    position.vx = 0;
    position.vy = 0;
    position.vz = 0;
    firstX = CondorSignedCoordinate(zone->unk28.vx) + 0x4000;
    secondX = CondorSignedCoordinate(zone->unk30.vx) + 0x4000;
    thirdX = CondorSignedCoordinate(zone->unk38.vx) + 0x4000;
    zone->left = CondorMinimum3(firstX, secondX, thirdX);
    zone->right = CondorMaximum3(firstX, secondX, thirdX);
    firstY = CondorSignedCoordinate(zone->unk28.vy) + 0x4000;
    secondY = CondorSignedCoordinate(zone->unk30.vy) + 0x4000;
    thirdY = CondorSignedCoordinate(zone->unk38.vy) + 0x4000;
    zone->top = CondorMinimum3(firstY, secondY, thirdY);
    zone->bottom = CondorMaximum3(firstY, secondY, thirdY);
    zone->unk48 = 0x100;
    zone->unk4A = 0;
}

// A zone of the data file, 0x20 bytes: four corners and the three neighbours,
// which are stored high byte first.
typedef struct {
    /* 0x00 */ CondorVertex vertex[4];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u8 unk1E[2];
} CondorZoneRecord;

void func_800B1FD0(CondorZone* zone);

// It builds the zone table from the data file: the corners with y and z
// exchanged, their place on the screen, the neighbours, and one outline for
// each draw buffer. The outlines follow the 512 zones in memory.
void func_800B21A8(u8* src, CondorZone* zones) {
    long sxy; // x in the low half, y in the high half
    long p;
    long flag;
    CondorZone* zone;
    CondorZoneRecord* rec;
    LINE_F4* line;
    LINE_F4* other;
    u32 word;
    s16 i;

    D_8012C434 = 0x60;
    D_8012C438 = 0x198;
    zone = zones;
#ifndef PLATFORM_PSYZ
    line = (LINE_F4*)((u8*)zone + 0x9800);
    other = (LINE_F4*)((u8*)zone + 0xD000);
#else
    // D_80115B3C follows the 512 zones on the PS1. Natively a LINE_F4 is
    // larger, and the outlines are their own C object.
    line = D_80115B3C[0];
    other = D_80115B3C[1];
#endif
    D_8012C518 = src[0] + (src[1] << 8);
    rec = (CondorZoneRecord*)(src + 0x10);
    for (i = 0; i < D_8012C518; i++) {
        SetLineF4(line);
        SetShadeTex(line, 1);
        zone->vertex[0].vx = rec->vertex[0].vx;
        zone->vertex[0].vy = rec->vertex[0].vy;
        zone->vertex[0].vz = rec->vertex[0].vz;
        zone->vertex[1].vx = rec->vertex[1].vx;
        zone->vertex[1].vy = rec->vertex[1].vy;
        zone->vertex[1].vz = rec->vertex[1].vz;
        zone->vertex[2].vx = rec->vertex[2].vx;
        zone->vertex[2].vy = rec->vertex[2].vy;
        zone->vertex[2].vz = rec->vertex[2].vz;
        zone->vertex[3].vx = rec->vertex[3].vx;
        zone->vertex[3].vy = rec->vertex[3].vy;
        zone->vertex[3].vz = rec->vertex[3].vz;
        zone->vertex[0].vy = rec->vertex[0].vz;
        zone->vertex[1].vy = rec->vertex[1].vz;
        zone->vertex[2].vy = rec->vertex[2].vz;
        zone->vertex[3].vy = rec->vertex[3].vz;
        zone->vertex[0].vz = -rec->vertex[0].vy;
        zone->vertex[1].vz = -rec->vertex[1].vy;
        zone->vertex[2].vz = -rec->vertex[2].vy;
        zone->vertex[3].vz = -rec->vertex[3].vy;
        RotTransPers(&zone->vertex[1], &sxy, &p, &flag);
        zone->unk28.vx = sxy - D_8012C6EC[0] - 0xA0;
        zone->unk28.vy = (sxy >> 16) - D_8012C6EC[1] - 0x78;
        RotTransPers(&zone->vertex[2], &sxy, &p, &flag);
        zone->unk30.vx = sxy - D_8012C6EC[0] - 0xA0;
        zone->unk30.vy = (sxy >> 16) - D_8012C6EC[1] - 0x78;
        RotTransPers(&zone->vertex[3], &sxy, &p, &flag);
        zone->unk38.vx = sxy - D_8012C6EC[0] - 0xA0;
        zone->unk38.vy = (sxy >> 16) - D_8012C6EC[1] - 0x78;
        zone->unk20 = rec->unk18;
        zone->unk22 = rec->unk1A;
        zone->unk24 = rec->unk1C;
        word = (u16)zone->unk20;
        zone->unk20 = (word >> 8) | (word << 8);
        word = (u16)zone->unk22;
        zone->unk22 = (word >> 8) | (word << 8);
        word = (u16)zone->unk24;
        zone->unk24 = (word >> 8) | (word << 8);
        func_800B1FD0(zone);
        line->r0 = 0x80;
        line->g0 = 0;
        line->b0 = 0;
        *other = *line;
        zone++;
        rec++;
        line++;
        other++;
    }
}

extern u8 D_8012C67C[];
extern u8 D_8012C69C[];
extern SVECTOR D_8012C6DC;
// The header of the file that is loaded at 0x801B0000: offsets of its pieces.
extern s32 D_801B0000[];
s32 func_800B2940(u32 offset, s32 x, s32 y, s32 clutX, s32 clutY);
s32 func_800B2A70(s32 x, s32 y, s32 clutX, s32 clutY);

// Sets up the 3D view from the camera block of the first file, then loads the
// big data file and copies its pieces to their fixed addresses.
void func_800B2520(s32 x, s32 y, s32 arg2) {
    u8* data;
    s32 offset;

    D_8012C390 = 0;
    InitGeom();
    SetGeomOffset(x, y);
    CondorLoadFileLzs(0, 0x80, (u_long*)0x801B0000);
    data = (u8*)0x801B0000;
    offset = D_801B0000[0];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    bcopy(offset + data, (u8*)0x8018FF80, 0x80);
    *(MATRIX*)D_8012C67C = *(MATRIX*)0x8018FF80;
    *(s32*)&D_8012C388 = *(s16*)0x8018FFA4;
    SetGeomScreen(*(s32*)&D_8012C388);
    SetRotMatrix((MATRIX*)D_8012C67C);
    SetTransMatrix((MATRIX*)D_8012C67C);
    D_8012C6DC.vx = 0x46;
    D_8012C6DC.vy = 0;
    D_8012C6DC.vz = 0;
    D_8012C6EC[0] = 0;
    D_8012C6EC[1] = 0;
    D_8012C6EC[2] = 0;
    RotMatrix(&D_8012C6DC, (MATRIX*)D_8012C69C);
    TransMatrix((MATRIX*)D_8012C69C, (VECTOR*)D_8012C6EC);
    MulMatrix2((MATRIX*)D_8012C69C, (MATRIX*)D_8012C67C);
    SetRotMatrix((MATRIX*)D_8012C67C);
    SetTransMatrix((MATRIX*)D_8012C67C);
    func_800B2A70(0x140, 0, 0, 0x1F0);
    CondorLoadFileLzs(3, 0x40000, (u_long*)0x801B0000);
    bcopy((u8*)0x801B0000, (u8*)0x80188000, 0x8000);
    func_800B2940(D_801B0000[5], 0x380, 0, 0x380, 0xF0);
    func_800B2940(D_801B0000[6], 0x3C0, 0, 0x3C0, 0xF0);
    func_800B2940(D_801B0000[7], 0x340, 0, 0x340, 0xF0);
    offset = D_801B0000[8];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    bcopy(offset + data, (u8*)0x80190000, 0x8000);
    offset = D_801B0000[9];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    bcopy(offset + data, (u8*)0x80198000, 0x8000);
    offset = D_801B0000[10];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    bcopy(offset + data, (u8*)0x801A0000, 0x8000);
    offset = D_801B0000[11];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    bcopy(offset + data, (u8*)0x801A8000, 0x8000);
}

void func_800B2804(void) {
    u8 table[24] = {0x00, 0x28, 0x28, 0x2C, 0x28, 0x14, 0x1C, 0x2C, 0x2C, 0x00, 0x00, 0x00,
                    0x28, 0x28, 0x14, 0x14, 0x30, 0x26, 0x1E, 0x28, 0x14, 0x14, 0x14, 0x14};
    u8* data;
    s32 offset;
    u32 i;

    for (i = 0; i < 24; i++) {
        D_8012C760[i] = table[i];
    }
    CondorLoadFile(4, 0x10000, (u_long*)0x80180000);
    CondorLoadFileLzs(0, 0x40000, (u_long*)0x801B0000);
    data = (u8*)0x801B0000;
    offset = ((s32*)0x801B0000)[2];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    func_800B21A8(offset + data, D_8010C33C);
    offset = ((s32*)0x801B0000)[3];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    bcopy(offset + data, (u8*)0x801B0000, 0x40000);
}

s32 func_800B2940(u32 offset, s32 x, s32 y, s32 clutX, s32 clutY) {
    TIM_IMAGE tim;
    s32 size;

    OpenTIM(&((u_long*)0x801B0000)[offset / 4]);
    ReadTIM(&tim);
    size = 0;
    if (tim.paddr != NULL) {
        D_8012AF3C.x = x;
        D_8012AF3C.y = y;
        D_8012AF3C.w = tim.prect->w;
        D_8012AF3C.h = tim.prect->h;
        LoadImage(&D_8012AF3C, tim.paddr);
        size = tim.prect->w | (tim.prect->h << 16);
    }
    if (tim.caddr != NULL) {
        D_8012AF3C.x = clutX;
        D_8012AF3C.y = clutY;
        D_8012AF3C.w = tim.crect->w;
        D_8012AF3C.h = tim.crect->h;
        LoadImage(&D_8012AF3C, tim.caddr);
    }
    DrawSync(0);
    return size;
}

s32 func_800B2A70(s32 x, s32 y, s32 clutX, s32 clutY) {
    TIM_IMAGE tim;

    CondorLoadFileLzs(1, 0x48000, (u_long*)0x801B0000);
    D_8012AF3C.x = clutX;
    D_8012AF3C.y = clutY;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 1;
    LoadImage(&D_8012AF3C, (u_long*)0x801B0014);
    DrawSync(0);
    D_8012AF3C.x = clutX;
    D_8012AF3C.y = clutY + 8;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 1;
    LoadImage(&D_8012AF3C, (u_long*)0x801B0014);
    DrawSync(0);
    D_8012AF3C.x = x;
    D_8012AF3C.y = y;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 0x200;
    LoadImage(&D_8012AF3C, (u_long*)0x801B0220);
    DrawSync(0);
    CondorLoadFileLzs(2, 0x48000, (u_long*)0x801B0000);
    D_8012AF3C.x = x + 0x100;
    D_8012AF3C.y = y;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 0x200;
    LoadImage(&D_8012AF3C, (u_long*)0x801B0000);
    DrawSync(0);
    CondorLoadFileLzs(5, 0x130000, (u_long*)0x80168000);
    D_8012AF3C.x = 0;
    D_8012AF3C.y = 0x1F1;
    D_8012AF3C.w = 0x100;
    D_8012AF3C.h = 1;
    LoadImage(&D_8012AF3C, (u_long*)0x80168014);
    DrawSync(0);
    return 0;
}

void CondorLoadFile(s32 index, s32 arg1, u_long* dst) {
    SystemLoadFileBySector(D_800BE7D8[index * 2], D_800BE7D8[(index * 2) + 1], dst, func_800B7630);
    while (SystemCdromReadChain() != 0) {
    }
}

void CondorLoadFileLzs(s32 index, s32 arg1, u_long* dst) {
    SysCdromStartLoadLzs(D_800BE7D8[index * 2], D_800BE7D8[(index * 2) + 1], dst, func_800B7630);
    while (SystemCdromReadChain() != 0) {
    }
}

s16 CondorUnitIsActive(CondorUnit* unit) {
    s32 kind = unit->unk13;
    s32 active = 0;

    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        active = 1;
        break;
    }
    return active;
}

void func_800B2D18(CondorUnit* unit) {
    CondorTriangles* tri;
    s32 count;
    s32 i;

    count = D_8012C368[0].count;
    tri = D_8012C368[0].triangles;
    for (i = 0; i < count; i++, tri++) {
        setRGB0(&tri->poly[D_8012C3F0], unit->unk05, 0, 0);
        setRGB1(&tri->poly[D_8012C3F0], unit->unk05, 0, 0);
        setRGB2(&tri->poly[D_8012C3F0], unit->unk05, 0, 0);
    }
}

void CondorUpdateUnits(void) {
    CondorUnit* unit;
    s32 i;

    for (unit = D_800BE8C0, i = 0; i < 40; i++, unit++) {
        if (unit->flags != 0) {
            func_800B3644(unit);
        }
    }
}

s32 func_800B2ED0(void) {
    CondorUnit* unit;
    s32 minY;
    s32 maxY;
    s32 i;
    s32 kind;
    s16 active;
    s16 edge;
    u16 previous;

    minY = 0x400;
    maxY = 0x1E0;
    for (unit = D_800BE8C0, i = 0; i < 40; unit++, i++) {
        if (unit->flags != 0) {
            if (unit->unk05 == 0) {
                if (unit->flags & 0x10) {
                    CondorUnitTickTimer(unit);
                }
            }
            if (unit->unk05 != 0) {
                if (D_8012C490 == 0) {
                    if (unit->unk05 == 0xFF) {
                        unit->unk05 = 0x50;
                        CondorSoundAt(0x16, 3, unit->unk48);
                        func_800ABC18(unit, 0);
                        D_8012C490 = 1;
                        D_8012C494 = i;
                    }
                } else if (D_8012C494 == i) {
                    if (unit->unk05 != 0xFF) {
                        unit->unk05 += 0xFE;
                        if (unit->unk05 == 0) {
                            unit->unk05 = 0;
                            unit->flags = 0;
                            D_8012C494 = -1;
                            D_8012C490 = 0;
                            if (unit->unk06 == 0x10 && D_8012C414 == 0) {
                                D_8012C414 = 1;
                            }
                        } else {
                            func_800B2D18(unit);
                        }
                    } else {
                        unit->unk05 = 0x3C;
                    }
                }
            } else {
                if (unit->unk06 >= 0x10) {
                    edge = unit->unk4A;
                    if (minY >= edge) {
                        minY = edge;
                    }
                } else {
                    edge = (u16)unit->unk4A + unit->unk16 * 16;
                    if (edge >= maxY) {
                        maxY = edge;
                    }
                }
                if (!(unit->flags & 4)) {
                    if (D_8012C3E8 < 2 && D_8012C42C == 0) {
                        unit->unk18 -= (u16)D_8012C5D4;
                        if (unit->unk18 == 0 || unit->unk18 > 0xFEFF) {
                            unit->unk18 = unit->unk1A;
                            func_800B3494(unit, i);
                        }
                    }
                } else if (D_8012C3E8 < 2 && D_8012C5CC == 0) {
                    kind = unit->unk13;
                    active = 0;
                    switch (kind) {
                    case 1:
                    case 2:
                    case 5:
                    case 6:
                    case 7:
                        active = 1;
                        break;
                    }
                    if (active) {
                        func_800B34F8(unit, i);
                    }
                }
                func_800B3644(unit);
            }
        }
    }
    previous = D_8012C52C;
    if (minY < 0x1C1) {
        D_8012C52C = 0x60;
    } else {
        D_8012C52C = 0x60 - (minY - 0x1C0) / 6;
    }
    if (D_8012C52C < 0x58 && (s16)previous >= 0x58) {
        CondorSound(0, 1);
    }
    D_8012C530 = maxY;
    if (maxY >= 0x3A0) {
        D_8012C530 = 0x3A0;
    }
}

void CondorUnitTickTimer(CondorUnit* unit) {
    if (unit->timer != 0) {
        unit->timer = unit->timer - 1;
        if (unit->timer == 0) {
            unit->flags &= 0xEF;
            if (unit->state != 2) {
                unit->state = 1;
                func_800AC498(unit);
            }
        }
    }
}

void func_800B332C(CondorUnit* unit) {
    u16 amount;
    s16 slot;
    s16 total;

    amount = CONDOR_DATA[14];
    unit->flags &= 0xBF;
    slot = CondorFindFreeTimedSprite();
    if (slot != 0xFF) {
        D_8012C5FC[slot].timer = 0x8001;
        D_8012C5FC[slot].unk2 = amount;
        D_8012C5FC[slot].x = unit->unk48;
        D_8012C5FC[slot].y = unit->unk4A;
        func_800A2798(slot, (s16)amount);
    }
    CondorSound(1, 4);
    total = unit->unk10;
    total += amount;
    if (total >= unit->unk11) {
        unit->flags &= 0xBF;
        total = unit->unk11;
    }
    unit->unk10 = total;
    if (D_8012C41C != -1) {
        func_800A427C();
    }
}

void func_800B3494(CondorUnit* unit, s32 arg1) {
    u16 flags = unit->flags;

    if (flags & 0x40) {
        func_800B332C(unit);
    }
    if (!(flags & 0x50)) {
        func_800B3A48(unit, arg1);
    }
}

void func_800B34F8(CondorUnit* unit, s32 index) {
    s32 other;

    if (CondorUnitOverlapAt(unit, unit->unk41) != -1) {
        if (unit->unk2D == 0) {
            other = D_800BE8C0[index].unk41;
            if (D_800BE8C0[other].unk2D == 0) {
                unit->unk2D = 1;
            }
        } else if (D_8012C3EC == 0) {
            other = func_800A698C(index, D_800BE8C0[index].unk41);
            if (other == 1) {
                unit->unk2D = 0;
                unit->unk2E = 0x78;
            }
        }
    } else {
        unit->flags = 1;
        unit->unk41 = 0xFF;
        unit->unk2D = 0;
        unit->unk2E = 0;
        unit->unk2F = 0;
        if (unit->unk06 < 0x10) {
            unit->unk34 = 0;
        } else {
            if (unit->unk24 & 0xFF) {
                unit->unk24--;
            }
            func_800AC1A8(unit);
        }
    }
}

void func_800B3644(CondorUnit* unit) {
    s32 result;
    s32 value;
    s32 hidden;
    u16 frame;
    u16 angle;

    angle = unit->unk38 & 0x1FF;
    if (unit->unk2C != 0xFF) {
        u8* data = (u8*)CONDOR_DATA;

        if (unit->unk2C == 0) {
            frame = *(u16*)(data + (u16)(unit->unk30 + unit->unk32));
            if (frame == 0xFFFF) {
                unit->unk2C = 0xFF;
                func_800ABE54(unit);
                result = 0;
            } else {
                if (frame == 0xFFFE) {
                    unit->unk32 = 0;
                    frame = *(u16*)(data + unit->unk30);
                }
                hidden = frame & 0x80;
                value = frame & 0xFF;
                if (hidden) {
                    value = 0;
                }
                unit->unk2B = value;
                unit->unk2C = frame >> 8;
                if (!hidden) {
                    func_800ABE54(unit);
                }
                unit->unk32 += 2;
                result = frame;
            }
            if (result & 0x80) {
                if (!(unit->unk38 & 0x200)) {
                    angle += 0x10;
                    unit->unk38 = angle;
                    if (angle >= 0x1FF) {
                        unit->unk38 = 0x3FF;
                    }
                } else {
                    angle += 0xFFF0;
                    unit->unk38 = angle | 0x200;
                    if (angle > 0xFEFF) {
                        unit->unk38 = 0;
                    }
                }
            }
        } else {
            unit->unk2C--;
        }
    }
    unit->unk36 = unit->unk34;
}

// One step of a unit that is not fighting. Kinds 16 and up count their delay
// down and go through func_800AC1A8; the others turn towards their goal.
void func_800B37B8(CondorUnit* unit) {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;

    if (unit->unk06 >= 0x10) {
        if (unit->unk24 & 0xFF) {
            unit->unk24--;
        }
        func_800AC1A8(unit);
    } else {
        unit->unk58 = 0;
        unit->unk5A = 0;
        unit->unk5C = 0;
        if (unit->unk26 | unit->unk28) {
            x0 = unit->unk48;
            y0 = unit->unk4A;
            x1 = unit->unk26;
            y1 = unit->unk28;
            D_8012C560 = 0;
            D_8012C55C = 0;
            D_8012C568 = 0;
            D_8012C564 = 0;
            D_8012C554 = x1 - x0;
            if (D_8012C554 < 0) {
                D_8012C564 = 1;
                D_8012C554 = -D_8012C554;
            }
            D_8012C558 = y1 - y0;
            if (D_8012C558 < 0) {
                D_8012C568 = 1;
                D_8012C558 = -D_8012C558;
            }
            if (D_8012C554 >= D_8012C558) {
                D_8012C544 = 0x100;
                if ((D_8012C558 << 8) == 0) {
                    D_8012C548 = 1;
                } else {
                    D_8012C548 = (D_8012C558 << 8) / D_8012C554;
                }
                if (D_8012C548 == 0) {
                    D_8012C548 = 1;
                }
            } else {
                D_8012C548 = 0x100;
                if ((D_8012C554 << 8) == 0) {
                    D_8012C544 = 1;
                } else {
                    D_8012C544 = (D_8012C554 << 8) / D_8012C558;
                }
                if (D_8012C544 == 0) {
                    D_8012C544 = 1;
                }
            }
            if (D_8012C564 != 0) {
                D_8012C544 = -D_8012C544;
            }
            if (D_8012C568 != 0) {
                D_8012C548 = -D_8012C548;
            }
            unit->unk58 = D_8012C544;
            unit->unk5A = D_8012C548;
        }
        unit->unk34 = func_800A7584((s16*)&unit->unk58);
    }
    unit->flags &= 0xF7;
}

void func_800B3A48(CondorUnit* unit, s32 arg1) {
    // Retail keeps 16 stack bytes that nothing reads. Two SVECTORs give that
    // size; what the locals were is not known.
    SVECTOR unusedA;
    SVECTOR unusedB;

    D_8012C58C = unit->unk3A;
    D_8012C590 = unit->unk3B;
    D_8012C594.vx = unit->unk48;
    D_8012C594.vy = unit->unk4A;
    D_8012C594.vz = unit->unk4C;
    D_8012C59C.vx = unit->unk50;
    D_8012C59C.vy = unit->unk52;
    D_8012C59C.vz = unit->unk54;
    if (unit->unk41 == 0xFF) {
        switch (unit->unk13) {
        case 1:
            func_800B5E38(unit);
            break;
        case 2:
            func_800B6688(unit);
            break;
        case 3:
        case 4:
            func_800B5A50(unit);
            break;
        case 5:
            func_800B6900(unit);
            break;
        case 6:
            func_800B69C4(unit);
            break;
        case 7:
            func_800B5678(unit);
            break;
        case 0:
            break;
        }
    } else {
        unit->unk04 &= 0xFD;
    }
}

// Puts the unit back where the position was saved.
static inline void CondorRestorePosition(CondorUnit* unit) {
    unit->unk3A = D_8012C58C;
    unit->unk3B = D_8012C590;
    unit->unk48 = D_8012C594.vx;
    unit->unk4A = D_8012C594.vy;
    unit->unk4C = D_8012C594.vz;
    unit->unk50 = D_8012C59C.vx;
    unit->unk52 = D_8012C59C.vy;
    unit->unk54 = D_8012C59C.vz;
}

static inline s16 CondorTryDirection(CondorUnit* unit, s32 turn) {
    CondorRestorePosition(unit);
    CondorAngleToVector((unit->unk34 + turn) & 0xFFF);
    unit->unk58 = D_8012C544;
    unit->unk5A = D_8012C548;
    func_800B4720(unit);
    func_800B4720(unit);
    return func_800A8158(unit);
}

s32 func_800B3B84(CondorUnit* unit) {
    s32 previous;
    s32 zone;

    previous = CondorTryDirection(unit, -0x80);
    if (previous != -1) {
        return previous;
    }
    zone = CondorTryDirection(unit, 0x80);
    if (zone != previous) {
        return zone;
    }
    previous = CondorTryDirection(unit, -0x420);
    if (previous != zone) {
        return previous;
    }
    zone = CondorTryDirection(unit, 0x420);
    if (zone != previous) {
        return zone;
    }
    previous = CondorTryDirection(unit, -0x720);
    if (previous != zone) {
        return previous;
    }
    {
        s16 last = CondorTryDirection(unit, 0x720);
        if (last != previous) {
            return last;
        }
    }
    return 0;
}

void func_800B4060(CondorUnit* unit) {
    CondorZone* zone;
    s16 index;

    func_800B4720(unit);
    func_800B4720(unit);
    index = func_800A8158(unit);
    if (index != -1) {
        unit->unk0A = index;
        zone = &D_8010C33C[unit->unk0A];
        unit->unk60 = zone->unk48;
        unit->unk64 = zone->unk4A;
        unit->unk54 = D_8012C388;
        CondorRestorePosition(unit);
        func_800B4720(unit);
    } else {
        unit->flags |= 0x20;
        CondorRestorePosition(unit);
        if ((s16)func_800A8454(unit) == 0 && (s16)func_800B3B84(unit) == 0) {
            CondorRestorePosition(unit);
        } else {
            func_800B4720(unit);
        }
    }
}

void func_800B42AC(CondorUnit* unit) {
    s16 zone;
    s16 index;

    zone = CondorUnitInZone(unit, unit->unk0A);
    if (unit->flags & 0x20) {
        if (zone != unit->unk0A) {
            zone = func_800A8158(unit);
            if (zone != -1) {
                CondorZone* currentZone;
                unit->unk0A = zone;
                currentZone = &D_8010C33C[unit->unk0A];
                unit->unk60 = currentZone->unk48;
                unit->unk64 = currentZone->unk4A;
                unit->unk54 = D_8012C388;
            } else {
                func_800B4060(unit);
            }
        } else {
            func_800B37B8(unit);
            func_800B4720(unit);
            zone = func_800A8158(unit);
            if (zone != -1) {
                CondorZone* currentZone;
                unit->unk0A = zone;
                currentZone = &D_8010C33C[unit->unk0A];
                unit->unk60 = currentZone->unk48;
                unit->unk64 = currentZone->unk4A;
                unit->unk54 = D_8012C388;
                unit->flags &= 0xDF;
            } else {
                func_800B4060(unit);
            }
        }
    } else if (zone != unit->unk0A) {
        zone = func_800A8158(unit);
        if (zone != -1) {
            CondorZone* currentZone;
            unit->unk0A = zone;
            currentZone = &D_8010C33C[unit->unk0A];
            unit->unk60 = currentZone->unk48;
            unit->unk64 = currentZone->unk4A;
            unit->unk54 = D_8012C388;
        } else {
            func_800B4060(unit);
        }
    }
    if (unit->unk26 == unit->unk48) {
        unit->unk58 = 0;
    }
    if (unit->unk28 == unit->unk4A) {
        unit->unk5A = 0;
    }
    if ((unit->unk58 | unit->unk5A) == 0) {
        unit->unk28 = 0;
        unit->unk26 = 0;
        if (unit->unk06 >= 0x10) {
            func_800AC1A8(unit);
        } else {
            unit->unk02 = 0;
            unit->unk04 &= 0xFE;
            unit->unk58 = 0;
            unit->unk5A = 0;
            unit->unk5C = 0;
            if (D_8012C41C == -1) {
                D_8012C41C = unit - D_800BE8C0;
                func_800A427C();
                D_8012C41C = -1;
            }
            index = unit - D_800BE8C0;
            D_8012C5CC = 4;
            D_8012C5D0 = 0;
            D_8012C4E0 = index;
            D_8012AF58 = 3;
            func_800A2FD4((s16)D_800BE8C0[index].unk06, index);
            D_8012C4E4 = 0;
            D_8012C4F8 = -8;
            D_8012C4F0 = -8;
            D_8012C4FC = 1;
            D_8012C4F4 = 1;
            CondorPlaySound(2, 1);
            CondorPlaySound(0, 2);
            CondorPlaySound(0, 3);
            CondorPlaySound(0, 4);
            D_8012C42C = 1;
            D_8012C5D0 = 0;
            D_8012C4B8 = -0x20;
            func_800A4B2C();
            D_8012C3EC = 0x11;
        }
    }
}

void func_800B46D4(CondorUnit* unit) {
    if (unit->unk58 | unit->unk5A) {
#ifdef PLATFORM_PSYZ
        // The PS1 call leaves unit in a0 from this function's caller.
        func_800B4720(unit);
#else
        func_800B4720();
#endif
        func_800B42AC(unit);
    }
}

void func_800B4720(CondorUnit* unit) {
    u16 step;

    step = unit->unk58 + unit->unk3A;
    unit->unk3A = step;
    step = step >> 8;
    if (step != 0) {
        if (step >= 0x80) {
            step |= 0xFF00;
        }
        unit->unk48 += step;
        unit->unk50 += step;
    }

    step = unit->unk5A + unit->unk3B;
    unit->unk3B = step;
    step = step >> 8;
    if (step != 0) {
        if (step >= 0x80) {
            step |= 0xFF00;
        }
        unit->unk4A += step;
        unit->unk52 += step;
    }
}

static inline s16 CondorCanFollow(CondorUnit* unit) {
    s32 kind = unit->unk13;
    s32 active = 0;

    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        active = 1;
        break;
    }
    return active;
}

static inline void CondorFaceUnit(CondorUnit* unit, CondorUnit* other) {
    s32 x0 = unit->unk48;
    s32 y0 = unit->unk4A;
    s32 x1;
    s32 y1;

    D_8012C560 = 0;
    D_8012C55C = 0;
    D_8012C568 = 0;
    D_8012C564 = 0;
    unit->flags |= 4;
    x1 = other->unk48;
    y1 = other->unk4A;
    D_8012C554 = x1 - x0;
    if (D_8012C554 < 0) {
        D_8012C564 = 1;
        D_8012C554 = -D_8012C554;
    }
    D_8012C558 = y1 - y0;
    if (D_8012C558 < 0) {
        D_8012C568 = 1;
        D_8012C558 = -D_8012C558;
    }
    if (D_8012C554 >= D_8012C558) {
        D_8012C544 = 0x100;
        if ((D_8012C558 << 8) == 0) {
            D_8012C548 = 1;
        } else {
            D_8012C548 = (D_8012C558 << 8) / D_8012C554;
        }
        if (D_8012C548 == 0) {
            D_8012C548 = 1;
        }
    } else {
        D_8012C548 = 0x100;
        if ((D_8012C554 << 8) == 0) {
            D_8012C544 = 1;
        } else {
            D_8012C544 = (D_8012C554 << 8) / D_8012C558;
        }
        if (D_8012C544 == 0) {
            D_8012C544 = 1;
        }
    }
    if (D_8012C564 != 0) {
        D_8012C544 = -D_8012C544;
    }
    if (D_8012C568 != 0) {
        D_8012C548 = -D_8012C548;
    }
    unit->unk58 = D_8012C544;
    unit->unk5A = D_8012C548;
    unit->unk34 = func_800A7584((s16*)&unit->unk58);
}

static inline void CondorStartUnitMenu(s16 ready) {
    D_8012C4E4 = 0;
    D_8012C4F8 = -8;
    D_8012C4F0 = -8;
    D_8012C4FC = ready;
    D_8012C4F4 = ready;
    CondorPlaySound(2, 1);
    CondorPlaySound(0, 2);
    CondorPlaySound(0, 3);
    CondorPlaySound(0, 4);
    D_8012C42C = ready;
    D_8012C5D0 = 0;
    D_8012C4B8 = -0x20;
    func_800A4B2C();
    D_8012C3EC = 0x11;
}

static inline void CondorSetMenuMode(s32 mode) { D_8012C5CC = mode; }

void func_800B47C8(CondorUnit* unit, s32 index) {
    CondorUnit* other;
    s16 target;
    s32 alreadyFollowing;

    target = -1;
    if (unit->unk06 < 0x10) {
        if (CondorCanFollow(unit)) {
            target = func_800A2068(unit, 20, 40);
        }
    } else {
        target = func_800A2068(unit, 0, 20);
    }
    if (target != -1) {
        other = &D_800BE8C0[target];
        alreadyFollowing = (unit->flags | other->flags) & 4;
        if (CondorCanFollow(unit)) {
            CondorFaceUnit(unit, other);
            if (unit->unk41 == 0xFF) {
                unit->unk41 = target;
            }
        }
        if (CondorCanFollow(other)) {
            CondorFaceUnit(other, unit);
            if (other->unk41 == 0xFF) {
                other->unk41 = index;
            }
        }
        if (unit->unk06 < 0x10) {
            D_8012C424 = index;
            ((DVECTOR*)D_8012C3AC)->vx = unit->unk48;
            ((DVECTOR*)D_8012C3AC)->vy = unit->unk4A;
            target = unit - D_800BE8C0;
        } else {
            D_8012C424 = target;
            ((DVECTOR*)D_8012C3AC)->vx = other->unk48;
            ((DVECTOR*)D_8012C3AC)->vy = other->unk4A;
            target = other - D_800BE8C0;
        }
        if (alreadyFollowing == 0) {
            CondorSetMenuMode(1);
            D_8012C5D0 = 0;
            D_8012C4E0 = target;
            D_8012AF58 = 0;
            func_800A2FD4((s16)D_800BE8C0[target].unk06, target);
            CondorStartUnitMenu(1);
        }
    }
}

extern CondorHit D_8012B860[];
extern s16 D_8012B960;
extern CondorHit D_8012B964[];
extern s16 D_8012BA64;

// Scans ahead after the unit's staggered cooldown expires.
static inline s16 CondorScanAhead(CondorUnit* unit) {
    CondorUnit probe;
    s16 target;
    u8 size;

    if (unit->unk3E == 0) {
        unit->unk3E = ((unit - D_800BE8C0) + 20) & 7;
        target = -1;
        if (unit->unk41 == 0xFF) {
            probe.unk48 = unit->unk48;
            probe.unk4A = unit->unk4A - unit->unk16 * 4;
            probe.unk4C = unit->unk4C;
            size = unit->unk16 * 16;
            probe.height = size;
            probe.width = size;
            target = func_800A224C(&probe, 0, 20);
            if (target != -1) {
                return target;
            }
        } else {
            return target;
        }
    } else {
        unit->unk3E--;
    }
    return -1;
}

// Chooses a target using the unit mode, hit kind and greatest missing health.
s16 func_800B4EFC(CondorUnit* unit) {
    s16 target;
    s16 damaged;
    s16 i;
    s16 most;
    s32 index;
    u16 animation;
    u16 mode;

    switch (unit->unk20) {
    case 1:
        target = CondorScanAhead(unit);
        break;
    case 2:
        target = CondorScanAhead(unit);
        if (target != -1) {
            {
                s16 count = D_8012B85C;
                CondorHit* hits;
                s16 damage;
                CondorUnit* other;
                s16 result;

                if (count == 0) {
                    damaged = -1;
                } else {
                    result = -1;
                    D_8012B960 = 0;
                    most = 0;
                    i = 0;
                    hits = D_8012B75C;
                    for (; i < count; hits++, i++) {
                        other = hits->unit;
                        damage = other->unk11 - other->unk10;
                        if (damage != 0) {
                            D_8012B860[D_8012B960].unit = other;
                            D_8012B860[D_8012B960].unk4 = (u16)hits->unk4;
                            D_8012B960++;
                            if (damage >= most) {
                                most = damage;
                                result = (u16)hits->unk4;
                            }
                        }
                    }
                    damaged = result;
                }
            }
            if (damaged != -1) {
                target = damaged;
            }
        }
        break;
    case 3:
        target = CondorScanAhead(unit);
        if (target != -1) {
            {
                CondorHit* hit;
                CondorUnit* other;
                s16 kind;
                s16 filterIndex;
                s16 matches;
                s16 count;
                s16 total = D_8012B85C;

                if (total == 0) {
                    damaged = -1;
                } else {
                    hit = D_8012B75C;
                    D_8012BA64 = 0;
                    matches = -1;
                    switch (unit->unk06) {
                    case 17:
                        kind = 3;
                        break;
                    case 18:
                        kind = 4;
                        break;
                    case 19:
                        kind = 2;
                        break;
                    default:
                        kind = 0;
                        break;
                    }
                    count = total;
                    for (filterIndex = 0; filterIndex < count; filterIndex++, hit++) {
                        other = hit->unit;
                        if (other->unk06 == kind) {
                            D_8012B964[D_8012BA64].unit = other;
                            D_8012B964[D_8012BA64].unk4 = kind;
                            matches = ++D_8012BA64;
                        }
                    }
                    damaged = matches;
                }
            }
            if (damaged != -1) {
                {
                    s16 count = D_8012BA64;
                    CondorHit* hits;
                    s16 damage;
                    CondorUnit* other;
                    s16 result;

                    if (count == 0) {
                        damaged = -1;
                    } else {
                        result = -1;
                        D_8012B960 = 0;
                        most = 0;
                        i = 0;
                        hits = D_8012B964;
                        for (; i < count; hits++, i++) {
                            other = hits->unit;
                            damage = other->unk11 - other->unk10;
                            if (damage != 0) {
                                D_8012B860[D_8012B960].unit = other;
                                D_8012B860[D_8012B960].unk4 = (u16)hits->unk4;
                                D_8012B960++;
                                if (damage >= most) {
                                    most = damage;
                                    result = (u16)hits->unk4;
                                }
                            }
                        }
                        damaged = result;
                    }
                }
            } else {
                {
                    s16 count = D_8012B85C;
                    CondorHit* hits;
                    s16 damage;
                    CondorUnit* other;
                    s16 result;

                    if (count == 0) {
                        damaged = -1;
                    } else {
                        result = -1;
                        D_8012B960 = 0;
                        most = 0;
                        i = 0;
                        hits = D_8012B75C;
                        for (; i < count; hits++, i++) {
                            other = hits->unit;
                            damage = other->unk11 - other->unk10;
                            if (damage != 0) {
                                D_8012B860[D_8012B960].unit = other;
                                D_8012B860[D_8012B960].unk4 = (u16)hits->unk4;
                                D_8012B960++;
                                if (damage >= most) {
                                    most = damage;
                                    result = (u16)hits->unk4;
                                }
                            }
                        }
                        damaged = result;
                    }
                }
            }
            if (damaged != -1) {
                target = damaged;
            }
        }
        break;
    case 4:
        if (D_8012C50C == 1) {
            animation = 0xA02;
            mode = unit->unk24;
            unit->unk04 = 1;
            unit->unk02 = 1;
            unit->unk40 = 0xFF;
            unit->unk41 = 0xFF;
            unit->unk20 = 0;
            if (((mode >> 8) & 15) == 6) {
                animation = 0x202;
            }
            unit->unk24 = animation;
            func_800AC1A8(unit);
            target = -1;
        } else {
            index = unit - D_800BE8C0;
            func_800B47C8(unit, index);
            target = CondorScanAhead(unit);
        }
        break;
    default:
        target = -1;
        break;
    }
    return target;
}

// Returns the tracked unit index, or -2 when the tracked unit has disappeared.
static inline s16 CondorTrackUnit(CondorUnit* unit) {
    s32 target = unit->unk40;

    if (target != -1) {
        if (D_800BE8C0[target].flags != 0) {
            ((DVECTOR*)D_8012C3AC)->vx = D_800BE8C0[target].unk48;
            ((DVECTOR*)D_8012C3AC)->vy = D_800BE8C0[target].unk4A;
            func_800AD32C(unit);
            return target;
        }
        unit->flags = 1;
        unit->unk02 = 0;
        unit->unk04 = 0;
        unit->unk26 = 0;
        unit->unk28 = 0;
        unit->unk2D = 0;
        unit->unk2E = 0;
        unit->unk3E = 0;
        unit->unk41 = 0xFF;
        unit->unk40 = 0xFF;
        return -2;
    }
    return -1;
}

static inline void CondorResumePath(CondorUnit* unit) {
    if (unit->unk24 & 0xFF) {
        unit->unk24--;
    }
    func_800AC1A8(unit);
    if (unit->unk28 >= unit->unk4A) {
        func_800AC1A8(unit);
    }
}

s32 func_800B5678(CondorUnit* unit) {
    s16 changed;
    s16 target;
    s32 index;
    s32 kind;
    s16 active;

    if (unit->unk06 == 0x13 && func_800B64EC(unit) == 1) {
        return 0;
    }
    changed = 0;
    switch (unit->unk02) {
    case 0:
        unit->unk02 = 1;
        unit->unk04 = 1;
        if (unit->state != 0) {
            changed = 1;
            unit->state = 0;
            unit->unk04 = 0;
        }
        break;
    case 1:
        target = -1;
        if (unit->unk1E == 0) {
            target = func_800B4EFC(unit);
        } else {
            unit->unk1E--;
        }
        if (target == -1) {
            if (unit->state != 1) {
                changed++;
                unit->state = 1;
                unit->unk04 |= 1;
            }
        } else {
            unit->unk40 = target;
            unit->unk02 = 3;
            unit->unk04 |= 2;
            ((DVECTOR*)D_8012C3AC)->vx = D_800BE8C0[target].unk48;
            ((DVECTOR*)D_8012C3AC)->vy = D_800BE8C0[target].unk4A;
            func_800AD32C(unit);
        }
        break;
    case 2:
        unit->unk04 = 2;
        break;
    case 3:
        if (unit->flags & 0x20) {
            if (unit->unk40 != 0xFF) {
                unit->unk40 = 0xFF;
                unit->unk02 = 1;
                unit->unk1E = unit->unk1A;
                CondorResumePath(unit);
            }
        } else {
            if (CondorTrackUnit(unit) == -2) {
                CondorResumePath(unit);
            }
        }
        break;
    }
    if (changed) {
        func_800AC498(unit);
    }
    index = unit - D_800BE8C0;
    if (unit->unk26 | unit->unk28) {
        func_800B46D4(unit);
    }
    kind = unit->unk13;
    active = 0;
    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        active = 1;
        break;
    }
    if (active) {
        func_800B47C8(unit, index);
    }
    if (unit->unk0A >= 0xCC && unit->unk0A < 0xD0 && D_8012C414 == 0) {
        D_8012C414 = 2;
    }
    return 0;
}

void func_800B5A50(CondorUnit* unit) {
    u16 changed;
    s16 other;

    changed = 0;
    switch (unit->unk02) {
    case 0:
        if (unit->unk3E != 0) {
            unit->unk3E--;
        } else {
            changed = 1;
            unit->unk02 = 2;
            unit->state = 2;
            unit->unk04 |= 2;
        }
        break;
    case 2:
        if (unit->unk2C == 0xFF) {
            if (unit->unk2E == 0) {
                other = func_800B0604(unit, 0x18);
                if (other != -1) {
                    unit->unk2E = other;
                }
            } else if (D_800BE8C0[unit->unk2E].flags == 0) {
                changed = 1;
                unit->unk02 = 4;
                unit->state = 5;
                unit->unk2E = 0;
                unit->unk3E = unit->unk3C;
                unit->unk04 &= 0xFD;
            }
        }
        break;
    case 4:
        if (unit->unk3E != 0) {
            unit->unk3E--;
        } else {
            changed = 1;
            unit->unk02 = 0;
            unit->state = 0;
            unit->unk2E = 0;
            unit->unk3E = unit->unk3D;
        }
        break;
    }
    if (changed) {
        func_800AC498(unit);
    }
}

// Aims the unit at the unit it follows. When that unit is gone, the unit goes
// back to idle. The index comes from a `u8`, so the test against -1 never fails.
static inline void CondorFollowTarget(CondorUnit* unit) {
    s32 target = unit->unk40;

    if (target != -1) {
        if (unit->unk02 == 3 || unit->unk02 == 5) {
            if (D_800BE8C0[target].flags != 0) {
                ((DVECTOR*)D_8012C3AC)->vx = D_800BE8C0[target].unk48;
                ((DVECTOR*)D_8012C3AC)->vy = D_800BE8C0[target].unk4A;
                func_800AD32C(unit);
            } else {
                unit->flags = 1;
                unit->unk02 = 0;
                unit->unk04 = 0;
                unit->unk26 = 0;
                unit->unk28 = 0;
                unit->unk2D = 0;
                unit->unk2E = 0;
                unit->unk3E = 0;
                unit->unk41 = 0xFF;
                unit->unk40 = 0xFF;
            }
        }
    }
}

void func_800B5BDC(CondorUnit* unit) {
    s16 changed;

    changed = 0;
    switch (unit->unk02) {
    case 0:
        if (unit->state != 0) {
            changed++;
            unit->state = 0;
            unit->unk04 = 0;
            unit->unk41 = 0xFF;
            unit->unk5A = 0;
            unit->unk58 = 0;
            unit->unk28 = 0;
            unit->unk26 = 0;
        }
        break;
    case 1:
        if (unit->state != 1) {
            changed++;
            unit->state = 1;
            unit->unk04 |= 1;
        }
        break;
    case 3:
        if (unit->state != 1) {
            changed++;
            unit->state = 1;
            unit->unk04 |= 1;
        }
        CondorFollowTarget(unit);
        break;
    case 4:
        if (unit->state != 6) {
            changed++;
            unit->state = 6;
            unit->unk04 |= 4;
        }
        break;
    case 5:
        if (unit->state != 1) {
            changed++;
            unit->state = 1;
            unit->unk04 |= 1;
        }
        CondorFollowTarget(unit);
        break;
    }
    if (changed) {
        func_800AC498(unit);
    }
}

void func_800B5E38(CondorUnit* unit) {
    s32 index;
    s32 kind;
    s16 active;

    func_800B5BDC(unit);
    index = unit - D_800BE8C0;

    if (unit->unk26 | unit->unk28) {
        func_800B46D4(unit);
    }

    kind = unit->unk13;
    active = 0;
    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        active = 1;
        break;
    }
    if (active) {
        func_800B47C8(unit, index);
    }
}

// Takes a free slot with func_800B0604(unit, 0x18) and gives the unit in it
// the direction from `unit` to unit number `index` (the slope code of
// func_800A73AC). It returns 1 when a slot was free.
s16 func_800B5EF4(CondorUnit* unit, s32 index) {
    CondorUnit* other;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s16 slot;

    slot = func_800B0604(unit, 0x18);
    if (slot != -1) {
        other = &D_800BE8C0[index];
        unit->unk2E = slot;
        x0 = unit->unk48;
        y0 = unit->unk4A;
        x1 = other->unk48;
        y1 = other->unk4A;
        D_8012C560 = 0;
        D_8012C55C = 0;
        D_8012C568 = 0;
        D_8012C564 = 0;
        D_8012C554 = x1 - x0;
        if (D_8012C554 < 0) {
            D_8012C564 = 1;
            D_8012C554 = -D_8012C554;
        }
        D_8012C558 = y1 - y0;
        if (D_8012C558 < 0) {
            D_8012C568 = 1;
            D_8012C558 = -D_8012C558;
        }
        if (D_8012C554 >= D_8012C558) {
            D_8012C544 = 0x100;
            if ((D_8012C558 << 8) == 0) {
                D_8012C548 = 1;
            } else {
                D_8012C548 = (D_8012C558 << 8) / D_8012C554;
            }
            if (D_8012C548 == 0) {
                D_8012C548 = 1;
            }
        } else {
            D_8012C548 = 0x100;
            if ((D_8012C554 << 8) == 0) {
                D_8012C544 = 1;
            } else {
                D_8012C544 = (D_8012C554 << 8) / D_8012C558;
            }
            if (D_8012C544 == 0) {
                D_8012C544 = 1;
            }
        }
        if (D_8012C564 != 0) {
            D_8012C544 = -D_8012C544;
        }
        if (D_8012C568 != 0) {
            D_8012C548 = -D_8012C548;
        }
        unit->unk58 = D_8012C544;
        unit->unk5A = D_8012C548;
        unit->unk34 = func_800A7584((s16*)&unit->unk58);
        D_800BE8C0[slot].unk58 = D_8012C544;
        D_800BE8C0[slot].unk5A = D_8012C548;
        D_800BE8C0[slot].unk60 = 0x400;
        D_800BE8C0[slot].unk62 = unit->unk34;
        unit->unk5A = 0;
        unit->unk58 = 0;
        unit->unk28 = 0;
        unit->unk26 = 0;
        return 1;
    }
    return 0;
}

// Takes pose 2 and restarts the timer at 0x3E from its first setting.
static inline void CondorStartStrike(CondorUnit* unit) {
    unit->state = 2;
    unit->unk04 |= 0x80;
    unit->unk3E = unit->unk3C;
    func_800AC498(unit);
}

s16 func_800B61F4(CondorUnit* unit) {
    CondorUnit probe;
    s16 i;

    probe.unk48 = unit->unk48;
    probe.unk4A = unit->unk4A;
    probe.unk4C = unit->unk4C;
    probe.width = probe.height = unit->unk14;
    if (unit - D_800BE8C0 < 20) {
        func_800A224C(&probe, 20, 40);
    } else {
        func_800A224C(&probe, 0, 20);
    }
    if (D_8012B85C != 0) {
        for (i = 0; i < D_8012B85C; i++) {
            if (D_8012B75C[i].unit == &D_800BE8C0[unit->unk40]) {
                if (func_800B5EF4(unit, unit->unk40) == 1) {
                    CondorStartStrike(unit);
                    return 1;
                }
            }
        }
    }
    unit->unk3E = unit->unk3D;
    return 0;
}

s16 func_800B636C(CondorUnit* unit) {
    CondorUnit probe;
    CondorUnit* other;
    s16 i;

    probe.unk48 = unit->unk48;
    probe.unk4A = unit->unk4A;
    probe.unk4C = unit->unk4C;
    probe.width = probe.height = unit->unk14;
    if (unit - D_800BE8C0 < 20) {
        func_800A224C(&probe, 20, 40);
    } else {
        func_800A224C(&probe, 0, 20);
    }
    if (D_8012B85C != 0) {
        for (i = 0; i < D_8012B85C; i++) {
            other = D_8012B75C[i].unit;
            if (func_800B5EF4(unit, other - D_800BE8C0) == 1) {
                CondorStartStrike(unit);
                return 1;
            }
        }
    }
    unit->unk3E = unit->unk3D;
    return 0;
}

s16 func_800B64EC(CondorUnit* unit) {
    s16 result;

    result = 0;
    if (unit->unk04 & 0x80) {
        if (unit->unk3E != 0) {
            unit->unk3E--;
        } else {
            unit->unk04 &= 0x7F;
            func_800B37B8(unit);
        }
        result++;
    } else if (unit->unk40 != 0xFF) {
        if (unit->unk3E != 0) {
            unit->unk3E--;
        } else if (func_800B61F4(unit) != 0) {
            result = 1;
        } else {
            unit->unk26 = D_800BE8C0[unit->unk40].unk48;
            unit->unk28 = D_800BE8C0[unit->unk40].unk4A;
            func_800B37B8(unit);
        }
    } else if (unit->unk3E != 0) {
        unit->unk3E--;
    } else if ((unit - D_800BE8C0 >= 20) || (unit->unk02 == 0)) {
        if (func_800B636C(unit) == 1) {
            result = 1;
        }
    }
    return result;
}

void func_800B6688(CondorUnit* unit) {
    s32 index;
    s32 kind;
    s16 active;

    if (func_800B64EC(unit)) {
        return;
    }

    func_800B5BDC(unit);
    index = unit - D_800BE8C0;

    if (unit->unk26 | unit->unk28) {
        func_800B46D4(unit);
    }

    kind = unit->unk13;
    active = 0;
    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        active = 1;
        break;
    }
    if (active) {
        func_800B47C8(unit, index);
    }
}

void func_800B6758(CondorUnit* unit) {
    CondorUnit* other;
    s16 hits;
    s16 i;

    if (unit->unk04 & 4) {
        if (D_800BE8C0[unit->unk40].flags == 0) {
            unit->unk04 = 0;
            unit->unk5A = 0;
            unit->unk58 = 0;
            unit->unk28 = 0;
            unit->unk26 = 0;
            D_8012B85C = 0;
        }
        func_800A2068(unit, 0, 0x13);
        hits = 0;
        if (D_8012B85C != 0) {
            for (i = 0; i < D_8012B85C; i++) {
                other = D_8012B75C[i].unit;
                if (other == &D_800BE8C0[unit->unk40]) {
                    unit->unk02 = 4;
                    unit->unk5A = 0;
                    unit->unk58 = 0;
                    unit->unk28 = 0;
                    unit->unk26 = 0;
                    unit->unk04 &= 0xFE;
                    if (other->unk10 < other->unk11) {
                        other->flags |= 0x40;
                        unit->unk18 = unit->unk3C * unit->unk1A;
                        hits++;
                    } else {
                        unit->unk04 = 0;
                    }
                }
            }
        }
        if (hits == 0) {
            if (!(unit->unk04 & 1)) {
                unit->unk04 = 0;
                unit->unk02 = 0;
                func_800AC498(unit);
            }
        }
    }
}

void func_800B6900(CondorUnit* unit) {
    s32 index;
    s32 kind;
    s16 active;

    func_800B6758(unit);
    func_800B5BDC(unit);
    index = unit - D_800BE8C0;

    if (unit->unk26 | unit->unk28) {
        func_800B46D4(unit);
    }

    kind = unit->unk13;
    active = 0;
    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        active = 1;
        break;
    }
    if (active) {
        func_800B47C8(unit, index);
    }
}

void func_800B69C4(CondorUnit* unit) {
    s32 index;
    s32 kind;
    s16 active;
    s16 other;

    if (unit->unk02 == 0xA) {
        if (unit->state != 6) {
            unit->state = 6;
            func_800AC498(unit);
            return;
        }
        if (unit->unk2C == 0xFF) {
            unit->state = 0;
            func_800AC498(unit);
            unit->unk02 = 0;
            other = func_800B0604(unit, 0xB);
            if (other != -1) {
                unit->unk24 = 0x80;
                D_800BE8C0[other].unk60 = 0x180;
                D_800BE8C0[other].unk41 = unit - D_800BE8C0;
            }
        }
    } else {
        func_800B5BDC(unit);
        index = unit - D_800BE8C0;

        if (unit->unk26 | unit->unk28) {
            func_800B46D4(unit);
        }

        kind = unit->unk13;
        active = 0;
        switch (kind) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
            active = 1;
            break;
        }
        if (active) {
            func_800B47C8(unit, index);
        }
    }
}

extern s16 D_8012C418;
extern s32 D_8018800C;
void func_800B2520(s32 x, s32 y, s32 arg2);
void func_800B70C8(void);
s32 func_800A9B20(u8* first, u8* second);
void func_800B6CF8(s16 result);
void func_800B7AEC(void);

void func_800B6B58(void) {
    SaveWork* save;
    s32 running;
    s32 offset;
#ifdef PLATFORM_PSYZ
    // Nothing in the overlay sets D_800BE8BC or D_8012C75C, which lie past the
    // end of the file: the PS1 reads the words that the overlay loaded before
    // it left there (after a field, at D_800BE8BC field code). The code writes
    // a spawn record and a matrix through them and reads them back, so
    // natively, where that memory is zero, they point at objects of their own.
    static CondorSpawn spawn;
    static MATRIX matrix;

    D_800BE8BC = &spawn;
    D_8012C75C = &matrix;
#endif

    save = &Savemap;
    D_8012C448 = 10;
    D_8012C404 = 1;
    D_8012C40C = Savemap.memory_bank_1[169];
    if (D_8012C40C >= 7) {
        D_8012C40C = 0;
    }
    D_8012C408 = 0;
    D_8012C418 = Savemap.memory_bank_1[179];
    D_8012C538 = Savemap.gil;
    func_800B2520(0xA0, 0x78, 1);
    func_800B2804();
    func_800B70C8();
    offset = D_8018800C;
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    g_AkaoCmd.opcode = 0x10;
    g_AkaoCmd.params[0] = offset + 0x80188000;
    AkaoExec();
    running = 1;
    do {
        func_800B6CF8(func_800A9B20(D_8012C67C, D_8012C69C));
        if (D_8012C408 >= 4) {
            running = 0;
        }
    } while (running);
    DrawSync(0);
    SetDispMask(0);
    save->memory_bank_1[170] = D_8012C508;
    save->memory_bank_1[175] = D_8012C50C;
    save->memory_bank_1[171] = D_8012C510 - D_8012C50C;
    save->memory_bank_1[172] = D_8012C408 == 4;
    save->gil = D_8012C538;
}

// Points the sound driver at a song: the first word of the data is the offset
// of the song, rounded up to a word.
static inline void CondorLoadSong(u8* data) {
    s32 offset = *(s32*)data;

    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    g_AkaoCmd.opcode = 0x10;
    g_AkaoCmd.params[0] = (u_long)(offset + data);
}

// Acts on what a frame returned. 0 runs func_800B7AEC. 1, 2 and 3 stop the
// sound (opcode 0xF0), run func_800B70C8 and start other sound data: 1 waits
// for the pad to be free first, 2 flips D_8012C404 between 0 and 1, 3 writes
// the live units to the list at D_800BE814.
void func_800B6CF8(s16 result) {
    CondorSavedUnit* saved;
    u8* data;
    CondorUnit* unit;
    s16 i;

    switch (result) {
    case 0:
        func_800B7AEC();
        break;
    case 1:
        DrawSync(0);
        g_AkaoCmd.opcode = 0xF0;
        AkaoExec();
        SetDispMask(0);
        while (InputReadPadsRaw() != 0) {
            VSync(0);
        }
        func_800B70C8();
        if (D_8012C404 == 1) {
            u8* data = (u8*)0x80188000;
            s32 offset = *(s32*)data;

            if (offset & 3) {
                offset &= ~3;
                offset += 4;
            }
            g_AkaoCmd.opcode = 0x10;
            g_AkaoCmd.params[0] = (u_long)(offset + data);
        } else {
            s32 offset = D_8018800C;

            if (offset & 3) {
                offset &= ~3;
                offset += 4;
            }
            g_AkaoCmd.opcode = 0x10;
            g_AkaoCmd.params[0] = offset + 0x80188000;
        }
        AkaoExec();
        break;
    case 2:
        DrawSync(0);
        g_AkaoCmd.opcode = 0xF0;
        AkaoExec();
        SetDispMask(0);
        if (D_8012C404 == 1) {
            D_8012C404 = 0;
        } else {
            D_8012C404 = 1;
        }
        func_800B70C8();
        if (D_8012C404 == 1) {
            s32 offset = D_8018800C;

            if (offset & 3) {
                offset &= ~3;
                offset += 4;
            }
            g_AkaoCmd.opcode = 0x10;
            g_AkaoCmd.params[0] = offset + 0x80188000;
        } else {
            u8* data = (u8*)0x80188000;
            s32 offset = *(s32*)data;

            if (offset & 3) {
                offset &= ~3;
                offset += 4;
            }
            g_AkaoCmd.opcode = 0x10;
            g_AkaoCmd.params[0] = (u_long)(offset + data);
        }
        AkaoExec();
        D_8012AF58 = 0xC;
        break;
    case 3:
        DrawSync(0);
        g_AkaoCmd.opcode = 0xF0;
        AkaoExec();
        SetDispMask(0);
        unit = D_800BE8C0;
        saved = D_800BE814;
        for (i = 0; i < 20; i++, unit++) {
            if (unit->flags != 0) {
                saved->x = unit->unk48;
                saved->y = 0x400 - unit->unk4A;
                saved->kind = unit->unk06;
                saved->unk6 = unit->unk34;
                saved++;
            }
        }
        saved->x = -1;
        data = (u8*)0x80188000;
        CondorLoadSong(data);
        AkaoExec();
        func_800B70C8();
        CondorLoadSong(data);
        AkaoExec();
        break;
    default:
        DrawSync(0);
        g_AkaoCmd.opcode = 0xF0;
        AkaoExec();
        break;
    }
    DrawSync(0);
}

extern u16 D_8012C5BC;
extern s32 D_8012C400;
extern s32 D_8012C3CC;
extern s32 D_8012C3E4;
extern s32 D_8012C3F8;
extern s32 D_8012C514;
extern u16 D_8012C454;
extern SVECTOR D_8012C6E4;
extern VECTOR D_8012C6FC;
extern s16 D_8012C710;
extern s32 D_8012C394;
extern s16 D_8012C4B4;
extern s32 D_8012C3DC;
extern s16 D_8012C70C;
extern s16 D_8012C4E8;
extern s32 D_8012C714[3];
extern s32 D_8012C3D8;
extern s16 D_8012C4EC;

void func_800B18E0(CondorDrawBuffer* buffer, u16 tpage, u16 clut, s16 index);

void func_800B70C8(void) {
    s16 i;
    s32 scale;
    u16 tpage;
    u16 clut;

    if (D_8012C408 == 3) {
        D_8012C404 = 2;
    }
    i = 0;
    D_8012C5E0 = 0;
    D_8012C3E4 = 0;
    D_8012C3CC = 0;
    D_8012C5BC = 0;
    D_8012C5B8 = 0;
    D_8012C5B4 = 0;
    D_8012C5B0 = 0;
    D_8012C408 = 0;
    D_8012C414 = 0;
    D_8012C3F8 = 0;
    D_8012C514 = 0;
    D_8012C5C4 = 0;
    D_8012C5D4 = 2;
    D_8012C490 = 0;
    D_8012C464 = 0;
    D_8012C364 = 0;
    D_8012C484 = 0;
    D_8012C480 = 0;
    D_8012C47C = 0;
    D_8012C488 = 0;
    D_8012C5DC = 0;
    D_8012AF54 = 0;
    D_8012AF58 = -1;
    D_8012C454 = 0;
    D_8012C510 = 0;
    D_8012C50C = 0;
    D_8012C508 = 0;
    D_80129F38 = 0;
    D_8012C498 = 0;
    D_8012C52C = 0;
    D_8012C6DC.vx = 0;
    D_8012C6DC.vy = 0;
    D_8012C6DC.vz = 0;
    D_8012C6E4.vx = 0;
    scale = *(s32*)&D_8012C388 / (u16)D_8012C448;
    D_8012C6E4.vy = 0;
    D_8012C6E4.vz = 0;
    D_8012C6EC[0] = 0;
    D_8012C6EC[1] = 0;
    D_8012C6EC[2] = 0;
    D_8012C6FC.vx = 0;
    D_8012C6FC.vy = 0;
    D_8012C6FC.vz = 256;
    D_8012C70C = 256;
    D_8012C70E = 0;
    D_8012C710 = 0;
    D_8012C5D0 = 0;
    D_8012C5CC = 0;
    D_8012C394 = 0;
    D_8012C42C = 0;
    D_8012C4B4 = -1;
    *(s16*)&D_8012C420 = -1;
    D_8012C41C = -1;
    D_8012C428 = 0;
    D_8012C400 = 0;
    D_8012C524 = 256;
    D_8012C528 = 0;
    D_8012C3FC = 0;
    D_8012C3DC = 0;
    D_8012C4E8 = 10;
    D_8012C3E8 = 1;
    D_8012C4B8 = 0x60;
    D_8012C3EC = 4;
    D_8012C714[0] = scale;
    D_8012C714[1] = scale;
    D_8012C714[2] = scale;
    D_8012C3D8 = 0;
    D_8012C5C0 = 0;
    D_8012C4EC = 0;
    D_8012C4C8 = 0;
    for (; i < 32; i++) {
        D_8012BA68[i] = 1;
    }
    SetDefDrawEnv(&D_8011CBBC[0].draw, 0, 0, 320, 480);
    D_8011CBBC[0].draw.isbg = 1;
    D_8011CBBC[0].draw.r0 = 0;
    D_8011CBBC[0].draw.g0 = 0;
    D_8011CBBC[0].draw.b0 = 0;
    PutDrawEnv(&D_8011CBBC[0].draw);
    DrawSync(0);
    SetDefDrawEnv(&D_8011CBBC[1].draw, 0, 0, 320, 480);
    D_8011CBBC[1].draw.isbg = 1;
    D_8011CBBC[1].draw.r0 = 0;
    D_8011CBBC[1].draw.g0 = 0;
    D_8011CBBC[1].draw.b0 = 0;
    PutDrawEnv(&D_8011CBBC[1].draw);
    DrawSync(0);
    D_8011CBBC[0].draw.isbg = 0;
    D_8011CBBC[1].draw.isbg = 0;
    SetDefDrawEnv(&D_8011CBBC[0].draw, 0, 8, 320, 220);
    SetDefDispEnv(&D_8011CBBC[0].disp, 0, 240, 320, 240);
    SetDefDrawEnv(&D_8011CBBC[1].draw, 0, 248, 320, 220);
    SetDefDispEnv(&D_8011CBBC[1].disp, 0, 0, 320, 240);
    D_8011CBBC[0].disp.screen.x = 0;
    D_8011CBBC[0].disp.screen.y = 8;
    D_8011CBBC[0].disp.screen.w = 256;
    D_8011CBBC[0].disp.screen.h = 216;
    D_8011CBBC[1].disp.screen.x = 0;
    D_8011CBBC[1].disp.screen.y = 8;
    D_8011CBBC[1].disp.screen.w = 256;
    D_8011CBBC[1].disp.screen.h = 216;
    tpage = GetTPage(0, 0, 0x3C0, 0);
    clut = GetClut(0x3C0, 0xF0);
    D_80129F34 = &D_8011CBBC[1];
    func_800B18E0(&D_8011CBBC[0], tpage, clut, 0);
    func_800B18E0(&D_8011CBBC[1], tpage, clut, 1);
    func_800ACAA4();
    func_800BDA24();
    func_800B1620();
    if (D_80129F34 == &D_8011CBBC[0]) {
        D_80129F34 = &D_8011CBBC[1];
        D_8012C3F0 = 1;
    } else {
        D_80129F34 = &D_8011CBBC[0];
        D_8012C3F0 = 0;
    }
    ClearOTagR(&D_80129F34->unk0070, 4096);
    SetDispMask(1);
    if (D_8012C404 == 1) {
        D_8012AF58 = 12;
    } else {
        D_8012AF58 = 1;
    }
}

void func_800B7630(void) {}

void func_800B7638(void) {
    g_AkaoCmd.opcode = 40;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = 41;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = 42;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = 43;
    g_AkaoCmd.params[0] = 64;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    D_8012C41C = -1;
    D_8012C42C = 1;
    D_8012C5D0 = 0;
    D_8012C4B8 = -0x20;
    if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 > 0x50) {
        D_8012C488 = 1;
    } else {
        D_8012C488 = 3;
    }
    D_8012C47C = 2;
    D_8012C484 = 1;
    D_8012C480 = 1;
}

void func_800B779C(void) {
    func_800B7638();
    D_8012AF58 = 7;
    if (D_8012C40C == 6) {
        u8* data = (u8*)0x80188000;
        s32 offset = D_80188008;

        if (offset & 3) {
            offset &= ~3;
            offset += 4;
        }
        g_AkaoCmd.opcode = 0x10;
        g_AkaoCmd.params[0] = (u_long)(offset + data);
    } else {
        s32 offset = D_80188010;

        if (offset & 3) {
            offset &= ~3;
            offset += 4;
        }
        g_AkaoCmd.opcode = 0x10;
        g_AkaoCmd.params[0] = offset + 0x80188000;
    }
    AkaoExec();
    D_8012C3EC = 0xB;
}

extern s32 D_8012C3D0;
extern s32 D_8012C3D4;
void func_800A4DFC(void);
void func_800BE77C(void);

// The end of a frame: it uploads the changed digit and icon images, waits for
// the vertical blank, shows the buffer that was drawn and swaps the two.
void func_800B7874(void) {
    s16 icon;

    if (D_8012AF54 != 0) {
        D_8012AF3C.x = 0x3C0;
        D_8012AF3C.y = 0xB0;
        D_8012AF3C.w = 0x40;
        D_8012AF54 = 0;
        D_8012AF3C.h = 8;
        LoadImage(&D_8012AF3C, (u_long*)D_8012AF5C);
    }
    icon = D_8012AF58;
    if (icon != -1) {
        D_8012AF3C.x = 0x3C0;
        D_8012AF3C.y = 0xE0;
        D_8012AF3C.w = 0x40;
        D_8012AF3C.h = 0x10;
        if (icon < 0x10) {
            LoadImage(&D_8012AF3C, (u_long*)((icon << 11) + 0x80190040));
        } else {
            LoadImage(&D_8012AF3C, (u_long*)(((icon & 0xF) << 11) | 0x801A0040));
        }
        D_8012AF58 = -1;
    }
    D_8012C3D0 = VSync(1);
    DrawSync(0);
    D_8012C3D4 = VSync(0);
    PutDrawEnv(D_8012C3CC & 1 ? &D_8011CBBC[0].draw : &D_8011CBBC[1].draw);
    PutDispEnv(D_8012C3CC & 1 ? &D_8011CBBC[0].disp : &D_8011CBBC[1].disp);
    if (D_8012C400 == 2 || D_8012C3EC == 0xE) {
        ClearImage(D_8012C3CC & 1 ? &D_8011CBBC[0].draw.clip : &D_8011CBBC[1].draw.clip, 0, 0, 0x30);
    }
    DrawOTag(&D_80129F34->ot[1]);
    D_8012C3CC++;
    D_8012C5BC++;
    if (D_8012C400 != 0) {
        func_800BE77C();
    }
    if (D_80129F34 == &D_8011CBBC[0]) {
        D_80129F34 = &D_8011CBBC[1];
        D_8012C3F0 = 1;
    } else {
        D_80129F34 = &D_8011CBBC[0];
        D_8012C3F0 = 0;
    }
    ClearOTagR(&D_80129F34->unk0070, 0x1000);
    func_800A4DFC();
}

void func_800B7AEC(void) {
    CondorUnit* unit;
    s32 i;
    s32 offset;

    func_800B7874();
    switch (D_8012C3EC) {
    case 2:
    case 3:
    case 7:
    case 8:
    case 16:
        break;
    default:
        if ((D_8012C42C | D_8012C3EC) == 0 && D_8012C3E8 < 2) {
            D_8012C5B8++;
            if (D_8012C5B8 >= 0xE10) {
                D_8012C5B8 = 0;
                D_8012C5B4++;
            }
            func_800ACDB0();
            if (D_8012C464 != 0) {
                D_8012C464 = 0;
                if (D_8012C3EC == 0 && D_8012C5CC == 0) {
                    if (D_8012C508 < 21) {
                        CondorSound(0, 2);
                        if (func_800AD73C() == 1) {
                            D_8012C47C = 1;
                            D_8012C484 = 1;
                            D_8012C480 = 1;
                            D_8012C42C = 0;
                        }
                    } else {
                        CondorSound(3, 4);
                    }
                }
            }
        }
        if (D_8012C3EC != 9 && D_8012C5CC == 0) {
            if (D_8012C404 != 1) {
                func_800B2ED0();
                func_800B00F4();
            } else {
                for (unit = D_800BE8C0, i = 0; i < 40; unit++, i++) {
                    if (unit->flags != 0) {
                        func_800B3644(unit);
                    }
                }
            }
        }
        break;
    }
    if (D_8012C3EC == 0) {
        if (D_8012C5CC == 0 && D_8012C404 != 1) {
            if (D_8012C50C == 0 && D_8012C414 == 0) {
                D_8012C414 = 1;
            }
            if (D_8012C508 == 0 && D_8012C414 == 0 && (u32)D_8012C538 < 400) {
                D_8012C414 = 2;
            }
        }
        if (D_8012C3EC == 0 && D_8012C5CC == 0) {
            if (D_8012C414 == 1) {
                u8* data;

                func_800B7638();
                data = (u8*)0x80188000;
                D_8012AF58 = 2;
                offset = D_80188004;
                if (offset & 3) {
                    offset &= ~3;
                    offset += 4;
                }
                g_AkaoCmd.opcode = 0x10;
                g_AkaoCmd.params[0] = (u_long)(offset + data);
                AkaoExec();
                D_8012C3EC = 12;
            }
            if (D_8012C414 == 2) {
                func_800B779C();
            }
        }
    }
    func_800B9668();
}

static inline void CondorDrawSpriteRun(u16 run, u16 x, s16 y) {
    CondorSpriteRun* entry;
    SPRT_16* sprite;
    OT_TYPE* ot;
    u16* origin;
    s32 row;
    s32 col;

    ot = &D_80129F34->unk0070;
    entry = &D_8010BB94[run];
    if (x != 0xFFFF) {
        entry->x = x;
        entry->y = y;
    }
    origin = entry->origin;
    if (origin != NULL) {
        entry->x += origin[0];
        entry->y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            sprite->x0 = entry->x + col - D_8012C434;
            sprite->y0 = entry->y + row - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
}

static inline void CondorSetSpriteRunPalette(u16 run, u16 row) {
    CondorSpriteRun* entry;
    SPRT_16* front;
    SPRT_16* back;
    s32 count;
    s32 i;
    u16 clut;

    entry = &D_8010BB94[run];
    count = entry->columns * entry->rows;
    front = &D_8011CBBC[0].sprites[entry->first];
    back = &D_8011CBBC[1].sprites[entry->first];
    clut = GetClut(0x380, row + 0xF0);
    for (i = 0; i < count; i++) {
        back->clut = clut;
        front->clut = clut;
        front++;
        back++;
    }
}

void func_800B7EC0(s16 x, s16 y) {
    u16 bits;

    bits = 0xFFFF - D_800BE8C0[D_8012C41C].unk04;
    CondorDrawSpriteRun(2, x, y + 2);
    CondorDrawSpriteRun(3, x + 10, y + 21);
    CondorSetSpriteRunPalette(22, bits & 1);
    CondorDrawSpriteRun(22, x, y + 32);
    bits >>= 1;
    CondorSetSpriteRunPalette(23, bits & 1);
    CondorDrawSpriteRun(23, x + 16, y + 32);
    CondorSetSpriteRunPalette(24, (bits >> 1) & 1);
    CondorDrawSpriteRun(24, x + 32, y + 32);
    CondorSetSpriteRunPalette(4, D_8012C51C + 2);
    CondorDrawSpriteRun(4, x, y);
}

static inline void CondorSetSpriteRunUV(u16 run, s8 u, s16 v) {
    CondorSpriteRun* entry;
    SPRT_16* front;
    SPRT_16* back;
    s32 row;
    s32 col;

    entry = &D_8010BB94[run];
    front = &D_8011CBBC[0].sprites[entry->first];
    back = &D_8011CBBC[1].sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            back->u0 = col + u;
            front->u0 = col + u;
            back->v0 = v + row;
            front->v0 = v + row;
            front++;
            back++;
        }
    }
}

s32 func_800B8954(void) {
    if (D_8012C56C == 0) {
        func_800B7EC0(-40, 16);
        return 0;
    }
    CondorDrawSpriteRun(6, D_8012C4F0 + 56, D_8012C4F4 + 16);
    func_800B7EC0(-40, 16);
    CondorSetSpriteRunUV(11, -0x40, D_8012C570 * 16);
    CondorDrawSpriteRun(11, 64, 16);
    CondorSetSpriteRunPalette(14, D_8012C51C + 2);
    CondorDrawSpriteRun(14, 56, 16);
    if (D_8012C56C == 1) {
        return 0;
    }
    CondorSetSpriteRunUV(12, -0x40, D_8012C574 * 16);
    CondorDrawSpriteRun(12, 64, 32);
    CondorSetSpriteRunPalette(15, D_8012C51C + 2);
    CondorDrawSpriteRun(15, 56, 32);
    if (D_8012C56C == 2) {
        return 0;
    }
    CondorSetSpriteRunUV(13, -0x40, D_8012C578 * 16);
    CondorDrawSpriteRun(13, 64, 48);
    CondorSetSpriteRunPalette(16, D_8012C51C + 2);
    CondorDrawSpriteRun(16, 56, 48);
    return 0;
}

// Draws the frame's cursor, panels, map and marks, with their draw offsets.
static inline void CondorDrawSpriteRunWide(u16 run, u16 x, u16 y) {
    CondorSpriteRun* entry;
    SPRT_16* sprite;
    OT_TYPE* ot;
    u16* origin;
    s32 row;
    s32 col;

    ot = &D_80129F34->unk0070;
    entry = &D_8010BB94[run];
    if (x != 0xFFFF) {
        entry->x = x;
        entry->y = y;
    }
    origin = entry->origin;
    if (origin != NULL) {
        entry->x += origin[0];
        entry->y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            sprite->x0 = entry->x + col - D_8012C434;
            sprite->y0 = entry->y + row - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
}

extern u16 D_8012C5C8;
void func_800BAF80(s32 y);
void func_800BA804(s16 value);
void func_800BB4EC(void);
s32 func_800A46E4(OT_TYPE* ot);

static inline void CondorMapDrawOffset(s32 slot, s32 otOffset, u16 x, u16 y) {
    s16 offsetX = -(D_8012C440 + x);
    CondorDrawBuffer* draw = D_80129F34;
    CondorDrawOffset* offset = &draw->offsets[slot];
#ifdef PLATFORM_PSYZ
    OT_TYPE* ot = &(&draw->unk0070)[(otOffset - 0x70) / 4]; // otOffset is a PS1 byte offset
#else
    u_long* ot = (u_long*)((u8*)&draw->unk0070 + otOffset - 0x70);
#endif
    offset->position[0] = offsetX;
    offset->position[1] = y - D_8012C444 + D_8012C5C8;
    SetDrawOffset(&offset->command, offset->position);
    AddPrim(ot, &offset->command);
}

static inline void CondorScreenDrawOffset(s32 slot, s32 otOffset) {
    CondorDrawBuffer* draw = D_80129F34;
    CondorDrawOffset* offset = &draw->offsets[slot];
#ifdef PLATFORM_PSYZ
    OT_TYPE* ot = &(&draw->unk0070)[(otOffset - 0x70) / 4]; // otOffset is a PS1 byte offset
#else
    u_long* ot = (u_long*)((u8*)&draw->unk0070 + otOffset - 0x70);
#endif
    offset->position[0] = 0;
    offset->position[1] = D_8012C5C8;
    SetDrawOffset(&offset->command, offset->position);
    AddPrim(ot, &offset->command);
}

static inline void CondorDrawMapMarks(CondorMark* mark, s16 index, u16 freeMark, u16 effect) {
    CondorDrawBuffer* draw;
    CondorDrawOffset* offset;
    OT_TYPE* ot;
    POLY_FT4* packet;
    CondorScreenDrawOffset(0, 0x406C);
    CondorMapDrawOffset(1, 0x4068, 0xFFA0, 392);
    CondorMapDrawOffset(2, 0x78, 0xFFA0, 392);
    CondorScreenDrawOffset(3, 0x70);
    // From the table (unk0070), not from the buffer start: the native buffer
    // holds the table at another offset. The PS1 code is the same.
    ot = D_8012C540 + &D_80129F34->unk0070;
    ot += (0xF0 - 0x70) / 4;
    draw = D_80129F34;
    offset = &draw->offsets[5];
    offset->position[0] = 0;
    offset->position[1] = D_8012C5C8 - 8;
    SetDrawOffset(&offset->command, offset->position);
    AddPrim(ot, &offset->command);
    packet = D_80129F34->marks;
    do {
        if (mark->unk8 != freeMark) {
            if (mark->unkC == effect) {
                func_800AF98C(packet, mark);
            } else {
                func_800AF5A8(packet, mark);
            }
        }
        mark++;
        index++;
        packet++;
    } while (index < 8);
}

void func_800B9668(void) {
    D_800C0828[2].unk50 = 0x400;
    D_800C0828[2].unk48 = 0x400;
    D_800C0828[2].unk60 = 0;
    D_800C0828[2].unk62 = 0;
    D_800C0828[2].unk64 = 0;
    D_800C0828[1].unk50 = 0x400;
    D_800C0828[1].unk48 = 0x400;
    D_800C0828[1].unk60 = 0;
    D_800C0828[1].unk62 = 0;
    D_800C0828[1].unk64 = 0;
    D_800C0828[0].unk50 = 0x400;
    D_800C0828[0].unk48 = 0x400;
    D_800C0828[0].unk60 = 0;
    D_800C0828[0].unk62 = 0;
    D_800C0828[0].unk64 = 0;
    if (D_8012C3F0 != 0) {
        D_8012C5C8 = 8;
    } else {
        D_8012C5C8 = 248;
    }
    D_8012C3BC[0] = ((u16*)D_8012C3A4)[0];
    D_8012C3BC[1] = ((u16*)D_8012C3A4)[1];
    if ((s16)D_8012C3BC[0] - D_8012C434 < 40) {
        D_8012C3BC[0] = D_8012C434 + 40;
    }
    if ((s16)D_8012C3BC[0] - D_8012C434 > 200) {
        D_8012C3BC[0] = D_8012C434 + 200;
    }
    if ((s16)((u16*)D_8012C3A4)[1] - D_8012C438 >= 160) {
        D_8012C3BC[1] = ((u16*)D_8012C3A4)[1] - 112;
    }
    D_8012C3BC[0] = D_8012C434 + 198;
    D_8012C3BC[1] = D_8012C438 - 14;
    if (D_8012C514 >= 16) {
        D_8012C514 = -1;
    }
    D_8012C514++;
    if (D_8012C5C4) {
        D_8012C5C4--;
        CondorDrawSpriteRunWide(10, 0xFFFF, 0);
    }
    switch (D_8012C3EC) {
    case 11:
        if (D_8012C4B8 == 64) {
            func_800BAF80(79);
        }
    case 12:
        func_800BA804(D_8012C4B8);
        break;
    case 4:
        if (D_8012C404 != 1) {
            func_800BA804(D_8012C4B8);
        }
        break;
    }
    if (D_8012C3EC == 9) {
        if (D_8012C5BC & 0x20) {
            D_8010BB94[44].x = D_8012C434 + 136;
            D_8010BB94[44].y = D_8012C438 + 104;
            CondorDrawSpriteRunWide(44, 0xFFFF, 0);
        }
        // Both branches end with this call. jump2 merges the two copies,
        // and the state-9 AddPrim tail becomes the shared one.
        func_800BB4EC();
    } else {
        CondorSetSpriteRunUV(1, 32, 48);
        switch (D_8012C3E8) {
        case 0:
            break;
        case 1:
            if (D_8012C414 == 0 && D_8012C3EC != 10 && D_8012C3EC != 14) {
                if (D_8012C41C != -1) {
                    if (!D_800BE8C0[D_8012C41C].flags || D_800BE8C0[D_8012C41C].unk05) {
                        D_8012C41C = -1;
                    } else if (D_8012C5CC == 0) {
                        if (D_8012C41C < 20) {
                            *(s32*)&D_8012C51C = 0;
                        } else {
                            *(s32*)&D_8012C51C = 1;
                        }
                        func_800B7EC0(-40, 16);
                        func_800B0D50();
                    }
                } else if (D_8012C3EC != 5 && D_8012C3EC != 6) {
                    if (*(u16*)&D_8012C5C0 == 0) {
                        D_8010BB94[5].origin = (u16*)D_8012C3A4;
                        CondorDrawSpriteRunWide(5, -4, -32);
                    }
                    CondorDrawSpriteRunWide(1, -4, -32);
                } else {
                    func_800B0D50();
                }
            }
            break;
        case 2:
            if (D_8012C414 == 0) {
                if (D_8012C41C >= 20) {
                    *(s32*)&D_8012C51C = 1;
                } else {
                    *(s32*)&D_8012C51C = 0;
                }
                func_800B0D50();
                func_800B8954();
            }
            break;
        case 3:
            if (D_8012C3EC != 15) {
                if (*(u16*)&D_8012C5C0 == 0) {
                    D_8010BB94[5].origin = (u16*)D_8012C3AC;
                    CondorDrawSpriteRunWide(5, -4, -32);
                }
                CondorSetSpriteRunUV(9, -112, D_8012C57C * 16);
                CondorDrawSpriteRunWide(9, 14, -32);
                CondorDrawSpriteRunWide(46, -4, -32);
            } else if (D_8012C41C != -1) {
                if (D_8012C41C >= 20) {
                    *(s32*)&D_8012C51C = 1;
                } else {
                    *(s32*)&D_8012C51C = 0;
                }
                func_800B7EC0(-40, 16);
                func_800B0D50();
            }
        }
        func_800BB4EC();
    }
    func_800A2640();
    func_800A1A80();
    D_8012C440 = D_8012C434;
    D_8012C444 = D_8012C438;
    switch (D_8012C400) {
    case 0:
    case 1:
        func_800A46E4(&D_80129F34->unk0070);
        break;
    case 3:
        func_800A46E4(&D_80129F34->unk0070);
    case 2:
        func_800A1B94(D_80129F34->ot, D_8012C3F0);
        break;
    }
    CondorMapDrawOffset(4, 0x78, 0xFFA0, 392);
    func_800A0548(&D_80129F34->unk0070, D_8012C3F0);
    D_8012C540 = 0;
    func_800A115C(&D_80129F34->unk0070, D_8012C3F0);
    CondorDrawMapMarks(D_8011CB3C, 0, 255, 7);
}

void func_800BA804(s16 value) {
    u16* position;
    s32 y;

    D_8012C4DC = value;
    position = &D_8010BB94[17].x;
    D_8010BB94[18].columns = 16;
    D_8010BB94[17].columns = 16;
    D_8010BB94[17].rows = 2;
    D_8010BB94[18].rows = 1;
    *position = D_8012C434 + 0x20;
    y = D_8012C438 + (u16)D_8012C4B8;
    D_8010BB94[17].y = y - 8;
    D_8010BB94[18].y = y + 6;
    D_8010BB94[18].x = *position;
    CondorSetSpriteRunUV(17, 0, -0x78);
    CondorSetSpriteRunUV(18, 0, -0x20);
    CondorDrawSpriteRun(18, 0xFFFF, 0);
    CondorDrawSpriteRun(17, 0xFFFF, 0);
}

void func_800BAC4C(s16 run, s32 y) {
    CondorSpriteRun* entry;
    SPRT_16* sprite;
    OT_TYPE* ot;
    u16* origin;
    s32 row;
    s32 col;

    D_8010BB94[run].y = D_8012C438 + y;
    entry = &D_8010BB94[(u16)run];
    ot = &D_80129F34->unk0070;
    origin = entry->origin;
    if (origin != NULL) {
        entry->x += origin[0];
        entry->y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            sprite->x0 = entry->x + col - D_8012C434;
            sprite->y0 = entry->y + row - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
}

void func_800BADD8(s16 run, s32 x, s32 y) {
    CondorSpriteRun* entry;
    SPRT_16* sprite;
    OT_TYPE* ot;
    u16* origin;
    s32 row;
    s32 col;

    D_8010BB94[run].x = D_8012C434 + x;
    D_8010BB94[run].y = D_8012C438 + y;
    entry = &D_8010BB94[(u16)run];
    ot = &D_80129F34->unk0070;
    origin = entry->origin;
    if (origin != NULL) {
        entry->x += origin[0];
        entry->y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            sprite->x0 = entry->x + col - D_8012C434;
            sprite->y0 = entry->y + row - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
}

// Sets the UV of sprite runs 21 and 51 from bit 4 of D_8012C5BC, then draws both
// runs at (136, y) and (152, y). The x field is written through a pointer, and
// each run has its own loop counters.
void func_800BAF80(s32 y) {
    CondorSpriteRun* entry;
    SPRT_16* sprite;
    OT_TYPE* ot;
    u16* origin;
    u16* runX;
    s32 posY;
    s32 posX;
    s32 row;
    s32 column;
    s32 row2;
    s32 column2;

    if ((D_8012C5BC >> 4) & 1) {
        CondorSetSpriteRunUV(21, -16, -88);
    } else {
        CondorSetSpriteRunUV(21, -16, -72);
    }
    if ((D_8012C5BC >> 4) & 1) {
        CondorSetSpriteRunUV(51, -32, -72);
    } else {
        CondorSetSpriteRunUV(51, -32, -88);
    }
    runX = &D_8010BB94[21].x;
    entry = &D_8010BB94[21];
    posX = D_8012C434 + 136;
    posY = y + D_8012C438;
    ot = &D_80129F34->unk0070;
    *runX = posX;
    D_8010BB94[21].y = posY;
    origin = D_8010BB94[21].origin;
    if (origin != NULL) {
        *runX += origin[0];
        D_8010BB94[21].y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (column = 0; column < entry->columns * 16; column += 16) {
            sprite->x0 = entry->x + column - D_8012C434;
            sprite->y0 = entry->y + row - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
    runX = &D_8010BB94[51].x;
    entry = &D_8010BB94[51];
    posX = D_8012C434 + 152;
    posY = y + D_8012C438;
    ot = &D_80129F34->unk0070;
    *runX = posX;
    D_8010BB94[51].y = posY;
    origin = D_8010BB94[51].origin;
    if (origin != NULL) {
        *runX += origin[0];
        D_8010BB94[51].y += origin[1];
    }
    sprite = &D_80129F34->sprites[entry->first];
    for (row2 = 0; row2 < entry->rows * 16; row2 += 16) {
        for (column2 = 0; column2 < entry->columns * 16; column2 += 16) {
            sprite->x0 = entry->x + column2 - D_8012C434;
            sprite->y0 = entry->y + row2 - D_8012C438;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &entry->drawMode);
}

static inline void CondorSetMenuSpriteRunUV(u16 run, s16 u, s16 v) {
    CondorSpriteRun* entry;
    SPRT_16* front;
    SPRT_16* back;
    s32 row;
    s32 col;
    s16 textureU;

    entry = &D_8010BB94[run];
    front = &D_8011CBBC[0].sprites[entry->first];
    back = &D_8011CBBC[1].sprites[entry->first];
    for (row = 0; row < entry->rows * 16; row += 16) {
        for (col = 0; col < entry->columns * 16; col += 16) {
            textureU = col + u;
            back->u0 = textureU;
            front->u0 = textureU;
            back->v0 = v + row;
            front->v0 = v + row;
            front++;
            back++;
        }
    }
}

void func_800BB4EC(void) {
    u8 unused[8]; // The unused local preserves the retail stack frame.
    s16 height;
    s16 next;

    if ((D_8012C404 != 1) && (D_8012C3EC != 14)) {
        if ((D_8012C52C >= 88) && (D_8012C414 == 0) && (D_8012C514 & 8)) {
            if (!(D_8012C514 & 7)) {
                CondorSoundPan(222, 1, 64);
            }
            {
                DVECTOR* position = (DVECTOR*)&D_8010BB94[30].x;
                position->vx = D_8012C434 + 12;
                D_8010BB94[30].y = D_8012C438 + 83;
                CondorDrawSpriteRun(30, 0xFFFF, 0);
            }
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[27].x;
            position->vx = D_8012C434 + 12;
            D_8010BB94[27].y = D_8012C438 + 80;
            CondorDrawSpriteRun(27, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[28].x;
            position->vx = D_8012C434 + 16;
            D_8010BB94[28].y = D_8012C438 + 66;
            CondorDrawSpriteRun(28, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[29].x;
            position->vx = D_8012C434 + 16;
            D_8010BB94[29].y = D_8012C438 + 181;
            CondorDrawSpriteRun(29, 0xFFFF, 0);
        }
        height = D_8012C52C;
        D_8010BB94[31].x = D_8012C434 + 12;
        D_8010BB94[32].x = D_8012C434 + 12;
        D_8010BB94[33].x = D_8012C434 + 12;
        D_8010BB94[34].x = D_8012C434 + 12;
        D_8010BB94[35].x = D_8012C434 + 12;
        D_8010BB94[36].x = D_8012C434 + 12;
        if ((D_8012C52C << 16) >> 16 >= 16) {
            CondorSetMenuSpriteRunUV(31, 16, 32);
            func_800BAC4C(31, 163);
            CondorSetMenuSpriteRunUV(36, 16, 16);
            func_800BAC4C(36, (s16)(179 - height));
        } else {
            if ((D_8012C52C << 16) >> 16 >= 2) {
                CondorSetMenuSpriteRunUV(31, 16, 47);
                func_800BAC4C(31, 178);
            }
            CondorSetMenuSpriteRunUV(36, 16, height);
            func_800BAC4C(36, 163);
        }
        height -= 16;
        if (height >= 16) {
            func_800BAC4C(32, (s16)(179 - height));
        }
        next = height - 16;
        if (next >= 16) {
            func_800BAC4C(33, (s16)(179 - next));
        }
        next = height - 32;
        if (next >= 16) {
            func_800BAC4C(34, (s16)(179 - next));
        }
        next = height - 48;
        if (next >= 16) {
            func_800BAC4C(35, (s16)(179 - next));
        }
        if (D_8012C5D4 >= 2) {
            CondorSetSpriteRunPalette(53, 0);
        } else {
            CondorSetSpriteRunPalette(53, 2);
        }
        if (D_8012C5D4 >= 3) {
            CondorSetSpriteRunPalette(54, 0);
        } else {
            CondorSetSpriteRunPalette(54, 2);
        }
        if (D_8012C5D4 >= 4) {
            CondorSetSpriteRunPalette(55, 0);
        } else {
            CondorSetSpriteRunPalette(55, 2);
        }
        func_800BADD8(56, 280, 136);
        func_800BADD8(52, 288, 176);
        func_800BADD8(53, 288, 168);
        func_800BADD8(54, 288, 160);
        func_800BADD8(55, 288, 152);
        func_800BADD8(57, 280, 184);
    }
    if (D_8012C5CC != 0) {
        if (D_8012C42C == 0) {
            D_8012C42C++;
            if (D_8011CBBC[D_8012C3F0].unk5330[0].r0 >= 81) {
                D_8012C488 = 1;
            } else {
                D_8012C488 = 3;
            }
            D_8012C47C = 2;
            D_8012C484 = 1;
            D_8012C480 = 1;
        }
        if (D_8012C3EC != 17) {
            func_800BAF80(63);
        }
        {
            DVECTOR* menuX = (DVECTOR*)&D_8010BB94[19].x;
            s32 menuY;
            menuX->vx = D_8012C434 + 32;
            menuY = D_8012C438 + (u16)D_8012C4B8;
            D_8010BB94[19].y = menuY - 24;
            D_8010BB94[20].x = menuX->vx;
            D_8010BB94[20].y = menuY - 21;
            CondorDrawSpriteRun(20, 0xFFFF, 0);
        }
        CondorDrawSpriteRun(19, 0xFFFF, 0);
        func_800BA804(48);
        D_8012C5D0++;
        if (D_8012C5D0 >= 480) {
            D_8012C47C = 1;
            D_8012C484 = 1;
            D_8012C480 = 1;
            D_8012C5CC = 0;
            D_8012C42C = 0;
            func_800A2FD4((s16)D_800BE8C0[D_8012C41C].unk06, D_8012C41C);
        }
    }
    if (D_8012C3EC == 7) {
        u16* menuX;
        menuX = &D_8010BB94[17].x;
        D_8010BB94[17].columns = 7;
        D_8010BB94[17].rows = 2;
        D_8010BB94[18].columns = 5;
        D_8010BB94[18].rows = 2;
        *menuX = D_8012C434 + 104;
        D_8010BB94[17].y = D_8012C438 + 16;
        D_8010BB94[18].x = D_8012C434 + 136;
        D_8010BB94[18].y = D_8012C438 + 21;
        CondorSetMenuSpriteRunUV(17, 0, -56);
        CondorSetMenuSpriteRunUV(18, -128, -64);
        CondorDrawSpriteRun(18, 0xFFFF, 0);
        CondorDrawSpriteRun(17, 0xFFFF, 0);
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[20].x;
            position->vx = D_8012C434 + 64;
            D_8010BB94[20].y = D_8012C438 + 141;
            CondorDrawSpriteRun(20, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[39].x;
            position->vx = (D_8012C434 - (u16)D_8012C4AC) + 132;
            D_8010BB94[39].y = D_8012C438 + 159;
            CondorDrawSpriteRun(39, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[40].x;
            position->vx = (D_8012C434 - (u16)D_8012C4B0) + 136;
            D_8010BB94[40].y = D_8012C438 + 172;
            CondorDrawSpriteRun(40, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[41].x;
            position->vx = D_8012C434 + 132;
            D_8010BB94[41].y = D_8012C438 + 185;
            CondorDrawSpriteRun(41, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[48].x;
            position->vx = D_8012C434 + 166;
            D_8010BB94[48].y = D_8012C438 + 170;
            CondorDrawSpriteRun(48, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[37].x;
            position->vx = D_8012C434 + 64;
            D_8010BB94[37].y = D_8012C438 + 136;
            CondorDrawSpriteRun(37, 0xFFFF, 0);
        }
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[38].x;
            position->vx = D_8012C434 + 64;
            D_8010BB94[38].y = D_8012C438 + 168;
            CondorDrawSpriteRun(38, 0xFFFF, 0);
        }
        height = ((u16)D_8012C5BC >> 3) & 3;
        if (height == 3) {
            height = 1;
        }
        CondorSetMenuSpriteRunUV(58, 96, (height << 5) | 16);
        {
            DVECTOR* position = (DVECTOR*)&D_8010BB94[58].x;
            position->vx = D_8012C434 + 144;
            D_8010BB94[58].y = D_8012C438 + 100;
            CondorDrawSpriteRun(58, 0xFFFF, 0);
        }
        return;
    }
    if (D_8012C404 == 1) {
        if (D_8012C3EC == 10) {
            D_8010BB94[6].origin = NULL;
            CondorDrawSpriteRun(6, 0xFFFF, 0);
            D_8010BB94[6].origin = D_8012C3BC;
            D_8010BB94[42].x = D_8012C434 + 56;
            D_8010BB94[42].y = D_8012C438 + 75;
            D_8010BB94[43].x = D_8012C434 + 64;
            D_8010BB94[43].y = D_8012C438 + 89;
            CondorDrawSpriteRun(42, 0xFFFF, 0);
            CondorDrawSpriteRun(43, 0xFFFF, 0);
            {
                u16* messageX = &D_8010BB94[49].x;
                D_8010BB94[49].origin = NULL;
                *messageX = D_8012C434 + 28;
                D_8010BB94[49].y = D_8012C438 + 64;
                CondorDrawSpriteRun(49, 0xFFFF, 0);
            }
            func_800BA804(48);
            D_8012C4B8 = D_8012C4DC;
        } else {
            func_800BAF80(192);
            if ((D_8012C464 == 0) || (D_8012C3EC != 7)) {
                func_800BA804(176);
                D_8012C4B8 = D_8012C4DC;
            }
        }
    }
}

void func_800BDA24(void) {
    s32 i;

    ((u16*)D_8012C3A4)[0] = D_8012C434 + 0x98;
    ((u16*)D_8012C3A4)[1] = D_8012C438 + 0x60;
    func_800A28E4(1, 2, 2, 0, 0x30, 0, 0, 0x3C0, 0, 0x3C0, 0xF6, (u16*)D_8012C3A4);
    func_800A28E4(2, 6, 1, 0xA0, 0, 0, 0, 0x380, 0, 0x380, 0xF7, D_8012C3BC);
    func_800A28E4(3, 6, 1, 0, 0xD0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, D_8012C3BC);
    func_800A28E4(4, 6, 3, 0, 0, 0, 1, 0x380, 0, 0x380, 0xF2, D_8012C3BC);
    func_800A28E4(5, 2, 2, 0x40, 0x30, 0, 0, 0x3C0, 0, 0x3C0, 0xF6, (u16*)D_8012C3A4);
    func_800A28E4(6, 1, 1, 0xD0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, D_8012C3BC);
    func_800A28E4(7, 1, 1, 0, 0x30, 0, 0, 0x3C0, 0, 0x3C0, 0xF6, (u16*)D_8012C3AC);
    func_800A28E4(9, 2, 1, 0xA0, 8, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, (u16*)D_8012C3AC);
    func_800A28E4(0xA, 1, 2, 0x20, 0x50, 0, 0, 0x3C0, 0, 0x3C0, 0xF6, (u16*)D_8012C3AC);
    func_800A28E4(0xB, 3, 1, 0, 0, 0, 0, 0x3C0, 0, 0x3C0, 0xF7, D_8012C3BC);
    func_800A28E4(0xC, 3, 1, 0, 0, 0, 0, 0x3C0, 0, 0x3C0, 0xF7, D_8012C3BC);
    func_800A28E4(0xD, 3, 1, 0, 0, 0, 0, 0x3C0, 0, 0x3C0, 0xF7, D_8012C3BC);
    func_800A28E4(0xE, 4, 1, 0x60, 0, 0, 1, 0x380, 0, 0x380, 0xF2, D_8012C3BC);
    func_800A28E4(0xF, 4, 1, 0x60, 0, 0, 1, 0x380, 0, 0x380, 0xF2, D_8012C3BC);
    func_800A28E4(0x10, 4, 1, 0x60, 0, 0, 1, 0x380, 0, 0x380, 0xF2, D_8012C3BC);
    func_800A28E4(0x11, 0x10, 2, 0, 0x88, 0, 1, 0x380, 0, 0x380, 0xF2, NULL);
    func_800A28E4(0x12, 0x10, 1, 0, 0xE0, 0, 0, 0x3C0, 0, 0x3C0, 0xF7, NULL);
    func_800A28E4(0x13, 8, 2, 0, 0x70, 0, 1, 0x380, 0, 0x380, 0xF2, NULL);
    func_800A28E4(0x14, 6, 1, 0xA0, 0, 0, 0, 0x380, 0, 0x380, 0xF7, NULL);
    func_800A28E4(0x15, 1, 1, 0xF0, 0x70, 0, 0, 0x380, 0, 0x380, 0xF5, NULL);
    func_800A28E4(0x16, 1, 1, 0x80, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, D_8012C3BC);
    func_800A28E4(0x17, 1, 1, 0x90, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, D_8012C3BC);
    func_800A28E4(0x18, 1, 1, 0xA0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, D_8012C3BC);
    func_800A28E4(0x19, 1, 1, 0xB0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, D_8012C3BC);
    func_800A28E4(0x1A, 1, 1, 0xC0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, D_8012C3BC);
    func_800A28E4(0x1B, 1, 7, 0, 0x10, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x1C, 2, 1, 0x20, 0x10, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x1D, 2, 1, 0x20, 0x20, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x1E, 3, 1, 0x20, 0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x1F, 1, 1, 0x10, 0x20, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x20, 1, 1, 0x10, 0x18, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x21, 1, 1, 0x10, 0x18, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x22, 1, 1, 0x10, 0x18, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x23, 1, 1, 0x10, 0x18, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x24, 1, 1, 0x10, 0x10, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x25, 6, 2, 0, 0xA8, 0, 1, 0x380, 0, 0x380, 0xF2, NULL);
    func_800A28E4(0x26, 6, 2, 0x60, 0xA8, 0, 1, 0x380, 0, 0x380, 0xF2, NULL);
    func_800A28E4(0x27, 2, 1, 0x60, 0xC0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x28, 2, 1, 0x60, 0xD0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x29, 2, 1, 0x60, 0xE0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x2A, 3, 1, 0xA0, 0, 0, 0, 0x380, 0, 0x380, 0xF7, NULL);
    func_800A28E4(0x2B, 3, 1, 0xD0, 0, 0, 0, 0x380, 0, 0x380, 0xF7, NULL);
    func_800A28E4(0x2C, 3, 1, 0, 0x80, 0, 0, 0x3C0, 0, 0x3C0, 0xF7, NULL);
    func_800A28E4(0x2D, 4, 2, 0, 0x90, 0, 1, 0x3C0, 0, 0x3C0, 0x1F2, NULL);
    func_800A28E4(0x2E, 2, 2, 0x20, 0x50, 0, 0, 0x3C0, 0, 0x3C0, 0xF6, (u16*)D_8012C3AC);
    func_800A28E4(0x2F, 6, 4, 0, 0x30, 0, 1, 0x380, 0, 0x380, 0xF2, NULL);
    func_800A28E4(0x30, 5, 2, 0, 0xC0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    func_800A28E4(0x31, 6, 3, 0x60, 0x40, 0, 1, 0x380, 0, 0x380, 0xF2, NULL);
    func_800A28E4(0x32, 1, 1, 0, 0xE0, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x33, 1, 1, 0xE0, 0x70, 0, 0, 0x380, 0, 0x380, 0xF5, NULL);
    func_800A28E4(0x34, 1, 1, 0xF0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x35, 1, 1, 0xF0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x36, 1, 1, 0xF0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x37, 1, 1, 0xF0, 0x78, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x38, 2, 1, 0xE0, 0x50, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x39, 2, 1, 0xE0, 0x60, 0, 0, 0x380, 0, 0x380, 0xF0, NULL);
    func_800A28E4(0x3A, 2, 2, 0x60, 0x10, 0, 0, 0x3C0, 0, 0x3C0, 0xF6, NULL);
    for (i = 0; i < 16; i++) {
        func_800A28E4(i + 59, 1, 1, i * 16, 0xB0, 0, 0, 0x3C0, 0, 0x3C0, 0xF0, NULL);
    }
}

void func_800BE77C(void) { D_8012C3FC = ((D_8012C3E8 > 0) && (D_8012C41C != -1)) ? D_800BE8C0[D_8012C41C].unk0A : -1; }
