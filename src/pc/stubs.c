#include <game.h>
#include <libcd.h>
#include <libspu.h>
#include <psyz/gte.h>
#include "../battle/battle.h"

s16 g_isFieldLoading;
FieldState g_FieldState;
volatile s16 D_80095DD4;
volatile s16 D_800965EC;
s16 D_8007E768;
s16 D_80071A5C;
s16 D_8009A000[1];
u_long D_8009A004[1];
s32 D_8009A008[1];
u8 D_80062D99;
Unk80075D00* D_80075D00;
DRAWENV* D_8007EBD0;
DISPENV* D_8007EBD8;

u16 D_800716D0;
CdlATV D_800698E4;     // CD audio volume
int D_800698E8;        // LZS source sector
s32 D_800698EC;        // seek retries
u8 D_800698F0[0x4800]; // disc buffer
int D_8006E0F0;
int D_8006E0F4;
u32 D_8006E0F8;           // sectors in the current lzs chunk read
s32 D_80071A60;           // current chain operation
int D_80071A64;           // disk number
CdlLOC D_80071A68;        // read position
size_t D_80071A6C;        // sectors left to read
u_long* D_80071A80;       // read destination
void (*D_80071A84)(void); // completion callback

// Psy-Q's MulMatrix2, which PSY-Z lacks: m1 = m0 * m1, the rotation part only,
// through the GTE (sf=1, IR saturation), leaving m0 in the rotation registers
// as the PS1 library does. Until 2026-10-28 this was a stub that returned m0:
// the battle world view and every stage part kept their own rotation without
// the camera's, and the floor of a battle was seen edge-on and culled.
MATRIX* MulMatrix2(MATRIX* m0, MATRIX* m1) {
    MATRIX r = *m0;
    s32 i;
    s32 j;

    MulMatrix(&r, m1);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m1->m[i][j] = r.m[i][j];
        }
    }
    SetRotMatrix(m0);
    return m1;
}
// Psy-Q's MulRotMatrix0, which PSY-Z lacks: m1 = RT * m0, the rotation part
// only, one column at a time through the GTE as libgte/mtx_00.s does (mvmva
// sf=1, RT times V0, no translation, lm=0). V0 and IR keep the last column.
// Caller: the world map's shadow quads (world.c).
MATRIX* MulRotMatrix0(MATRIX* m0, MATRIX* m1) {
    s16 out[3][3];
    s32 i;
    s32 j;

    for (j = 0; j < 3; j++) {
        Psyz_GteDataWrite(0, (u16)m0->m[0][j] | ((u32)(u16)m0->m[1][j] << 16));
        Psyz_GteDataWrite(1, (s32)m0->m[2][j]);
        Psyz_GteCommand(0x00486012);
        for (i = 0; i < 3; i++) {
            out[i][j] = Psyz_GteDataRead(9 + i);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m1->m[i][j] = out[i][j];
        }
    }
    return m1;
}
s32 func_800A1EEC(void) { return 0; }

Gpu g_PolyPtr;
u16 g_SaveSlotMask;
DRAWENV D_800706A4[2];
DISPENV D_8007075C[2];
TILE D_800696FC[5];
OT_TYPE D_80069844[2][20];
u8* D_800707C0;
s32 g_PartyPortraitClut[0x100 * 3 / 2]; // three CLUT rows of 0x100 entries (StoreImage in func_800260DC)
s8 D_80077F64[2][0x3400];
s32 g_MemcardEvents[8];
u8 D_8009C778[256];
u8 D_8009C798[256];
s32 D_8009CE60[256];
u8 D_8009D78A[256];
s32 D_801D07F0;
u8 D_801D07F4[2][8];
u8 D_801D0804[256];
u8 D_801D082C[21];
u8 D_801D0844[16];
u8 D_801D0854[7];
u8 D_801D085C[2];
MenuTable D_801D0860[256];

// limtmenu.c: the data of the limit menu overlay (LIMTMENU.MNU, loaded at
// 0x801D0000). In the 32-bit build each name is bound to its PS1 address, as
// AT_PS1 does in stubs_battle.c, so after LoadMenuOvl the C reads the values
// from the file: func_801D11A8 copies the limit attack records from there. The
// 64-bit build is a link check only: plain definitions, zero for every value.
#if __SIZEOF_POINTER__ == 4
#define AT_PS1(decl, name, addr) __asm__(".globl " #name "\n.set " #name ", " #addr)
#else
#define AT_PS1(decl, name, addr) decl
#endif
AT_PS1(AttackData D_801D1324[128], D_801D1324, 0x801D1324); // 0xE04 bytes on the PS1
AT_PS1(u8 D_801D2128[4][0x24], D_801D2128, 0x801D2128);
AT_PS1(u8 D_801D21B8[0x24], D_801D21B8, 0x801D21B8);
AT_PS1(u8 D_801D21DC[2][0x24], D_801D21DC, 0x801D21DC);
AT_PS1(u8 D_801D2224[5][0x24], D_801D2224, 0x801D2224);
AT_PS1(u8 D_801D22D8[0x24], D_801D22D8, 0x801D22D8);
AT_PS1(u8 D_801D22FC[0x24], D_801D22FC, 0x801D22FC);
AT_PS1(s32 D_801D2320, D_801D2320, 0x801D2320);
AT_PS1(MenuRect D_801D2324[4], D_801D2324, 0x801D2324);
AT_PS1(u8 D_801D2344[8][3], D_801D2344, 0x801D2344);
AT_PS1(MenuTable D_801D235C[10], D_801D235C, 0x801D235C);
AT_PS1(s32 D_801D2410, D_801D2410, 0x801D2410);

// namemenu.c: the data of the name entry overlay (NAMEMENU.MNU, loaded at
// 0x801D0000, 0xC078 bytes). Bound like the limit menu data above: the TIM
// pointers, names, labels, grids, default party members and materia lists
// come from the file. The four draw objects are larger natively (an 8-byte
// primitive tag in OT_TYPE and DRAWENV) and are plain objects; nothing in the
// file sets them.
AT_PS1(s32 D_801D1E78, D_801D1E78, 0x801D1E78);
AT_PS1(u_long* D_801D8DE4[10], D_801D8DE4, 0x801D8DE4);
AT_PS1(u8 D_801D8E0C[6][16], D_801D8E0C, 0x801D8E0C);
AT_PS1(u8 D_801D8E6C[12][12], D_801D8E6C, 0x801D8E6C);
AT_PS1(u8 D_801D8EFC[5][8], D_801D8EFC, 0x801D8EFC);
AT_PS1(u8 D_801D8F24[0x5C], D_801D8F24, 0x801D8F24);
AT_PS1(u8 D_801D8F80[0x5C], D_801D8F80, 0x801D8F80);
AT_PS1(u8 D_801D8FDC[0x48], D_801D8FDC, 0x801D8FDC);
AT_PS1(s32 D_801D9024, D_801D9024, 0x801D9024);
AT_PS1(s32 D_801D9028, D_801D9028, 0x801D9028);
AT_PS1(s32 D_801D9048, D_801D9048, 0x801D9048);
AT_PS1(SavePartyMember D_801D904C[12], D_801D904C, 0x801D904C);
AT_PS1(s32 D_801D9680[21], D_801D9680, 0x801D9680);
AT_PS1(s32 D_801D96D4[16], D_801D96D4, 0x801D96D4);
AT_PS1(s32 D_801D9714[7], D_801D9714, 0x801D9714);
AT_PS1(s32 D_801D9730[2], D_801D9730, 0x801D9730);
AT_PS1(MenuTable D_801D9744[2], D_801D9744, 0x801D9744);
AT_PS1(u8 D_801D977C[16], D_801D977C, 0x801D977C);
AT_PS1(u8 D_801D978C, D_801D978C, 0x801D978C);
AT_PS1(u_long D_801D9870[0xA00], D_801D9870, 0x801D9870);
AT_PS1(s32 D_801DC070, D_801DC070, 0x801DC070);
AT_PS1(s32 D_801DC074, D_801DC074, 0x801DC074);
OT_TYPE* D_801D9738;
OT_TYPE D_801D973C[2][1];
DRAWENV D_801D9790[2];
DISPENV D_801D9848[2];
s32 D_801D4EC4;
RECT D_801D4EC8;
RECT D_801D4ED0;
u8 D_801DEEDC;
s32 D_801DEEF4;
RECT D_801DEEFC;
s32 D_801E3698;
s32 D_801E36A0;
s32 D_801E36A4;
s32 D_801E36A8;
s32 D_801E36AC;
s32 D_801E36B0;
s32 D_801E36B4;
s32 D_801E36B8;
DRAWENV D_801E36BC[2];
DISPENV D_801E3774[2];
s32 D_801E3850;
OT_TYPE* D_801E3854;
OT_TYPE* D_801E3858[2][1];
s32 D_801E3860;
SaveHeader D_801E3864[256];
s32 D_801E3D54;
s32 D_801E3D58;
OT_TYPE* D_801E3D5C;
OT_TYPE* D_801E3D60[2][4];
MenuTable D_801E3D80[2];
MenuTable D_801E3DEC[2];
DRAWENV D_801E3E34[2];
DISPENV D_801E3EEC[2];
s32 D_801E3F14;
s32 D_801E3F18;
s32 D_801E3F1C;
s32 D_801E3F20;
s32 D_801E3F2C[256];
s32 D_801E4538[256];
u8 D_801E8F38[2][3];
s32 D_801E8F44[256];
AccessoryRecord g_AccessoryTable[256];
ActiveCharacterData g_ActiveCharacters[9];
ArmorRecord g_ArmorTable[256];
MateriaData g_MateriaData[100];
s32 g_MenuRenderBufferIndex;
u8 g_SaveFile[0x2000];
u8 g_SaveFileData[8192];
u8 g_SaveFileHeader[0x200];
u8 g_SaveIcons[8192];
s32 g_SaveSlot;
s32 g_SaveWriteRemaining;
u8 g_ShiftJisTable[65536];
s32 g_TutorialActive;
WeaponRecord g_WeaponTable[256];
u8 menus[0x90];

int delete() { return 0; }

s32 D_80010100[64];
u8 D_80063690[0x5E00];
u8 D_800696F0[NUM_MENU_COLOR];
BattleCommandData D_800707C4[32];
s32 D_80071744;
u_long* D_800722C8;
s32 D_80095DD8;
volatile s16 D_8009C560;
s32 D_80062F6C; // the party slot a menu opens on
s32 D_80062F88;
s32 D_80062F90;
u8 D_80062F18;
u8 D_80062F19;
u8 D_80062F1A;
u8 D_80062F1B;
u32 D_8006966C[16];
MenuTable g_PartyMenuTables[3];
MenuTable g_RewardMenuTable;
OT_TYPE g_MenuOrderingTables[2][20];
u8 D_80063048[0x648];
u8 D_80063560[0x100];
u8 D_80069830[3 * 6]; // 1F6B4.c: three records of 6 bytes, the level first
DRAWENV D_800A06CC;
DISPENV D_800A0728;
u8 D_800A073C[2][0x2000];
OT_TYPE D_800A473C[2];
// battle overlay globals read by main (14C70.c)
BattleWork g_BattleWork;
BattleSceneContext g_BattleSceneContext;
// The battle-script VM reads g_BattleState's unit masks through the shared
// bank D_800F83A4 (BattleOpcodeValOffs: 0x2040 to 0x20BF are bytes 8 to 0x17
// of the bank, which is g_BattleState on the PS1). stubs_battle.c binds the
// bank to 0x800F83A4 in the 32-bit build, so g_BattleState is bound to its
// PS1 address there too. Unbound, an enemy script that picks a random target
// from these masks reads 0, and the enemy draws no random byte where the
// PS1's code draws one.
AT_PS1(BattleState g_BattleState, g_BattleState, 0x800F83AC);
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(BattleState) == 0x444, "BattleState has the PS1 size");
#endif
// On the PS1 D_8009D7BC is the save map from battle_speed (offset 0x10D8) to
// its end: main writes the config defaults through it (1F6B4.c) and the field
// and battle read them as Savemap's bytes. As two separate variables the save
// map holds zeros there (the field's message speed reads 0, six characters a
// step against the default two). Both are bound to their PS1 addresses.
AT_PS1(SaveWork Savemap, Savemap, 0x8009C6E4);
AT_PS1(Unk8009D7BC D_8009D7BC, D_8009D7BC, 0x8009D7BC);
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(SaveWork) == 0x10F4, "SaveWork has the PS1 size");
_Static_assert(sizeof(Unk8009D7BC) <= 0x10F4 - 0x10D8, "D_8009D7BC ends inside the save map");
#endif
BattleData g_BattleData;
s32 g_FFTextLetterOffset;
s32 g_FFTextNumberOffset;

// field overlay global and main bss used by the fade code in 110B8.c
volatile s16 g_FieldMovieJustStarted;
struct {
    DR_MODE mode;
    TILE tile[2];
    s32 unk2C;
} D_8009A068[2];

volatile s16 g_GameState;
volatile s16 g_PrevGameState;
s16 g_IsFieldLoading;
u8* g_MenuTutorial;
u8 g_PartyUpdatedByFieldScript;
u8 s_PadBuffers[2][34];
MATRIX transform_matrix; // swirl.c
u8 g_KernelTextBuffer[0x5DEC];
// One offset per kernel text section, 0x00 to 0x11 (KernelTextBlockID in
// main_private.h). The PS1 symbol list cuts the table after 6 entries (the
// rest is D_8006949C, which no code names). With 6 here, sections 6 to 17
// overlapped the next variables: on 2026-10-28 the command names section
// read the descriptions' offset, and the battle menu showed "Attack w",
// "Cast spel" and "Use avail".
u16 g_KernelTextBlockOffsets[18];
u8 D_8007EBC8;
s8 D_8009C6D8;
s16 D_8007173C;
s32 D_80095DDC;
s32 D_80071E28;
s32 D_800730CC;
volatile s16 D_80075DEC;
u8 g_BattleLock;
volatile s32 D_8009D268[4];

// The RAM size the kernel reports (2 or 8 MB): the host has no such limit.
void SetMem(int size) {}

// Unmatched pieces of src/main/17238.c, referenced by the matched ones.

// Per-character scratch tables filled by src/main/17238.c while it parses equipped materia.
u8 D_800694B4[16];
u8 D_800694C4[16];
u8 D_800694D4[16];
s16 D_800694E4[12];
s16 D_800694FC[6];
CurrentCharBattleMenuCommand D_80069508[NUM_BATTLE_COMMANDS];
CurrentCharStats D_80069538;
CurrentCharMagicCommand D_80069554[NUM_MAGICS];

u16 D_80062F34[3];
u8 D_80063660[0x30]; // size is the gap to g_KernelTextBuffer, not a known size
u8 D_80069800[48];

// The entry points src/main/ovl.c gives a menu overlay that is not part of
// the PC build yet: the main menu opens it, and its first frame goes back.
void SysMenuLoadMenuFileById(s32 menuId);
void NativeMenuMissingInit() { NOT_IMPLEMENTED; }
void NativeMenuMissingFrame(s32 frame) {
    NOT_IMPLEMENTED;
    SysMenuSetMenuListAnimation(5, 0);
    SysMenuLoadMenuFileById(0);
}

// The shop overlay's entry, at 0x801D4118 on the PS1 (HandleShopMenu loads
// the overlay, then calls it by this name).
void func_801D4118(s32 shopId);
void SHOPMENU_Main(s32 arg0) { func_801D4118(arg0); }

// The field script's movie lock (opcode MVLCK). With FF7_MOVIE_SKIP=1 it is
// the game's path without movies: PMVIE and MOVIE finish at once, and MVIEF
// gives the script a frame number that grows by one per call, so scripts timed
// to a movie still run in order. NativeMovieInit (src/pc/movie_native.c) sets
// it before GameMain, and with FF7_MOVIE_SKIP=1 the two writers
// (SysSavemapReset at a new game, the MVLCK opcode) keep it set. A lock set
// later, on the next VSync, let the opening field's first PMVIE leave a movie
// load pending for good, which kept the party menu shut (2026-10-27).
u8 g_MovieLock;
u8 g_FieldMusicLock;

// Symbols used by decompiled code whose definitions are still in asm.
// Data declared only inside a .c file is sized from that file, so its real type is not needed here.
DRAWENV D_8007EAAC[2];
DISPENV D_8007EB68[2];
u8 D_8009AD2C;
u8 D_8009C540;
AkaoCmd g_AkaoCmd;
s16 g_FieldCurrentMap;
FieldEntity g_FieldEntity[0x100];
s16 g_PlayerModelId;

// PSY-Z walks a whole ordering table inside DrawOTag (its addque2 runs the
// command at once), so the GPU is idle whenever the game asks: BreakDraw has
// no packet to stop at (0), and IsIdleGPU reports idle (0).
u_long* BreakDraw(void) { return 0; }
int IsIdleGPU(int maxCount) { return 0; }
// psyz's ReadTMD is still assembly (tools/psyz/decomp/src/libgpu/tmd.c). Its
// one caller, eqipmenu.c func_801D8070, has no caller; 0 ends its loop.
int ReadTMD(u_long* addr) {
    NOT_IMPLEMENTED;
    return 0;
}
// The native GPU draws a list at once, so no drawing is left to continue:
// draw the inserted list. Caller: func_800D8D78 (battle3.c).
void ContinueDraw(u_long* insaddr, u_long* contaddr) { DrawOTag((OT_TYPE*)insaddr); }

// battle overlay: still assembly, called by func_800A4F60 (battle.c)

// main: still assembly (14C70.c), called by func_80022DE4 (1F6B4.c)

// main: still assembly (26B70.c), called by func_800E5530 (battle4.c)
